#!/usr/bin/env python3
"""Regression checks for LH8n's first-stage boot contracts.

Run with: python3 scripts/tests/test_boot_contracts.py
Requires clang, make, dtc, fdtoverlay, and fdtget on PATH.
"""
from pathlib import Path
import ast
import json
import re
import shutil
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
DM = ROOT / 'device-modules'


def run(*args, **kwargs):
    try:
        return subprocess.check_output(args, text=True, stderr=subprocess.PIPE, **kwargs).strip()
    except subprocess.CalledProcessError as error:
        raise RuntimeError(f'{args[0]} failed:\n{error.stderr}') from error


def clock_refs(dts_text):
    """Return (node, provider-node, index) for every clocks specifier."""
    stack, providers, entries = [], {}, []
    for line in dts_text.splitlines():
        text = line.strip()
        match = re.match(r'(?:[A-Za-z0-9_]+:\s*)?([A-Za-z0-9_@,.\-]+)\s*\{$', text)
        if match:
            stack.append(match.group(1))
            continue
        if text == '};':
            if stack:
                stack.pop()
            continue
        match = re.match(r'([A-Za-z0-9_,.\-#]+)\s*=\s*(.*);$', text)
        if not match:
            continue
        prop, value = match.groups()
        nums = [int(n, 16) for n in re.findall(r'0x[0-9a-fA-F]+', value)]
        node = '/' + '/'.join(stack)
        if prop == 'phandle' and nums:
            providers.setdefault(node, {})['phandle'] = nums[0]
        elif prop == '#clock-cells' and nums:
            providers.setdefault(node, {})['cells'] = nums[0]
        elif prop == 'compatible':
            providers.setdefault(node, {})['compatible'] = '|'.join(
                re.findall(r'"([^"]*)"', value))
        elif prop in ('clocks', 'assigned-clocks', 'assigned-clock-parents'):
            entries.append((node, nums))
    by_phandle = {data['phandle']: (node, data['cells'])
                  for node, data in providers.items()
                  if 'phandle' in data and 'cells' in data}
    refs = []
    for node, nums in entries:
        i = 0
        while i < len(nums):
            if nums[i] not in by_phandle:
                i += 1
                continue
            provider, cells = by_phandle[nums[i]]
            if cells == 0:
                refs.append((node, provider, None))
                i += 1
            else:
                refs.append((node, provider, nums[i + 1] if i + 1 < len(nums) else None))
                i += 2
    return refs, providers


