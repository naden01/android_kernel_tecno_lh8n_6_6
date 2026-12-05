#!/usr/bin/env python3
"""Regression checks for LH8n's first-stage boot contracts.

Run with: python3 scripts/tests/test_boot_contracts.py
Requires clang, make, dtc, fdtoverlay, and fdtget on PATH.
"""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
DM = ROOT / 'device-modules'


def run(*args, **kwargs):
    try:
        return subprocess.check_output(args, text=True, stderr=subprocess.PIPE, **kwargs).strip()
    except subprocess.CalledProcessError as error:
        raise RuntimeError(f'{args[0]} failed:\n{error.stderr}') from error


class BootContracts(unittest.TestCase):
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

            self.assertEqual(get('/pwrap@10026000', 'reg'),
                             ['0', '10026000', '0', '1000', '0', '10028000', '0', '1000'])
            self.assertEqual(get('/pwrap@10026000', 'reg-names', 's'), ['pwrap', 'spi_mst'])
            clock = get('/__symbols__', 'mt6359p_clock_buffer', 's')[0]
            self.assertEqual(get(clock + '/XO-EXT', 'xo-id'), ['6'])
            codecs = [get('/__symbols__', label, 's')[0]
                      for label in ('fs15xx_pa_34', 'fs15xx_pa_35')]
            self.assertEqual(get('/sound/mediatek,speaker-codec', 'sound-dai'),
                             [get(node, 'phandle')[0] for node in codecs])
            for node in codecs:
                self.assertEqual(get(node, '#sound-dai-cells'), ['0'])


if __name__ == '__main__':
    required = ('clang', 'make', 'dtc', 'fdtoverlay', 'fdtget')
    missing = [name for name in required if shutil.which(name) is None]
    if missing:
        raise SystemExit('Missing test tools: ' + ', '.join(missing))
    unittest.main(verbosity=2)
