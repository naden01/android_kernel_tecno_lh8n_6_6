# LH8n stock module -> source gap matrix

This is the original source-discovery inventory. Its `missing` category means
no published source was found during that inventory; it does not mean the
current tree lacks a reconstructed driver. Current build and runtime status is
tracked in [STATUS.md](STATUS.md), with source mappings in
[PORT_DETAILS.md](PORT_DETAILS.md).

The December 4, 2026 follow-up fixes `gf_spi_tee`, both FS1599 codec instances,
and AW36515 channel/HWEN state. All three modules compiled and linked in
[CI run `47297961588`](https://github.com/naden01/android_kernel_tecno_lh8n_6_6/actions/runs/47297961588)
at `48dcaf738` (569 modules, 0 build errors, 0 modpost warnings). On-device
peripheral behavior remains to be validated; the historical inventory below is
retained unchanged.

Total stock modules: **346**

| Status | Count | Meaning |
| --- | ---: | --- |
| gold | 295 | source available in 6.6 MT6833 Gold donor |
| ref612 | 4 | source available in 6.12 MT6789 Transsion reference, adapt to 6.6 |
| gki | 5 | generic/common-kernel module |
| old419 | 3 | 4.19 prebuilt, exclude from 6.6 build |
| missing | 39 | NO SOURCE: RE / replace / drop |


## missing (39)

| Module | Partition | Undef | Depends | Evidence |
| --- | --- | ---: | --- | --- |
| adaptive-ts.ko | missing | vendor_boot | 61 | mtk_disp_notify,opsMediator |  |
| aw862xx_haptic.ko | missing | vendor_boot | 95 |  |  |
| camera_rsc_isp60.ko | missing | vendor | 100 | mtk-cmdq-drv-ext,mtk-smi,irq-dbg |  |
| ccci_md_clk.ko | missing | vendor | 7 | ccci_util_lib |  |
| ccci_rtc.ko | missing | vendor | 9 | ccci_util_lib |  |
| flashlights-aw36515.ko | missing | vendor | 35 | flashlight |  |
| ft8726_fhdp_dsi_vdo_tm_tm_lh8n.ko | missing | vendor_boot | 35 | mtk_panel_ext,mediatek-drm,opsMediator,tran_drm_panel_i2c |  |
| ili7807s_fhdp_dsi_vdo_txd_boe_lh8n.ko | missing | vendor_boot | 36 | mtk_panel_ext,mediatek-drm,opsMediator,tran_drm_panel_i2c |  |
| leds-aw22xxx.ko | missing | vendor_boot | 48 |  |  |
| look_around.ko | missing | vendor | 23 | transsion_tranlog |  |
| mtk-mmc-autok.ko | missing | vendor_boot | 16 |  |  |
| mtk_mm_heap.ko | missing | vendor_boot | 1 |  |  |
| mtk_tran_hvdcp20.ko | missing | vendor_boot | 54 | tran_common_class,charger_class,mtk_charger_framework,mtk_charger_algo |  |
| mtk_tran_tc30.ko | missing | vendor_boot | 49 | tran_common_class,charger_class,mtk_charger_framework,mtk_charger_algo |  |
| opsMediator.ko | missing | vendor_boot | 2 |  |  |
| pca_rfc_ta.ko | missing | vendor_boot | 33 | prop_ta_class,tran_auto_test,adapter_class,tcpc_class |  |
| pnpmgr.ko | missing | vendor | 127 | mtk_fpsgo |  |
| prop_ta_class.ko | missing | vendor_boot | 10 |  |  |
| rfc_ta.ko | missing | vendor_boot | 30 | tran_common_class,charger_class,prop_ta_class |  |
| sd_tray.ko | missing | vendor_boot | 6 |  |  |
| shrink_slabd.ko | missing | vendor | 31 | transsion_tranlog |  |
| snd-soc-fs1599.ko | missing | vendor | 56 |  |  |
| tkv.ko | missing | vendor_boot | 27 |  |  |
| tkv_recovery.ko | missing | vendor_boot | 27 |  |  |
| tnek.ko | missing | vendor_boot | 27 |  |  |
| tran_auto_test.ko | missing | vendor_boot | 45 | tcpc_class,charger_class,adapter_class,mtk_charger_algorithm_class,mtk |  |
| tran_battery_aging.ko | missing | vendor_boot | 12 | tran_chg |  |
| tran_chg.ko | missing | vendor_boot | 45 | mtk_charger_algorithm_class,charger_class,tran_common_class,thermal_in |  |
| tran_fp.ko | missing | vendor_boot | 148 | spi-mt65xx,mcDrvModule,mtk_disp_notify |  |
| tran_fre.ko | missing | vendor | 67 | mtk_fpsgo |  |
| tran_otg.ko | missing | vendor_boot | 55 | charger_class,adapter_class |  |
| tran_perf_util.ko | missing | vendor_boot | 32 |  |  |
| tran_rhi.ko | missing | vendor_boot | 21 |  |  |
| tran_water_detect.ko | missing | vendor_boot | 60 | charger_class,tran_common_class,transsion_tranlog,bootprof,mtk_chg_typ |  |
| trancam_driver_elapsedtime.ko | missing | vendor | 5 |  |  |
| trans_sched.ko | missing | vendor | 56 | scheduler |  |
| transsion_resmonitor.ko | missing | vendor | 53 |  |  |
| transsion_tranlog.ko | missing | vendor_boot | 56 |  |  |
| usb_switch.ko | missing | vendor_boot | 48 | tran_common_class,mtk_charger_algorithm_class,tran_auto_test,prop_ta_c |  |

## old419 (3)

| Module | Partition | Undef | Depends | Evidence |
| --- | --- | ---: | --- | --- |
| defrag_gc_ko.ko | old419 | vendor | 39 |  | vermagic=4.19.191 |
| dev_gc.ko | old419 | vendor | 35 |  | vermagic=4.19.191 |
| read_ahead.ko | old419 | vendor | 3 |  | vermagic=4.19.191 |

## gki (5)

| Module | Partition | Undef | Depends | Evidence |
| --- | --- | ---: | --- | --- |
| asix.ko | gki | vendor | 78 |  | generic-linux-module |
| ax88179_178a.ko | gki | vendor | 52 |  | generic-linux-module |
| et5904.ko | gki | vendor_boot | 23 |  | generic-linux-module |
| regmap-spmi.ko | gki | vendor_boot | 9 |  | generic-linux-module |
| zsmalloc.ko | gki | vendor_boot | 59 |  | generic-linux-module |

## ref612 (4)

| Module | Partition | Undef | Depends | Evidence |
| --- | --- | ---: | --- | --- |
| focaltech_noflash_common.ko | ref612 | vendor_boot | 97 | adaptive-ts | 6.12:text:focaltech_noflash |
| hl7138.ko | ref612 | vendor_boot | 53 | charger_class | 6.12:drivers/power/supply/hl7138.c; 6.12:text:hl7138 |
| tran_common_class.ko | ref612 | vendor_boot | 23 |  | 6.12:drivers/power/supply/tran_common_class.c; 6.12:drivers/power/supply/tran_common_class.h; 6.12:text:tran_common_class |
| tran_drm_panel_i2c.ko | ref612 | vendor_boot | 21 |  | 6.12:drivers/gpu/drm/panel/tran_drm_panel_i2c.c; 6.12:drivers/gpu/drm/panel/tran_drm_panel_i2c.h; 6.12:text:tran_drm_panel_i2c |

## gold (full list)

| Module | Partition | Evidence |
| --- | --- | --- |
| 8250_mtk.ko | vendor_boot | gold:target:8250_mtk; gold:kernel_device_modules-6.6/drivers/tty/serial/8250/8250_mtk.c; gold:kernel_device_modules-6.6/drivers/tty/serial/8250/8250_m |
| CPU_DVFS.ko | vendor | gold:target:CPU_DVFS; gold:text:CPU_DVFS |
| Upower.ko | vendor | gold:target:Upower; gold:text:Upower |
| adapter_class.ko | vendor_boot | gold:target:adapter_class; gold:kernel_device_modules-6.6/drivers/power/supply/adapter_class.h; gold:kernel_device_modules-6.6/drivers/power/supply/ad |
| aee_aed.ko | vendor_boot | gold:target:aee_aed; gold:text:aee_aed |
| aee_hangdet.ko | vendor_boot | gold:target:aee_hangdet; gold:text:aee_hangdet |
| aee_rs.ko | vendor_boot | gold:target:aee_rs; gold:kernel_device_modules-6.6/drivers/misc/mediatek/aee/aed/aee_rs.c; gold:text:aee_rs |
| archcounter_timesync.ko | vendor | gold:target:archcounter_timesync; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cam_timesync/archcounter_timesync.c; gold:kernel_device_modules |
| arm_dsu_pmu.ko | vendor_boot | gold:text:arm_dsu_pmu |
| atf_logger.ko | vendor | gold:target:atf_logger; gold:text:atf_logger |
| blocktag.ko | vendor_boot | gold:target:blocktag; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/blocktag; gold:text:blocktag |
| bootprof.ko | vendor_boot | gold:target:bootprof; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mtprof/bootprof.c; gold:text:bootprof |
| bt_drv_connac1x.ko | vendor | gold:text:bt_drv_connac1x |
| btif_drv.ko | vendor | gold:target:btif_drv; gold:text:btif_drv |
| c2k_usb.ko | vendor | gold:target:c2k_usb; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/usb/c2k_usb; gold:text:c2k_usb |
| cache-parity.ko | vendor | gold:target:cache-parity; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sda/cache-parity.c; gold:text:cache-parity |
| cam_qos.ko | vendor | gold:target:cam_qos; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cameraisp/src/isp_3/inc/cam_qos.h; gold:kernel_device_modules-6.6/drivers/mi |
| camera_dip_isp6s.ko | vendor | gold:target:camera_dip_isp6s; gold:text:camera_dip_isp6s |
| camera_dpe_isp60.ko | vendor | gold:target:camera_dpe_isp60; gold:text:camera_dpe_isp60 |
| camera_eeprom.ko | vendor | gold:target:camera_eeprom; gold:text:camera_eeprom |
| camera_fdvt_isp51.ko | vendor | gold:target:camera_fdvt_isp51; gold:text:camera_fdvt_isp51 |
| camera_isp.ko | vendor | gold:target:camera_isp; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cameraisp/src/isp_3/inc/camera_isp.h; gold:kernel_device_modules-6.6/driv |
| camera_mem.ko | vendor | gold:target:camera_mem; gold:kernel_device_modules-6.6/drivers/misc/mediatek/camera_mem/camera_mem.h; gold:kernel_device_modules-6.6/drivers/misc/medi |
| camera_mfb_isp6s.ko | vendor | gold:target:camera_mfb_isp6s; gold:text:camera_mfb_isp6s |
| ccci_auxadc.ko | vendor | gold:target:ccci_auxadc; gold:kernel_device_modules-6.6/drivers/misc/mediatek/eccci/ccci_auxadc.c; gold:kernel_device_modules-6.6/drivers/misc/mediate |
| ccci_ccif.ko | vendor | gold:target:ccci_ccif; gold:text:ccci_ccif |
| ccci_dpmaif.ko | vendor | gold:target:ccci_dpmaif; gold:text:ccci_dpmaif |
| ccci_fsm_scp.ko | vendor | gold:target:ccci_fsm_scp; gold:text:ccci_fsm_scp |
| ccci_md_all.ko | vendor | gold:target:ccci_md_all; gold:text:ccci_md_all |
| ccci_util_lib.ko | vendor | gold:target:ccci_util_lib; gold:text:ccci_util_lib |
| ccmni.ko | vendor | gold:target:ccmni; gold:kernel_device_modules-6.6/drivers/misc/mediatek/ccmni/ccmni.c; gold:kernel_device_modules-6.6/drivers/misc/mediatek/ccmni/ccmn |
| ccu_isp6s.ko | vendor | gold:target:ccu_isp6s; gold:text:ccu_isp6s |
| cfg80211.ko | vendor_boot | gold:kernel_device_modules-6.6/drivers/staging/wlan-ng/cfg80211.c; gold:kernel_device_modules-6.6/drivers/net/wireless/quantenna/qtnfmac/cfg80211.c; g |
| charger_class.ko | vendor_boot | gold:target:charger_class; gold:kernel_device_modules-6.6/drivers/power/supply/charger_class.h; gold:kernel_device_modules-6.6/drivers/power/supply/ch |
| clk-bringup.ko | vendor_boot | gold:target:clk-bringup; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-bringup.c; gold:text:clk-bringup |
| clk-chk-mt6833.ko | vendor_boot | gold:target:clk-chk-mt6833; gold:text:clk-chk-mt6833 |
| clk-common.ko | vendor_boot | gold:target:clk-common; gold:text:clk-common |
| clk-dbg-mt6833.ko | vendor_boot | gold:target:clk-dbg-mt6833; gold:text:clk-dbg-mt6833 |
| clk-disable-unused.ko | vendor_boot | gold:target:clk-disable-unused; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-disable-unused.c; gold:text:clk-disable-unused |
| clk-fmeter-mt6833.ko | vendor_boot | gold:target:clk-fmeter-mt6833; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-fmeter-mt6833.c; gold:text:clk-fmeter-mt6833 |
| clk-mt6833-audiosys.ko | vendor_boot | gold:target:clk-mt6833-audiosys; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-audiosys.c; gold:text:clk-mt6833-audiosys |
| clk-mt6833-bus.ko | vendor_boot | gold:target:clk-mt6833-bus; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-bus.c; gold:text:clk-mt6833-bus |
| clk-mt6833-cam.ko | vendor_boot | gold:target:clk-mt6833-cam; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-cam.c; gold:text:clk-mt6833-cam |
| clk-mt6833-i2c.ko | vendor_boot | gold:target:clk-mt6833-i2c; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-i2c.c; gold:text:clk-mt6833-i2c |
| clk-mt6833-img.ko | vendor_boot | gold:target:clk-mt6833-img; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-img.c; gold:text:clk-mt6833-img |
| clk-mt6833-mfgcfg.ko | vendor_boot | gold:target:clk-mt6833-mfgcfg; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-mfgcfg.c; gold:text:clk-mt6833-mfgcfg |
| clk-mt6833-mmsys.ko | vendor_boot | gold:target:clk-mt6833-mmsys; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-mmsys.c; gold:text:clk-mt6833-mmsys |
| clk-mt6833-vcodec.ko | vendor_boot | gold:target:clk-mt6833-vcodec; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833-vcodec.c; gold:text:clk-mt6833-vcodec |
| clk-mt6833.ko | vendor_boot | gold:target:clk-mt6833; gold:kernel_device_modules-6.6/drivers/clk/mediatek/clk-mt6833.c; gold:text:clk-mt6833 |
| clkbuf.ko | vendor_boot | gold:target:clkbuf; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/clkbuf; gold:text:clkbuf |
| cmdq-bdg-mailbox.ko | vendor_boot | gold:target:cmdq-bdg-mailbox; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cmdq/bridge/cmdq-bdg-mailbox.c; gold:text:cmdq-bdg-mailbox |
| cmdq-bdg-test.ko | vendor | gold:target:cmdq-bdg-test; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cmdq/bridge/cmdq-bdg-test.c; gold:text:cmdq-bdg-test |
| cmdq-platform-mt6833.ko | vendor_boot | gold:target:cmdq-platform-mt6833; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cmdq/mailbox/cmdq-platform-mt6833.c; gold:text:cmdq-platform-mt |
| cmdq-sec-drv.ko | vendor | gold:target:cmdq-sec-drv; gold:text:cmdq-sec-drv |
| cmdq-test.ko | vendor | gold:target:cmdq-test; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cmdq/mailbox/cmdq-test.c; gold:text:cmdq-test |
| cmdq_helper_inf.ko | vendor_boot | gold:target:cmdq_helper_inf; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mdp/cmdq_helper_inf.c; gold:text:cmdq_helper_inf |
| connadp.ko | vendor | gold:text:connadp |
| connfem.ko | vendor | gold:vendor/mediatek/kernel_modules/connectivity/connfem/include/connfem.h; gold:text:connfem |
| cpufreq_sugov_ext.ko | vendor | gold:target:cpufreq_sugov_ext; gold:text:cpufreq_sugov_ext |
| cpuqos_v3.ko | vendor | gold:target:cpuqos_v3; gold:kernel_device_modules-6.6/drivers/misc/mediatek/cache-auditor/cpuqos_v3/cpuqos_v3.h; gold:dir:kernel_device_modules-6.6/dr |
| cqhci.ko | vendor_boot | gold:target:cqhci; gold:text:cqhci |
| dbgtop-drm.ko | vendor_boot | gold:target:dbgtop-drm; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sda/dbgtop-drm.c; gold:text:dbgtop-drm |
| device-apc-common.ko | vendor_boot | gold:target:device-apc-common; gold:text:device-apc-common |
| device-apc-mt6833.ko | vendor_boot | gold:target:device-apc-mt6833; gold:text:device-apc-mt6833 |
| devmpu.ko | vendor | gold:target:devmpu; gold:kernel_device_modules-6.6/drivers/soc/mediatek/devmpu/devmpu.h; gold:kernel_device_modules-6.6/drivers/soc/mediatek/devmpu/de |
| emi-mpu-test.ko | vendor_boot | gold:target:emi-mpu-test; gold:kernel_device_modules-6.6/drivers/memory/mediatek/emi-mpu-test.c; gold:kernel_device_modules-6.6/drivers/memory/mediate |
| emi-mpu.ko | vendor_boot | gold:target:emi-mpu; gold:kernel_device_modules-6.6/drivers/memory/mediatek/emi-mpu.c; gold:kernel_device_modules-6.6/drivers/memory/mediatek/emi_lega |
| emi.ko | vendor_boot | gold:target:emi; gold:kernel_device_modules-6.6/include/soc/mediatek/emi.h; gold:text:emi |
| extcon-mtk-usb.ko | vendor_boot | gold:target:extcon-mtk-usb; gold:kernel_device_modules-6.6/drivers/misc/mediatek/extcon/extcon-mtk-usb.h; gold:kernel_device_modules-6.6/drivers/misc/ |
| extdev_io_class.ko | vendor | gold:target:extdev_io_class; gold:kernel_device_modules-6.6/drivers/misc/mediatek/subpmic/extdev_io_class.c; gold:kernel_device_modules-6.6/include/li |
| fhctl.ko | vendor | gold:target:fhctl; gold:text:fhctl |
| flashlight.ko | vendor | gold:target:flashlight; gold:kernel_device_modules-6.6/drivers/misc/mediatek/flashlight/flashlight.h; gold:dir:kernel_device_modules-6.6/drivers/misc/ |
| fmradio_drv_mt6631.ko | vendor | gold:text:fmradio_drv_mt6631 |
| fpsgo.ko | vendor | gold:target:fpsgo; gold:text:fpsgo |
| ged.ko | vendor | gold:target:ged; gold:kernel_device_modules-6.6/drivers/gpu/mediatek/ged/include/ged.h; gold:kernel_device_modules-6.6/drivers/gpu/mediatek/ged/src/ge |
| gps_drv_stp.ko | vendor | gold:text:gps_drv_stp |
| gpueb.ko | vendor_boot | gold:target:gpueb; gold:kernel_device_modules-6.6/drivers/gpu/mediatek/gpueb/gpueb.c; gold:dir:kernel_device_modules-6.6/drivers/gpu/mediatek/gpueb; g |
| gz_ipc_mod.ko | vendor | gold:target:gz_ipc_mod; gold:text:gz_ipc_mod |
| gz_irq_mod.ko | vendor | gold:target:gz_irq_mod; gold:text:gz_irq_mod |
| gz_log_mod.ko | vendor | gold:target:gz_log_mod; gold:text:gz_log_mod |
| gz_main_mod.ko | vendor | gold:target:gz_main_mod; gold:text:gz_main_mod |
| gz_trusty_mod.ko | vendor | gold:target:gz_trusty_mod; gold:text:gz_trusty_mod |
| gz_tz_system.ko | vendor | gold:target:gz_tz_system; gold:text:gz_tz_system |
| gz_virtio_mod.ko | vendor | gold:target:gz_virtio_mod; gold:text:gz_virtio_mod |
| hf_manager.ko | vendor | gold:target:hf_manager; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sensor/2.0/core/hf_manager.c; gold:kernel_device_modules-6.6/drivers/misc |
| i2c-mt65xx.ko | vendor_boot | gold:target:i2c-mt65xx; gold:kernel_device_modules-6.6/drivers/i2c/busses/i2c-mt65xx.c; gold:text:i2c-mt65xx |
| ilitek_common.ko | vendor_boot | gold:text:ilitek |
| imgsensor_isp6s.ko | vendor | gold:target:imgsensor_isp6s; gold:text:imgsensor_isp6s |
| iommu_debug.ko | vendor_boot | gold:target:iommu_debug; gold:kernel_device_modules-6.6/drivers/misc/mediatek/iommu/iommu_debug.c; gold:kernel_device_modules-6.6/drivers/misc/mediate |
| iommu_gz.ko | vendor | gold:target:iommu_gz; gold:text:iommu_gz |
| iommu_secure.ko | vendor_boot | gold:target:iommu_secure; gold:kernel_device_modules-6.6/drivers/misc/mediatek/iommu/iommu_secure.c; gold:kernel_device_modules-6.6/drivers/misc/media |
| iommu_test.ko | vendor_boot | gold:target:iommu_test; gold:kernel_device_modules-6.6/drivers/misc/mediatek/iommu/iommu_test.c; gold:text:iommu_test |
| irq-dbg.ko | vendor_boot | gold:target:irq-dbg; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sda/irq-dbg.c; gold:text:irq-dbg |
| isee.ko | vendor_boot | gold:target:isee; gold:text:isee |
| kfifo_buf.ko | vendor_boot | gold:text:kfifo_buf |
| leds-mtk-disp.ko | vendor_boot | gold:target:leds-mtk-disp; gold:kernel_device_modules-6.6/drivers/leds/leds-mtk-disp.c; gold:text:leds-mtk-disp |
| leds-mtk-pwm.ko | vendor_boot | gold:target:leds-mtk-pwm; gold:kernel_device_modules-6.6/drivers/leds/leds-mtk-pwm.c; gold:text:leds-mtk-pwm |
| leds-mtk.ko | vendor_boot | gold:target:leds-mtk; gold:kernel_device_modules-6.6/drivers/leds/leds-mtk.c; gold:kernel_device_modules-6.6/drivers/leds/leds-mtk.h; gold:text:leds-m |
| load_track.ko | vendor_boot | gold:target:load_track; gold:kernel_device_modules-6.6/drivers/misc/mediatek/performance/include/load_track.h; gold:kernel_device_modules-6.6/drivers/ |
| log_store.ko | vendor_boot | gold:target:log_store; gold:kernel_device_modules-6.6/drivers/misc/mediatek/log_store/log_store.c; gold:dir:kernel_device_modules-6.6/drivers/misc/med |
| mac80211.ko | vendor_boot | gold:text:mac80211 |
| main2af.ko | vendor | gold:target:main2af; gold:text:main2af |
| main3af.ko | vendor | gold:target:main3af; gold:text:main3af |
| mainaf.ko | vendor | gold:target:mainaf; gold:text:mainaf |
| mali_kbase_mt6833.ko | vendor | gold:target:mali_kbase; gold:vendor/mediatek/kernel_modules/gpu/gpu_mali/mali_avalon/mali-r46p0/drivers/gpu/arm/midgard/mali_kbase.h; gold:vendor/medi |
| mali_mgm_mt6833.ko | vendor | gold:text:mali_mgm |
| mali_prot_alloc_mt6833.ko | vendor | gold:text:mali_prot_alloc |
| mcDrvModule.ko | vendor_boot | gold:target:mcDrvModule; gold:text:mcDrvModule |
| mcupm.ko | vendor_boot | gold:target:mcupm; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/mcupm; gold:text:mcupm |
| mddp.ko | vendor | gold:target:mddp; gold:vendor/mediatek/kernel_modules/connectivity/wlan/core/gen4m/include/mgmt/mddp.h; gold:vendor/mediatek/kernel_modules/connectivi |
| mdp_drv_mt6833.ko | vendor | gold:text:mdp_drv |
| mediatek-drm.ko | vendor_boot | gold:target:mediatek-drm; gold:text:mediatek-drm |
| mediatek_eem.ko | vendor | gold:target:mediatek_eem; gold:text:mediatek_eem |
| mediatek_static_power.ko | vendor | gold:target:mediatek_static_power; gold:text:mediatek_static_power |
| memory-amms.ko | vendor_boot | gold:target:memory-amms; gold:kernel_device_modules-6.6/drivers/misc/mediatek/memory-amms/memory-amms.h; gold:kernel_device_modules-6.6/drivers/misc/m |
| met.ko | vendor | gold:target:met; gold:text:met |
| met_backlight_api.ko | vendor | gold:target:met_backlight_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_backlight_api/met_backlight_api.c; gold:vendor/media |
| met_emi_api.ko | vendor | gold:target:met_emi_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_emi_api/met_emi_api.c; gold:vendor/mediatek/kernel_modules |
| met_gpu_adv_api.ko | vendor | gold:target:met_gpu_adv_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_gpu_adv_api/met_gpu_adv_api.c; gold:vendor/mediatek/ke |
| met_gpu_api.ko | vendor | gold:target:met_gpu_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_gpu_api/met_gpu_api.c; gold:vendor/mediatek/kernel_modules |
| met_ipi_api.ko | vendor | gold:target:met_ipi_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_ipi_api/met_ipi_api.c; gold:vendor/mediatek/kernel_modules |
| met_mcupm_api.ko | vendor | gold:target:met_mcupm_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_mcupm_api/met_mcupm_api.c; gold:vendor/mediatek/kernel_m |
| met_scmi_api.ko | vendor | gold:target:met_scmi_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_scmi_api/met_scmi_api.c; gold:vendor/mediatek/kernel_modu |
| met_sspm_api.ko | vendor | gold:target:met_sspm_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_sspm_api/met_sspm_api.c; gold:vendor/mediatek/kernel_modu |
| met_vcore_api.ko | vendor | gold:target:met_vcore_api; gold:vendor/mediatek/kernel_modules/met_drv_v3/default/met_api/met_vcore_api/met_vcore_api.c; gold:vendor/mediatek/kernel_m |
| meta.ko | vendor_boot | gold:text:meta |
| mkp.ko | vendor_boot | gold:target:mkp; gold:kernel_device_modules-6.6/drivers/misc/mediatek/pkvm_mkp/mkp.h; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mkp/mkp.h;  |
| mmprofile.ko | vendor_boot | gold:target:mmprofile; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mmp/mmprofile.h; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mmp/ |
| mmqos-common.ko | vendor_boot | gold:target:mmqos-common; gold:text:mmqos-common |
| mmqos-mt6833.ko | vendor_boot | gold:target:mmqos-mt6833; gold:kernel_device_modules-6.6/drivers/interconnect/mediatek/mmqos-mt6833.c; gold:text:mmqos-mt6833 |
| monitor_hang.ko | vendor_boot | gold:target:monitor_hang; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/monitor_hang; gold:text:monitor_hang |
| mrdump.ko | vendor_boot | gold:target:mrdump; gold:kernel_device_modules-6.6/drivers/misc/mediatek/include/mt-plat/mrdump.h; gold:dir:kernel_device_modules-6.6/drivers/misc/med |
| mt6315-regulator.ko | vendor_boot | gold:target:mt6315-regulator; gold:kernel_device_modules-6.6/drivers/regulator/mt6315-regulator.c; gold:kernel_device_modules-6.6/include/linux/regula |
| mt6359p-accdet.ko | vendor | gold:target:mt6359p-accdet; gold:kernel_device_modules-6.6/sound/soc/codecs/mt6359p-accdet.c; gold:kernel_device_modules-6.6/sound/soc/codecs/mt6359p- |
| mt6359p-regulator.ko | vendor_boot | gold:target:mt6359p-regulator; gold:kernel_device_modules-6.6/drivers/regulator/mt6359p-regulator.c; gold:kernel_device_modules-6.6/include/linux/regu |
| mt6359p_battery.ko | vendor_boot | gold:target:mt6359p_battery; gold:text:mt6359p_battery |
| mt635x-auxadc.ko | vendor_boot | gold:target:mt635x-auxadc; gold:kernel_device_modules-6.6/drivers/iio/adc/mt635x-auxadc.c; gold:kernel_device_modules-6.6/include/dt-bindings/iio/mt63 |
| mt6360-adc.ko | vendor_boot | gold:target:mt6360-adc; gold:kernel_device_modules-6.6/drivers/iio/adc/mt6360-adc.c; gold:text:mt6360-adc |
| mt6360-core.ko | vendor_boot | gold:target:mt6360-core; gold:kernel_device_modules-6.6/drivers/mfd/mt6360-core.c; gold:text:mt6360-core |
| mt6360-regulator.ko | vendor_boot | gold:target:mt6360-regulator; gold:kernel_device_modules-6.6/drivers/regulator/mt6360-regulator.c; gold:text:mt6360-regulator |
| mt6360_pmu_chg.ko | vendor_boot | gold:target:mt6360_pmu_chg; gold:kernel_device_modules-6.6/drivers/power/supply/mt6360_pmu_chg.c; gold:kernel_device_modules-6.6/drivers/power/supply/ |
| mt6397.ko | vendor_boot | gold:target:mt6397; gold:text:mt6397 |
| mt63xx-debug.ko | vendor_boot | gold:target:mt63xx-debug; gold:kernel_device_modules-6.6/drivers/mfd/mt63xx-debug.c; gold:text:mt63xx-debug |
| mt6577_auxadc.ko | vendor_boot | gold:target:mt6577_auxadc; gold:kernel_device_modules-6.6/drivers/iio/adc/mt6577_auxadc.c; gold:text:mt6577_auxadc |
| mt6833-mt6359p.ko | vendor | gold:target:mt6833-mt6359p; gold:kernel_device_modules-6.6/sound/soc/mediatek/mt6833/mt6833-mt6359p.c; gold:text:mt6833-mt6359p |
| mt6833_dcm.ko | vendor_boot | gold:target:mt6833_dcm; gold:text:mt6833_dcm |
| mtk-afe-external.ko | vendor | gold:text:afe-external |
| mtk-btcvsd.ko | vendor | gold:text:btcvsd |
| mtk-cmdq-drv-ext.ko | vendor_boot | gold:text:cmdq-drv-ext |
| mtk-composite.ko | vendor | gold:text:composite |
| mtk-cqdma.ko | vendor_boot | gold:text:cqdma |
| mtk-dvfsrc-devfreq.ko | vendor_boot | gold:text:dvfsrc-devfreq |
| mtk-dvfsrc-helper.ko | vendor_boot | gold:target:dvfsrc-helper; gold:kernel_device_modules-6.6/drivers/misc/mediatek/dvfsrc/dvfsrc-helper.c; gold:kernel_device_modules-6.6/drivers/misc/me |
| mtk-dvfsrc-regulator.ko | vendor_boot | gold:text:dvfsrc-regulator |
| mtk-dvfsrc-start.ko | vendor | gold:text:dvfsrc-start |
| mtk-dvfsrc.ko | vendor_boot | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/dvfsrc; gold:text:dvfsrc |
| mtk-emi.ko | vendor_boot | gold:target:emi; gold:kernel_device_modules-6.6/include/soc/mediatek/emi.h; gold:text:emi |
| mtk-icc-core.ko | vendor_boot | gold:text:icc-core |
| mtk-kpd.ko | vendor_boot | gold:text:kpd |
| mtk-lpm-dbg-common-v1.ko | vendor_boot | gold:text:lpm-dbg-common-v1 |
| mtk-lpm-dbg-mt6833.ko | vendor_boot | gold:text:lpm-dbg-mt6833 |
| mtk-lpm-plat-v1.ko | vendor_boot | gold:text:lpm-plat-v1 |
| mtk-lpm.ko | vendor_boot | gold:kernel_device_modules-6.6/drivers/misc/mediatek/lpm_legacy/inc/lpm.h; gold:kernel_device_modules-6.6/drivers/misc/mediatek/lpm/inc/lpm.h; gold:di |
| mtk-mbox.ko | vendor_boot | gold:kernel_device_modules-6.6/include/trace/events/mbox.h; gold:text:mbox |
| mtk-mmc-dbg.ko | vendor_boot | gold:text:mmc-dbg |
| mtk-mmc.ko | vendor_boot | gold:kernel_device_modules-6.6/drivers/net/ethernet/stmicro/stmmac/mmc.h; gold:dir:kernel_device_modules-6.6/drivers/mmc; gold:text:mmc |
| mtk-mmdvfs-debug.ko | vendor_boot | gold:text:mmdvfs-debug |
| mtk-mmdvfs.ko | vendor_boot | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/mmdvfs; gold:text:mmdvfs |
| mtk-mml-legacy.ko | vendor_boot | gold:text:mml-legacy |
| mtk-pm-domain-disable-unused.ko | vendor_boot | gold:target:mtk-pm-domain-disable-unused; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-pm-domain-disable-unused.c; gold:text:mtk-pm-domain- |
| mtk-pmic-keys.ko | vendor_boot | gold:target:mtk-pmic-keys; gold:kernel_device_modules-6.6/drivers/input/keyboard/mtk-pmic-keys.c; gold:text:mtk-pmic-keys |
| mtk-pmic-wrap.ko | vendor_boot | gold:target:mtk-pmic-wrap; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-pmic-wrap.c; gold:text:mtk-pmic-wrap |
| mtk-pwm.ko | vendor | gold:target:mtk-pwm; gold:text:mtk-pwm |
| mtk-scp-vow.ko | vendor | gold:target:mtk-scp-vow; gold:kernel_device_modules-6.6/sound/soc/mediatek/vow/mtk-scp-vow.c; gold:kernel_device_modules-6.6/sound/soc/mediatek/vow/mt |
| mtk-scpsys-bringup.ko | vendor_boot | gold:target:mtk-scpsys-bringup; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-scpsys-bringup.c; gold:text:mtk-scpsys-bringup |
| mtk-scpsys-mt6833.ko | vendor_boot | gold:target:mtk-scpsys-mt6833; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-scpsys-mt6833.c; gold:text:mtk-scpsys-mt6833 |
| mtk-scpsys.ko | vendor_boot | gold:target:mtk-scpsys; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-scpsys.c; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-scps |
| mtk-smi-dbg.ko | vendor_boot | gold:target:mtk-smi-dbg; gold:kernel_device_modules-6.6/drivers/misc/mediatek/smi/mtk-smi-dbg.h; gold:kernel_device_modules-6.6/drivers/misc/mediatek/ |
| mtk-smi.ko | vendor_boot | gold:target:mtk-smi; gold:kernel_device_modules-6.6/drivers/memory/mtk-smi.c; gold:text:mtk-smi |
| mtk-socinfo.ko | vendor_boot | gold:target:mtk-socinfo; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk-socinfo.c; gold:text:mtk-socinfo |
| mtk-sp-spk-amp.ko | vendor | gold:target:mtk-sp-spk-amp; gold:kernel_device_modules-6.6/sound/soc/mediatek/common/mtk-sp-spk-amp.c; gold:kernel_device_modules-6.6/sound/soc/mediat |
| mtk-spmi-pmic.ko | vendor_boot | gold:target:mtk-spmi-pmic; gold:kernel_device_modules-6.6/drivers/mfd/mtk-spmi-pmic.c; gold:text:mtk-spmi-pmic |
| mtk-uart-apdma.ko | vendor_boot | gold:target:mtk-uart-apdma; gold:kernel_device_modules-6.6/drivers/dma/mediatek/mtk-uart-apdma.h; gold:kernel_device_modules-6.6/drivers/dma/mediatek/ |
| mtk-vcodec-common.ko | vendor | gold:target:mtk-vcodec-common; gold:text:mtk-vcodec-common |
| mtk-vcodec-dec-v1.ko | vendor | gold:text:mtk-vcodec-dec |
| mtk-vcodec-enc-v1.ko | vendor | gold:text:mtk-vcodec-enc |
| mtk-vcu.ko | vendor | gold:target:mtk-vcu; gold:dir:kernel_device_modules-6.6/drivers/media/platform/mtk-vcu; gold:text:mtk-vcu |
| mtk-vow.ko | vendor | gold:target:mtk-vow; gold:text:mtk-vow |
| mtk_battery_oc_throttling.ko | vendor_boot | gold:text:battery_oc_throttling |
| mtk_bp_thl.ko | vendor_boot | gold:text:bp_thl |
| mtk_charger_algorithm_class.ko | vendor_boot | gold:text:charger_algorithm_class |
| mtk_charger_framework.ko | vendor_boot | gold:text:charger_framework |
| mtk_chg_type_det.ko | vendor_boot | gold:text:chg_type_det |
| mtk_cm_mgr.ko | vendor | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/cm_mgr; gold:text:cm_mgr |
| mtk_cm_mgr_mt6833.ko | vendor | gold:text:cm_mgr_mt6833 |
| mtk_core_ctl.ko | vendor | gold:target:core_ctl; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sched/core_ctl/core_ctl.c; gold:kernel_device_modules-6.6/drivers/misc/medi |
| mtk_cpu_power_throttling.ko | vendor | gold:text:cpu_power_throttling |
| mtk_cpuhp.ko | vendor_boot | gold:text:cpuhp |
| mtk_dcm.ko | vendor_boot | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/dcm; gold:text:dcm |
| mtk_disp_notify.ko | vendor_boot | gold:text:disp_notify |
| mtk_disp_sec.ko | vendor | gold:text:disp_sec |
| mtk_dramc.ko | vendor_boot | gold:target:dramc; gold:kernel_device_modules-6.6/drivers/memory/mediatek/dramc.c; gold:kernel_device_modules-6.6/include/soc/mediatek/dramc.h; gold:t |
| mtk_dynamic_loading_throttling.ko | vendor_boot | gold:text:dynamic_loading_throttling |
| mtk_fpsgo.ko | vendor | gold:target:fpsgo; gold:text:fpsgo |
| mtk_gpu_hal.ko | vendor_boot | gold:text:gpu_hal |
| mtk_gpu_qos.ko | vendor | gold:text:gpu_qos |
| mtk_gpufreq_mt6833.ko | vendor | gold:target:gpufreq_mt6833; gold:kernel_device_modules-6.6/drivers/gpu/mediatek/gpufreq/v2_legacy/gpufreq_mt6833.c; gold:kernel_device_modules-6.6/dri |
| mtk_gpufreq_wrapper.ko | vendor_boot | gold:text:gpufreq_wrapper |
| mtk_heap_debug.ko | vendor | gold:text:heap_debug |
| mtk_iommu.ko | vendor_boot | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/iommu; gold:text:iommu |
| mtk_jpeg.ko | vendor | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/jpeg; gold:text:jpeg |
| mtk_low_battery_throttling.ko | vendor_boot | gold:text:low_battery_throttling |
| mtk_md_power_throttling.ko | vendor | gold:text:md_power_throttling |
| mtk_mdpm.ko | vendor_boot | gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/mdpm; gold:text:mdpm |
| mtk_panel_ext.ko | vendor_boot | gold:target:mtk_panel_ext; gold:kernel_device_modules-6.6/drivers/gpu/drm/mediatek/mediatek_v2/mtk_panel_ext.h; gold:kernel_device_modules-6.6/drivers |
| mtk_pbm.ko | vendor_boot | gold:target:mtk_pbm; gold:kernel_device_modules-6.6/drivers/misc/mediatek/pbm/mtk_pbm.h; gold:kernel_device_modules-6.6/drivers/misc/mediatek/pbm/mtk_ |
| mtk_pd_adapter.ko | vendor_boot | gold:target:mtk_pd_adapter; gold:kernel_device_modules-6.6/drivers/power/supply/mtk_pd_adapter.c; gold:text:mtk_pd_adapter |
| mtk_pd_charging.ko | vendor_boot | gold:target:mtk_pd_charging; gold:text:mtk_pd_charging |
| mtk_pep20.ko | vendor_boot | gold:target:mtk_pep20; gold:text:mtk_pep20 |
| mtk_pep50.ko | vendor_boot | gold:target:mtk_pep50; gold:text:mtk_pep50 |
| mtk_perf_common.ko | vendor | gold:text:mtk_perf |
| mtk_perf_ioctl.ko | vendor | gold:target:mtk_perf_ioctl; gold:text:mtk_perf_ioctl |
| mtk_picachu.ko | vendor | gold:target:mtk_picachu; gold:kernel_device_modules-6.6/drivers/misc/mediatek/eem_v2/plat_k6853/mtk_picachu.c; gold:kernel_device_modules-6.6/drivers/ |
| mtk_ppm_v3.ko | vendor | gold:target:mtk_ppm_v3; gold:text:mtk_ppm_v3 |
| mtk_printk_ctrl.ko | vendor_boot | gold:target:mtk_printk_ctrl; gold:kernel_device_modules-6.6/drivers/misc/mediatek/include/mt-plat/mtk_printk_ctrl.h; gold:kernel_device_modules-6.6/dr |
| mtk_qos.ko | vendor | gold:target:mtk_qos; gold:text:mtk_qos |
| mtk_rpmsg_mbox.ko | vendor_boot | gold:target:mtk_rpmsg_mbox; gold:kernel_device_modules-6.6/drivers/rpmsg/mtk_rpmsg_mbox.c; gold:text:mtk_rpmsg_mbox |
| mtk_sec_heap.ko | vendor | gold:target:mtk_sec_heap; gold:kernel_device_modules-6.6/drivers/dma-buf/heaps/mtk_sec_heap.c; gold:kernel_device_modules-6.6/drivers/dma-buf/heaps/mt |
| mtk_sync.ko | vendor_boot | gold:target:mtk_sync; gold:kernel_device_modules-6.6/drivers/gpu/drm/mediatek/mediatek_v2/mtk_sync.h; gold:kernel_device_modules-6.6/drivers/gpu/drm/m |
| mtk_tinysys_ipi.ko | vendor_boot | gold:target:mtk_tinysys_ipi; gold:kernel_device_modules-6.6/drivers/soc/mediatek/mtk_tinysys_ipi.c; gold:kernel_device_modules-6.6/include/linux/soc/m |
| mtk_u_ether.ko | vendor | gold:target:mtk_u_ether; gold:text:mtk_u_ether |
| mtk_usb_f_rndis.ko | vendor | gold:target:mtk_usb_f_rndis; gold:text:mtk_usb_f_rndis |
| mtk_wdt.ko | vendor_boot | gold:target:mtk_wdt; gold:kernel_device_modules-6.6/drivers/watchdog/mtk_wdt.c; gold:text:mtk_wdt |
| musb_boost.ko | vendor | gold:target:musb_boost; gold:text:musb_boost |
| musb_hdrc.ko | vendor_boot | gold:target:musb_hdrc; gold:text:musb_hdrc |
| musb_main.ko | vendor_boot | gold:target:musb_main; gold:kernel_device_modules-6.6/drivers/misc/mediatek/usb/usb20/musb_main/musb_main.h; gold:dir:kernel_device_modules-6.6/driver |
| nanohub.ko | vendor | gold:target:nanohub; gold:kernel_device_modules-6.6/drivers/misc/mediatek/sensor/1.0/sensorHub/nanohub/nanohub.h; gold:kernel_device_modules-6.6/drive |
| nvmem-mt635x-efuse.ko | vendor | gold:target:nvmem-mt635x-efuse; gold:text:nvmem-mt635x-efuse |
| nvmem_mtk-devinfo.ko | vendor_boot | gold:target:nvmem_mtk-devinfo; gold:text:nvmem_mtk-devinfo |
| pd-chk-mt6833.ko | vendor_boot | gold:target:pd-chk-mt6833; gold:text:pd-chk-mt6833 |
| pd_dbg_info.ko | vendor_boot | gold:target:pd_dbg_info; gold:kernel_device_modules-6.6/drivers/misc/mediatek/typec/tcpc/pd_dbg_info.c; gold:kernel_device_modules-6.6/drivers/misc/me |
| phy-generic.ko | vendor_boot | gold:text:phy-generic |
| phy-mtk-tphy.ko | vendor_boot | gold:target:phy-mtk-tphy; gold:kernel_device_modules-6.6/drivers/phy/mediatek/phy-mtk-tphy.c; gold:text:phy-mtk-tphy |
| phy-mtk-ufs.ko | vendor_boot | gold:target:phy-mtk-ufs; gold:kernel_device_modules-6.6/drivers/phy/mediatek/phy-mtk-ufs.c; gold:text:phy-mtk-ufs |
| pidmap.ko | vendor_boot | gold:target:pidmap; gold:kernel_device_modules-6.6/drivers/misc/mediatek/pidmap/pidmap.c; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/pid |
| pinctrl-mt6833.ko | vendor_boot | gold:target:pinctrl-mt6833; gold:kernel_device_modules-6.6/drivers/pinctrl/mediatek/pinctrl-mt6833.c; gold:text:pinctrl-mt6833 |
| pinctrl-mtk-common-v2_debug.ko | vendor_boot | gold:target:pinctrl-mtk-common-v2_debug; gold:kernel_device_modules-6.6/drivers/pinctrl/mediatek/pinctrl-mtk-common-v2_debug.h; gold:kernel_device_mod |
| pinctrl-mtk-v2.ko | vendor_boot | gold:target:pinctrl-mtk-v2; gold:text:pinctrl-mtk-v2 |
| pmic_lbat_service.ko | vendor_boot | gold:target:pmic_lbat_service; gold:kernel_device_modules-6.6/drivers/misc/mediatek/power_throttling/pmic_lbat_service.h; gold:kernel_device_modules-6 |
| pwm-mtk-disp.ko | vendor_boot | gold:target:pwm-mtk-disp; gold:kernel_device_modules-6.6/drivers/pwm/pwm-mtk-disp.c; gold:text:pwm-mtk-disp |
| reboot-mode.ko | vendor_boot | gold:text:reboot-mode |
| regulator-vibrator.ko | vendor_boot | gold:target:regulator-vibrator; gold:kernel_device_modules-6.6/drivers/leds/regulator-vibrator.c; gold:text:regulator-vibrator |
| reset-ti-syscon.ko | vendor_boot | gold:target:reset-ti-syscon; gold:kernel_device_modules-6.6/drivers/reset/reset-ti-syscon.c; gold:text:reset-ti-syscon |
| rpmb-mtk.ko | vendor_boot | gold:target:rpmb-mtk; gold:kernel_device_modules-6.6/drivers/char/rpmb/rpmb-mtk.c; gold:kernel_device_modules-6.6/drivers/char/rpmb/rpmb-mtk.h; gold:t |
| rpmb.ko | vendor_boot | gold:target:rpmb; gold:kernel_device_modules-6.6/include/linux/rpmb.h; gold:dir:kernel_device_modules-6.6/drivers/char/rpmb; gold:text:rpmb |
| rps_perf.ko | vendor | gold:target:rps_perf; gold:kernel_device_modules-6.6/drivers/misc/mediatek/rps/rps_perf.c; gold:kernel_device_modules-6.6/drivers/misc/mediatek/rps/rp |
| rt-regmap.ko | vendor_boot | gold:target:rt-regmap; gold:kernel_device_modules-6.6/drivers/misc/mediatek/typec/tcpc/rt-regmap.c; gold:kernel_device_modules-6.6/drivers/misc/mediat |
| rt4831a_drv.ko | vendor_boot | gold:target:rt4831a_drv; gold:kernel_device_modules-6.6/drivers/misc/mediatek/gate_ic/rt4831a_drv.c; gold:text:rt4831a_drv |
| rt_pd_manager.ko | vendor_boot | gold:target:rt_pd_manager; gold:kernel_device_modules-6.6/drivers/misc/mediatek/typec/tcpc/rt_pd_manager.c; gold:kernel_device_modules-6.6/drivers/mis |
| rtc-mt6397.ko | vendor_boot | gold:target:rtc-mt6397; gold:kernel_device_modules-6.6/drivers/rtc/rtc-mt6397.c; gold:text:rtc-mt6397 |
| scheduler.ko | vendor | gold:target:scheduler; gold:text:scheduler |
| scp.ko | vendor | gold:target:scp; gold:kernel_device_modules-6.6/drivers/misc/mediatek/scp/include/scp.h; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/scp; |
| sec-rng.ko | vendor_boot | gold:target:sec-rng; gold:kernel_device_modules-6.6/drivers/char/hw_random/sec-rng.c; gold:text:sec-rng |
| sec.ko | vendor_boot | gold:target:sec; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/masp/asfv3/sec; gold:text:sec |
| snd-soc-mt6359.ko | vendor | gold:target:mt6359; gold:kernel_device_modules-6.6/sound/soc/codecs/mt6359.c; gold:kernel_device_modules-6.6/sound/soc/codecs/mt6359.h; gold:text:mt63 |
| snd-soc-mt6833-afe.ko | vendor | gold:text:mt6833-afe |
| snd-soc-mtk-common.ko | vendor | gold:text:mtk-common |
| snd-soc-rt5509.ko | vendor | gold:target:rt5509; gold:kernel_device_modules-6.6/sound/soc/codecs/rt5509.h; gold:kernel_device_modules-6.6/sound/soc/codecs/rt5509.c; gold:text:rt55 |
| spi-mt65xx.ko | vendor_boot | gold:target:spi-mt65xx; gold:kernel_device_modules-6.6/drivers/spi/spi-mt65xx.c; gold:kernel_device_modules-6.6/include/linux/platform_data/spi-mt65xx |
| spi_slave.ko | vendor_boot | gold:target:spi_slave; gold:kernel_device_modules-6.6/drivers/misc/mediatek/spi_slave_drv/spi_slave.h; gold:kernel_device_modules-6.6/drivers/misc/med |
| spmi-mtk-pmif.ko | vendor_boot | gold:target:spmi-mtk-pmif; gold:kernel_device_modules-6.6/drivers/spmi/spmi-mtk-pmif.c; gold:text:spmi-mtk-pmif |
| sspm.ko | vendor | gold:target:sspm; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/sspm; gold:text:sspm |
| st21nfc.ko | vendor_boot | gold:target:st21nfc; gold:kernel_device_modules-6.6/drivers/misc/mediatek/nfc/st21nfc/st21nfc.c; gold:kernel_device_modules-6.6/drivers/misc/mediatek/ |
| sub2af.ko | vendor | gold:target:sub2af; gold:text:sub2af |
| subaf.ko | vendor | gold:target:subaf; gold:text:subaf |
| syscon-reboot-mode.ko | vendor_boot | gold:text:syscon-reboot-mode |
| system_heap.ko | vendor_boot | gold:target:system_heap; gold:text:system_heap |
| task_turbo.ko | vendor | gold:target:task_turbo; gold:kernel_device_modules-6.6/drivers/misc/mediatek/task_turbo/task_turbo.h; gold:kernel_device_modules-6.6/drivers/misc/medi |
| tcpc_class.ko | vendor_boot | gold:target:tcpc_class; gold:text:tcpc_class |
| tcpc_mt6360.ko | vendor_boot | gold:target:tcpc_mt6360; gold:kernel_device_modules-6.6/drivers/misc/mediatek/typec/tcpc/tcpc_mt6360.c; gold:text:tcpc_mt6360 |
| tcpci_late_sync.ko | vendor_boot | gold:target:tcpci_late_sync; gold:kernel_device_modules-6.6/drivers/misc/mediatek/typec/tcpc/tcpci_late_sync.c; gold:text:tcpci_late_sync |
| teeperf.ko | vendor_boot | gold:target:teeperf; gold:dir:kernel_device_modules-6.6/drivers/tee/teeperf; gold:text:teeperf |
| thermal_interface.ko | vendor_boot | gold:target:thermal_interface; gold:kernel_device_modules-6.6/drivers/thermal/mediatek/thermal_interface.h; gold:kernel_device_modules-6.6/drivers/the |
| thermal_monitor.ko | vendor | gold:target:thermal_monitor; gold:text:thermal_monitor |
| trace_mmstat.ko | vendor | gold:target:trace_mmstat; gold:kernel_device_modules-6.6/drivers/misc/mediatek/mmstat/trace_mmstat.h; gold:kernel_device_modules-6.6/drivers/misc/medi |
| trusted_mem.ko | vendor | gold:target:trusted_mem; gold:dir:kernel_device_modules-6.6/drivers/misc/mediatek/trusted_mem; gold:text:trusted_mem |
| ufs-mediatek-dbg.ko | vendor_boot | gold:target:ufs-mediatek-dbg; gold:kernel_device_modules-6.6/drivers/ufs/ufs-mediatek-dbg.h; gold:kernel_device_modules-6.6/drivers/ufs/ufs-mediatek-d |
| ufs-mediatek-mod.ko | vendor_boot | gold:target:ufs-mediatek-mod; gold:text:ufs-mediatek-mod |
| uload_ind.ko | vendor_boot | gold:target:uload_ind; gold:kernel_device_modules-6.6/drivers/misc/mediatek/performance/include/uload_ind.h; gold:kernel_device_modules-6.6/drivers/mi |
| v4l2-flash-led-class.ko | vendor | gold:text:v4l2-flash-led-class |
| widevine_driver.ko | vendor | gold:target:widevine_driver; gold:kernel_device_modules-6.6/drivers/misc/mediatek/widevine_drm/widevine_driver.h; gold:kernel_device_modules-6.6/drive |
| wlan_drv_gen4m.ko | vendor | gold:text:wlan_drv_gen4m |
| wmt_chrdev_wifi.ko | vendor | gold:text:wmt_chrdev_wifi |
| wmt_drv.ko | vendor | gold:text:wmt_drv |
| zram.ko | vendor_boot | gold:text:zram |