class BootContracts(unittest.TestCase):
    def run_c_fixture(self, source):
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / 'check'
            run('clang', '-std=gnu11', '-Wall', '-Werror', '-x', 'c', '-',
                '-o', str(binary), input=source)
            run(str(binary))

    def test_touch_panel_tag_layouts(self):
        source = (ROOT / 'ports/touch/tran_touch/tran_touch_mtk.c').read_text()
        tag = source[source.index('struct tag_videolfb {'):
                     source.index('static ssize_t tp_final_fw_version_show')]
        decoder = source[source.index('static int mtk_videolfb_lcm_name'):
                         source.index('static int mtk_find_lcm_name')]
        self.run_c_fixture(r'''
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
typedef uint32_t u32;
typedef uint64_t u64;
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define min_t(t,a,b) ((t)(a) < (t)(b) ? (t)(a) : (t)(b))
''' + tag + decoder + r'''
int main(void) {
    const char *names[] = {"ft8726_fhdp_dsi_vdo_tm_tm_lh8n",
                           "ili7807s_fhdp_dsi_vdo_txd_boe_lh8n"};
    unsigned char data[128];
    char output[64];
    for (int offset = 20; offset <= 24; offset += 4) {
        for (int i = 0; i < 2; i++) {
            memset(data, 0, sizeof(data));
            if (offset == 24) data[20] = 0x9c;
            memcpy(data + offset, names[i], strlen(names[i]) + 1);
            assert(mtk_videolfb_lcm_name(data, offset + strlen(names[i]) + 1, output));
            assert(!strcmp(output, names[i]));
        }
    }
    memset(data, 'x', sizeof(data));
    assert(!mtk_videolfb_lcm_name(data, sizeof(data), output) && !output[0]);
    memset(data, 0, sizeof(data));
    memset(data + 20, 'x', 64); /* An overlong name must not match its suffix. */
    assert(!mtk_videolfb_lcm_name(data, 85, output) && !output[0]);
    data[20 + 63] = 0;
    assert(mtk_videolfb_lcm_name(data, 84, output) && strlen(output) == 63);
    memset(data, 0, sizeof(data));
    data[20] = 0x9c;
    assert(!mtk_videolfb_lcm_name(data, 24, output) && !output[0]);
    assert(!mtk_videolfb_lcm_name(data, 0, output) && !output[0]);
    assert(!mtk_videolfb_lcm_name(data, -1, output) && !output[0]);
    assert(!mtk_videolfb_lcm_name(NULL, 64, output) && !output[0]);
    assert(!mtk_videolfb_lcm_name(data, 64, NULL));
    return 0;
}
''')

    def test_touch_supplier_selection(self):
        source = (ROOT / 'ports/touch/tran_touch/tran_touch_core.c').read_text()
        matcher = source[source.index('static struct tran_ts_controller *check_support_ic'):
                         source.index('static void controller_match_work')]
        self.run_c_fixture(r'''
#include <stddef.h>
#include <string.h>
#include <assert.h>
#define tran_info(...) ((void)0)
#define tran_err(...) ((void)0)
struct list_head { struct list_head *next, *prev; };
#define container_of(p,t,m) ((t *)((char *)(p) - offsetof(t,m)))
#define list_for_each_entry(p,h,m) \
    for (struct list_head *n = (h)->next; \
         n != (h) && ((p) = container_of(n, __typeof__(*(p)), m), 1); n = n->next)
static void list_init(struct list_head *h) { h->next = h->prev = h; }
static void list_add(struct list_head *n, struct list_head *h) {
    n->next = h; n->prev = h->prev; h->prev->next = n; h->prev = n;
}
struct tran_ts_core;
struct tran_ts_controller {
    const char *vendor, *ic_name;
    const char **support_list;
    struct tran_ts_core *ts;
};
struct tran_supplier_info { const char *name; int id; struct list_head list; };
struct tran_controller_node { struct tran_ts_controller *controller; struct list_head list; };
struct platform_ops { int (*find_lcm_name)(char *); };
struct platform { struct platform_ops *ops; };
struct tran_ts_core {
    struct platform *platform;
    struct list_head supplier_list, controller_list;
    struct tran_supplier_info *supplier;
    struct tran_ts_controller *controller;
    int list_lock;
} g_tran_ts;
static void mutex_lock(int *m) { assert(!*m); *m = 1; }
static void mutex_unlock(int *m) { assert(*m); *m = 0; }
static const char *panel_name;
static int find_name(char *name) { strcpy(name, panel_name); return !!*panel_name; }
''' + matcher + r'''
int main(void) {
    const char *ft_support[] = {"ft8725", "ft8726", NULL};
    const char *ili_support[] = {"ili7807s", NULL};
    struct tran_ts_controller ft = {.vendor="focaltech", .support_list=ft_support};
    struct tran_ts_controller ili = {.vendor="ilitek", .support_list=ili_support};
    struct tran_controller_node ft_node = {.controller=&ft}, ili_node = {.controller=&ili};
    struct tran_supplier_info tm = {.id=0, .name="ft8726_fhdp_dsi_vdo_tm_tm_lh8n, focaltech, ft8726"};
    struct tran_supplier_info txd = {.id=1, .name="ili7807s_fhdp_dsi_vdo_txd_boe_lh8n, ilitek, ili7807s"};
    struct platform_ops ops = {.find_lcm_name=find_name};
    struct platform platform = {.ops=&ops};
    g_tran_ts.platform = &platform;
    list_init(&g_tran_ts.supplier_list); list_init(&g_tran_ts.controller_list);
    list_add(&tm.list, &g_tran_ts.supplier_list); list_add(&txd.list, &g_tran_ts.supplier_list);
    list_add(&ft_node.list, &g_tran_ts.controller_list); list_add(&ili_node.list, &g_tran_ts.controller_list);
    panel_name = "ft8726_fhdp_dsi_vdo_tm_tm_lh8n";
    assert(match_tp_controller() == &ft && !strcmp(ft.ic_name, "ft8726"));
    g_tran_ts.controller = NULL;
    panel_name = "ili7807s_fhdp_dsi_vdo_txd_boe_lh8n";
    assert(match_tp_controller() == &ili && !strcmp(ili.ic_name, "ili7807s"));
    g_tran_ts.controller = NULL;
    panel_name = "";
    assert(!match_tp_controller());
    panel_name = "unrecognized_panel";
    assert(!match_tp_controller() && !g_tran_ts.supplier);
    list_init(&g_tran_ts.supplier_list);
    panel_name = "ft8726_fhdp_dsi_vdo_tm_tm_lh8n";
    assert(!match_tp_controller());
    return 0;
}
''')

    def test_touch_probe_order(self):
        source = (ROOT / 'ports/touch/tran_touch/tran_touch_core.c').read_text()
        worker = source[source.index('static void controller_match_work'):
                        source.index('static void dsp_event_callback')]
        probe = source[source.index('static int tpd_probe('):
                       source.index('static int tpd_remove(')]
        self.run_c_fixture(r'''
#include <stddef.h>
#include <string.h>
#include <assert.h>
#define tran_info(...) ((void)0)
#define tran_err(...) ((void)0)
#define tran_func_in() ((void)0)
#define tran_func_out() ((void)0)
#define INIT_WORK(p,fn) ((void)0)
#define TRAN_ACTIVE_MODE 1
struct work_struct { int unused; };
struct platform_device { struct { void *of_node; } dev; };
struct controller_ops { void (*init)(void); };
struct tran_ts_controller { struct controller_ops *ops; };
struct platform_ops { void (*plat_init)(void *); };
struct platform { struct platform_ops *ops; };
static struct {
    struct platform_device *pdev;
    struct platform *platform;
    struct tran_ts_controller *controller;
    struct work_struct match_work, dsp_work, usb_work;
    void *init_wq, *work_wq;
    int list_lock, init_done, state;
} g_tran_ts;
static int registered, suppliers_ready, matches, initializations;
static void init_controller(void) { assert(suppliers_ready); initializations++; g_tran_ts.init_done = 1; }
static struct controller_ops ctrl_ops = {.init=init_controller};
static struct tran_ts_controller ctrl = {.ops=&ctrl_ops};
static void mutex_lock(int *m) { assert(!*m); *m = 1; }
static void mutex_unlock(int *m) { assert(*m); *m = 0; }
static void init_completion(int *c) { *c = 0; }
static unsigned long wait_for_completion_timeout(int *c, int timeout) { return *c; }
static void *create_singlethread_workqueue(const char *name) { return &ctrl; }
static void tran_parse_dt(void *node) { assert(g_tran_ts.list_lock); suppliers_ready = !!node; }
static void gesture_init(void *ts) {}
static void tran_node_init(void *ts) {}
static struct tran_ts_controller *match_tp_controller(void) {
    matches++;
    if (!registered || !suppliers_ready) return NULL;
    return g_tran_ts.controller = &ctrl;
}
static void controller_match_work(struct work_struct *work);
static int queue_work(void *queue, struct work_struct *work) {
    assert(!g_tran_ts.list_lock); controller_match_work(work); return 1;
}
''' + worker + probe + r'''
int main(void) {
    struct platform_ops ops = {0};
    struct platform platform = {.ops=&ops};
    struct platform_device device = {.dev={.of_node=&ctrl}};
    g_tran_ts.platform = &platform;
    registered = 1;
    controller_match_work(&g_tran_ts.match_work);
    assert(!matches && !initializations); /* Controllers arrived first. */
    assert(tpd_probe(&device) == 0 && initializations == 1);
    memset(&g_tran_ts, 0, sizeof(g_tran_ts));
    g_tran_ts.platform = &platform;
    registered = suppliers_ready = matches = initializations = 0;
    assert(tpd_probe(&device) == 0 && !initializations); /* Core arrived first. */
    registered = 1;
    queue_work(g_tran_ts.init_wq, &g_tran_ts.match_work);
    assert(initializations == 1);
    return 0;
}
''')

    def test_module_export_check(self):
        with tempfile.TemporaryDirectory() as directory:
            directory = Path(directory)
            a, b = directory / 'a.ko', directory / 'b.ko'
            for output, source in [(a, 'int ordinary; const int __ksymtab_shared = 0;'),
                                   (b, 'int ordinary;')]:
                run('clang', '-c', '-x', 'c', '-', '-o', str(output), input=source)
            command = [sys.executable, str(ROOT / 'scripts/check_module_exports.py'),
                       str(directory), '--json']
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertFalse(json.loads(result.stdout)['duplicates'])
            run('clang', '-c', '-x', 'c', '-', '-o', str(b),
                input='int ordinary; const int __ksymtab_shared = 0;')
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 1, result.stderr)
            self.assertEqual(json.loads(result.stdout)['duplicates'],
                             {'shared': ['a.ko', 'b.ko']})

    def test_legacy_lpm_load_aliases(self):
        expected = {
            'mtk-lpm.ko': 'mtk-lpm-legacy.ko',
            'mtk-lpm-dbg-common-v1.ko': 'mtk-lpm-dbg-common-v1-legacy.ko',
            'mtk-lpm-plat-v1.ko': 'mtk-lpm-plat-v1-legacy.ko',
            'mtk-lpm-dbg-mt6833.ko': 'mtk-lpm-dbg-mt6833-legacy.ko',
        }
        for filename in ('build_flashable_images.py', 'package_lh8n.py', 'repack_images_lineage.py'):
            with self.subTest(script=filename):
                tree = ast.parse((ROOT / 'scripts' / filename).read_text())
                aliases = next(ast.literal_eval(node.value) for node in tree.body
                               if isinstance(node, ast.Assign) and
                               any(isinstance(t, ast.Name) and t.id == 'ALIASES'
                                   for t in node.targets))
                for stock, actual in expected.items():
                    self.assertEqual(aliases.get(stock), actual)

    def test_packaged_module_selection(self):
        """Exclude colliding alternatives before depmod and reject new collisions."""
        sys.path.insert(0, str(ROOT / 'scripts'))
        import build_flashable_images as images
        with tempfile.TemporaryDirectory() as directory:
            directory = Path(directory)
            (directory / 'Module.symvers').write_text('')
            providers = [('device-apc-common.ko', 'device-apc-mt6765.ko'),
                         ('mcDrvModule.ko', 'mcDrvModule-ffa.ko'),
                         ('mt6359p_battery.ko', 'mt6379-battery.ko'),
                         ('cmdq_helper_inf.ko', 'mdp_drv_dummy.ko')]
            for i, pair in enumerate(providers):
                for name in pair:
                    run('clang', '-c', '-x', 'c', '-', '-o', str(directory / name),
                        input=f'const int __ksymtab_shared{i} = 0;')
            self.assertEqual(set(images.available_modules(directory)),
                             {pair[0] for pair in providers})
            images.validate_module_exports(directory, directory)
            run('clang', '-c', '-x', 'c', '-', '-o', str(directory / 'unexpected.ko'),
                input='const int __ksymtab_shared0 = 0;')
            with self.assertRaisesRegex(RuntimeError, 'shared0'):
                images.validate_module_exports(directory, directory)

    def test_single_scpsys_provider(self):
        """Evaluate Kbuild's module list, rather than searching Makefile text."""
        objects = run(
            'make', '--no-print-directory', '-s',
            '-f', str(DM / 'drivers/soc/mediatek/Makefile'),
            f'DEVICE_MODULES_PATH={DM}', f'srctree={ROOT}',
            'src=device-modules/drivers/soc/mediatek',
            'CONFIG_DEVICE_MODULES_MTK_SCPSYS=m',
            '--eval=print-objects: ; @printf "%s\\n" "$(obj-m)"',
            'print-objects',
        ).split()
        self.assertIn('mtk-scpsys.o', objects)
        self.assertIn('mtk-scpsys-mt6833.o', objects)
        self.assertNotIn('scpsys-dummy.o', objects)

    def test_ged_region_count_contract(self):
        """libgralloc_extra may send 1..GE_ALLOC_STRUCT_NUM regions."""
        base = DM / 'drivers/gpu/mediatek/ged/src'
        main = (base / 'ged_main.c').read_text()
        ge = (base / 'ged_ge.c').read_text()

        alloc = main[main.index('GED_BRIDGE_COMMAND_GE_ALLOC =='):
                     main.index('pvIn = kmalloc')]
        self.assertIn('sizeof(int) + sizeof(uint32_t)', alloc)
        self.assertIn('GE_ALLOC_STRUCT_NUM', alloc)
        self.assertIn('% (int32_t)sizeof(uint32_t)', alloc)
        self.assertIn('psALLOC_IN->region_num <= 0', main)
        self.assertIn('psALLOC_IN->region_num > GE_ALLOC_STRUCT_NUM', main)

        self.assertNotIn('region_num = GE_ALLOC_STRUCT_NUM;', ge)
        self.assertIn('region_num <= 0 || region_num > GE_ALLOC_STRUCT_NUM', ge)
        bridge = ge[ge.index('int ged_bridge_ge_alloc'):]
        self.assertIn('psALLOC_OUT->ge_fd >= 0', bridge)

    def test_bootloader_log_header_layouts(self):
        """Check both ABIs and decode a legacy header matching the crash values."""
        header = (DM / 'drivers/misc/mediatek/log_store/log_store_kernel.h').read_text()
        structures = header[header.index('struct pl_lk_log {'):
                            header.index('#define SRAM_RECORD_LOG_SIZE')]
        for legacy in (0, 1):
            with self.subTest(legacy=legacy), tempfile.TemporaryDirectory() as directory:
                binary = Path(directory) / 'check-header'
                source = f'''
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
typedef uint32_t u32;
typedef uint64_t u64;
#ifndef __packed
#define __packed __attribute__((packed))
#endif
#define IS_ENABLED(option) (option)
#define CONFIG_MTK_LOG_STORE_LEGACY {legacy}
{structures}
_Static_assert(sizeof(struct dram_buf_header) == {40 if legacy else 52}, "DRAM ABI");
_Static_assert(sizeof(struct sram_log_header) == 256, "SRAM ABI");
_Static_assert(offsetof(struct sram_log_header, dram_buf) == 12, "DRAM offset");
_Static_assert(offsetof(struct sram_log_header, dram_curlog_header) == {52 if legacy else 64}, "PL/LK offset");
_Static_assert(offsetof(struct sram_log_header, reserve) == {92 if legacy else 108}, "reserve offset");
int main(void) {{
    struct sram_log_header header = {{0}};
#if CONFIG_MTK_LOG_STORE_LEGACY
    const u32 raw[64] = {{
        [0] = 0xabcd1234, [3] = 0x5678ef90, [4] = 0x27,
        [5] = 0x7ffbf000, [6] = 0x40000, [7] = 0x20,
        [8] = 0x286dc, [13] = 0xcdab3412,
    }};
    memcpy(&header, raw, sizeof(header));
    assert(header.dram_buf.buf_addr == 0x7ffbf000);
    assert(header.dram_buf.buf_size == 0x40000);
    assert(header.dram_buf.buf_offsize == 0x20);
    assert(header.dram_curlog_header.sig == 0xcdab3412);
#else
    header.dram_buf.buf_addr = UINT64_C(0x123456789);
    header.gz_log_addr = UINT64_C(0x23456789a);
    assert(header.dram_buf.buf_addr == UINT64_C(0x123456789));
    assert(header.gz_log_addr == UINT64_C(0x23456789a));
#endif
    return 0;
}}
'''
                run('clang', '-std=gnu11', '-Wall', '-Werror', '-x', 'c', '-',
                    '-o', str(binary), input=source)
                run(str(binary))

    def test_mmqos_common_lookup(self):
        """Reject absent common nodes and defer unpopulated devices before port setup."""
        source = (DM / 'drivers/interconnect/mediatek/mmqos-mtk.c').read_text()
        start = source.index('np = of_parse_phandle', source.index('int mtk_mmqos_probe'))
        lookup = source[start:source.index('comm_node->comm_reg =', start)]
        self.run_c_fixture(r'''
#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <string.h>
#define EPROBE_DEFER 517
#define MASK_8(a) ((a) & 0xff)
#define pr_notice(...) ((void)0)
struct device_node { int available; };
struct device { struct device_node *of_node; };
struct platform_device { struct device dev; };
struct common_node { struct device *comm_dev; };
struct icc_node { int id; };
static struct device_node *common_np;
static struct platform_device *common_pdev;
static int refs;
struct device_node *of_parse_phandle(struct device_node *np, const char *name, int index)
{
    assert(!strcmp(name, "mediatek,commons-supply") && index == 0);
    refs += !!common_np;
    return common_np;
}
int of_device_is_available(struct device_node *np) { return np && np->available; }
struct platform_device *of_find_device_by_node(struct device_node *np) { return common_pdev; }
void of_node_put(struct device_node *np) { refs -= !!np; }
static int bind_common(struct common_node *comm_node)
{
    struct platform_device platform = {0}, *pdev = &platform, *comm_pdev;
    struct icc_node icc = {0}, *node = &icc;
    struct device_node *np;
    int ret = 0;
    do {
''' + lookup + r'''
    } while (0);
    goto err;
err:
    return ret;
}
int main(void)
{
    struct device_node common = {0};
    struct platform_device device = {0};
    struct common_node result = {0};
    assert(bind_common(&result) == -ENODEV && !result.comm_dev && !refs);
    common_np = &common;
    assert(bind_common(&result) == -ENODEV && !result.comm_dev && !refs);
    common.available = 1;
    assert(bind_common(&result) == -EPROBE_DEFER && !result.comm_dev && !refs);
    common_pdev = &device;
    assert(bind_common(&result) == 0 && result.comm_dev == &device.dev && !refs);
    return 0;
}
''')

    def test_mmc_host_free_null_dev_comp(self):
        """Cleanup must survive probe errors before dev_comp is assigned."""
        src = (ROOT / 'device-modules/drivers/mmc/host/mtk-mmc.c').read_text()
        start = src.index('host_free:')
        end = src.index('mmc_free_host(mmc);', start)
        block = src[start:end]
        self.assertIn('host->dev_comp && host->dev_comp->infra_check.enable', block)

    def test_charger_class_register_sets_driver_data(self):
        """charger_dev_get_drvdata() must return the registered private data."""
        src = (ROOT / 'device-modules/drivers/power/supply/charger_class.c').read_text()
        self.assertIn('chg_dev->driver_data = devdata;', src)

    def test_panel_i2c_driver_names_are_unique(self):
        """tran_drm_panel_i2c and mediatek-drm-gateic must not register the same name."""
        def i2c_name(path, macro):
            for line in path.read_text().splitlines():
                if line.startswith(f'#define {macro} '):
                    return line.split('"')[1]
            raise AssertionError(f'{macro} not found in {path}')

        tran = i2c_name(ROOT / 'ports/panel/tran_drm_panel_i2c.c', 'I2C_ID_NAME')
        mtk = i2c_name(DM / 'drivers/gpu/drm/panel/mtk_drm_panel_i2c.c',
                       'MTK_PANEL_I2C_ID_NAME')
        self.assertNotEqual(tran, mtk)

    def test_lh8n_misc_makefile_is_sorted(self):
        """Port Makefile generation must be locale-independent and reproducible."""
        lines = (DM / 'drivers/misc/lh8n/Makefile').read_text().splitlines()
        modules = [line.split('+=', 1)[1].strip()
                   for line in lines if line.startswith('obj-m += ')]
        self.assertEqual(modules, sorted(modules))

    def test_pmic_regulator_child_names_match_driver(self):
        """MT6359P children must use the 6.6 names the regulator driver matches."""
        lines = (DM / 'arch/arm64/boot/dts/mediatek/lh8n.dts').read_text().splitlines()
        start = next(i for i, line in enumerate(lines)
                     if line.strip() == 'mt6359pregulator {')
        depth, children = 0, []
        for line in lines[start:]:
            depth += line.count('{') - line.count('}')
            if depth >= 2:
                match = re.match(r'\s+([A-Za-z0-9_]+) \{', line)
                if match:
                    children.append(match.group(1))
            if depth == 0:
                break
        driver = (DM / 'drivers/regulator/mt6359p-regulator.c').read_text()
        names = set(re.findall(r'MT6359P_[A-Z0-9_]+\(\s*"([^"]+)"', driver))
        names.update(re.findall(r'of_match_ptr\("([^"]+)"\)', driver))
        self.assertTrue(children)
        self.assertEqual([child for child in children if child not in names], [])

    def test_merged_board_dt(self):
        """Check the PMIC resource and retain the audited XO/stereo bindings."""
        dts = DM / 'arch/arm64/boot/dts/mediatek'
        includes = [ROOT / 'kernel/scripts/dtc/include-prefixes', DM / 'include',
                    DM / 'arch/arm64/boot/dts', dts]
        with tempfile.TemporaryDirectory() as directory:
            directory = Path(directory)
            for name in ('lh8n', 'lh8n_overlay'):
                pp = directory / (name + '.pp')
                run('clang', '-E', '-nostdinc',
                    *(f'-I{path}' for path in includes), '-undef', '-D__DTS__',
                    '-x', 'assembler-with-cpp', '-o', str(pp), str(dts / (name + '.dts')))
                run('dtc', '-q', '-@', '-I', 'dts', '-O', 'dtb', '-i', str(dts),
                    '-o', str(directory / (name + '.dtb')), str(pp))
            merged = directory / 'merged.dtb'
            run('fdtoverlay', '-i', str(directory / 'lh8n.dtb'), '-o', str(merged),
                str(directory / 'lh8n_overlay.dtb'))

            def get(node, prop, kind='x'):
                return run('fdtget', '-t', kind, str(merged), node, prop).split()

            common = get('/__symbols__', 'smi_disp_common', 's')[0]
            self.assertEqual(get('/interconnect', 'mediatek,commons-supply'),
                             get(common, 'phandle'))
            larbs = [get('/__symbols__', f'smi_larb{i}', 's')[0]
                     for i in (0, 1, 2, 4, 7, 9, 13, 14, 16, 17, 19, 20)]
            self.assertEqual(get('/interconnect', 'mediatek,larbs-supply'),
                             [get(node, 'phandle')[0] for node in larbs])
            self.assertEqual(get('/pwrap@10026000', 'reg'),
                             ['0', '10026000', '0', '1000', '0', '10028000', '0', '1000'])
            self.assertEqual(get('/pwrap@10026000', 'reg-names', 's'), ['pwrap', 'spi_mst'])
            self.assertEqual(get('/pd_adapter', 'nr-port'), ['1'])
            self.assertEqual(get('/rt-pd-manager', 'nr-port'), ['1'])
            self.assertIn('mediatek,mt6853-disp-pwm',
                          get('/disp_pwm0@1100e000', 'compatible', 's'))
            self.assertEqual(get('/i2c@11e01000/mt6360_pmu@34/chg', 'bootmode'),
                             get('/chosen', 'phandle'))
            self.assertEqual(get('/mmdvfs', '_vcore-supply'),
                             get('/pwrap@10026000/mt6359p/mt6359pregulator/buck-vcore',
                                 'phandle'))
            self.assertEqual(get('/emiisu', 'status', 's'), ['disabled'])
            self.assertEqual(get('/i2c@11cb0000/nfc@08', 'status', 's'), ['disabled'])
            self.assertEqual(get('/i2c@11f00000/hl7138_slave@54', 'status', 's'),
                             ['disabled'])
            self.assertEqual(
                get('/i2c@11e01000/mt6360_pmu@34/regulator', 'pwr-off-seq'), ['0'])
            self.assertEqual(
                get('/smi_disp_comm@14002000', 'mmdvfs-dvfsrc-vcore-supply'),
                get('/dvfsrc@10012000/dvfsrc-vcore', 'phandle'))
            self.assertEqual(get('/dispsys_config@14000000', 'pd-names', 's'),
                             ['dsi_phy0'])
            self.assertEqual(get('/dispsys_config@14000000', 'pd-others'),
                             get('/mipi_tx_config@11e50000', 'phandle'))

            refs, providers = clock_refs(run(
                'dtc', '-q', '-I', 'dtb', '-O', 'dts', str(merged)))
            header = (DM / 'include/dt-bindings/clock/mt6833-clk.h').read_text()
            nr_macros = {
                'mt6833-topckgen': 'CLK_TOP_NR_CLK',
                'mt6833-infracfg_ao': 'CLK_IFRAO_NR_CLK',
                'mt6833-apmixedsys': 'CLK_APMIXED_NR_CLK',
                'mt6833-imp_iic_wrap_c': 'CLK_IMPC_NR_CLK',
                'mt6833-afe': 'CLK_AFE_NR_CLK',
                'mt6833-imp_iic_wrap_e': 'CLK_IMPE_NR_CLK',
                'mt6833-imp_iic_wrap_s': 'CLK_IMPS_NR_CLK',
                'mt6833-imp_iic_wrap_ws': 'CLK_IMPWS_NR_CLK',
                'mt6833-imp_iic_wrap_w': 'CLK_IMPW_NR_CLK',
                'mt6833-imp_iic_wrap_n': 'CLK_IMPN_NR_CLK',
                'mt6833-mfg': 'CLK_MFGCFG_NR_CLK',
                'mt6833-mmsys': 'CLK_MM_NR_CLK',
                'mt6833-imgsys1': 'CLK_IMGSYS1_NR_CLK',
                'mt6833-imgsys2': 'CLK_IMGSYS2_NR_CLK',
                'mt6833-vdec_gcon_base': 'CLK_VDE2_NR_CLK',
                'mt6833-vencsys': 'CLK_VEN1_NR_CLK',
                'mt6833-camsys_main': 'CLK_CAM_M_NR_CLK',
                'mt6833-camsys_rawa': 'CLK_CAM_RA_NR_CLK',
                'mt6833-camsys_rawb': 'CLK_CAM_RB_NR_CLK',
                'mt6833-ipesys': 'CLK_IPE_NR_CLK',
                'mt6833-mdpsys_config': 'CLK_MDP_NR_CLK',
            }
            for node, provider, index in refs:
                if index is None:
                    continue
                compatible = providers[provider].get('compatible', '')
                for key, macro in nr_macros.items():
                    if key not in compatible:
                        continue
                    count = int(re.search(
                        rf'#define\s+{macro}\s+(\d+)', header).group(1))
                    self.assertLess(index, count,
                                    f'{node}: {key} clock index {index} >= {count}')
            clock = get('/__symbols__', 'mt6359p_clock_buffer', 's')[0]
            self.assertEqual(get(clock + '/XO-EXT', 'xo-id'), ['6'])
            codecs = [get('/__symbols__', label, 's')[0]
                      for label in ('fs15xx_pa_34', 'fs15xx_pa_35')]
            self.assertEqual(get('/sound/mediatek,speaker-codec', 'sound-dai'),
                             [get(node, 'phandle')[0] for node in codecs])
            for node in codecs:
                self.assertEqual(get(node, '#sound-dai-cells'), ['0'])
            spi_touch = get('/__symbols__', 'tran_touch', 's')[0]
            self.assertEqual(spi_touch, '/spi4@11018000/touch@0')
            suppliers = [
                ('TM', 'ft8726_fhdp_dsi_vdo_tm_tm_lh8n, focaltech, ft8726'),
                ('TXD', 'ili7807s_fhdp_dsi_vdo_txd_boe_lh8n, ilitek, ili7807s'),
            ]
            for node in ('/touch', spi_touch):
                self.assertEqual(get(node, 'supplier-num'), ['2'])
                for i, (vendor, name) in enumerate(suppliers):
                    self.assertEqual(get(node, f'supplier-vendor-{i}', 's'), [vendor])
                    self.assertEqual(get(node, f'supplier-{i}', 's'), name.split())
            self.assertEqual(get('/interconnect', '#interconnect-cells'), ['1'])
            emimpu = '/emimpu@10226000'
            self.assertEqual(get(emimpu, 'ctrl-intf'), ['1'])
            self.assertEqual(get(emimpu, 'clear-md'), ['1fc', '80000000', '1'])
            self.assertIn('clk_fhctl', get('/gpufreq', 'clock-names', 's'))
            apmixedsys = get('/__symbols__', 'apmixedsys_clk', 's')[0]
            self.assertEqual(get('/gpufreq', 'clocks')[-2:],
                             [get(apmixedsys, 'phandle')[0], '9'])
            disp = '/dispsys_config@14000000'
            names = get(disp, 'gce-event-names', 's')
            events = get(disp, 'gce-events')
            self.assertEqual(events[names.index('mml_disp_done_event') * 2 + 1],
                             '2bb')
            dramc = '/dramc@10230000'
            for prop, value in [('fmeter-version', ['1']), ('mr4-version', ['1']),
                                ('mr4-rg', ['90', 'ffff', '0']), ('crystal-freq', ['34']),
                                ('pll-id', ['50c', '100', '8']), ('shu-of', ['700'])]:
                self.assertEqual(get(dramc, prop), value)


if __name__ == '__main__':
    required = ('clang', 'make', 'dtc', 'fdtoverlay', 'fdtget', 'llvm-nm')
    missing = [name for name in required if shutil.which(name) is None]
    if missing:
        raise SystemExit('Missing test tools: ' + ', '.join(missing))
    unittest.main(verbosity=2)
