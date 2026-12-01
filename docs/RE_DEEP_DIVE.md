# LH8n source-less modules: static RE dossiers

39 modules with no matching source in Gold 6.6 or the 6.12 reference.
All facts below are recovered from the stripped stock `.ko` files with `nm`, `strings`, `modinfo`.

## adaptive-ts.ko

- partition: `vendor_boot` | size: 130032 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_disp_notify, opsMediator`
- aliases: `-`
- named functions: **78** (showing 18)

```text
  chartohex
  cleanup_module
  controller_init_finish
  controller_match_work
  controller_uninit_finish
  _copy_from_user
  _copy_from_user.137
  _copy_to_user
  _copy_to_user.145
  custom_mistouch_read
  custom_mistouch_write
  dsp_event_callback
  edge_reject_switch_proc_read
  edge_reject_switch_proc_write
  ext_tp_fucntion
  gesture_clear_data
  gesture_data_read
  gesture_data_write
```

- kernel API use: input (1); of/dt (4); sysfs (3); proc (1); power_supply (2); work/timer (1); memory (3)
- proc/sys nodes: `[tran_touch-INFO]%s %d:sysfs_create_group() gesture succeeded!!`; `3[tran_touch-ERROR]%s %d:sysfs_create_group() gesture failed!!`; `sysfs_create_link`; `sysfs_remove_group`; `sysfs_create_group`; `proc_create`
- vendor/DT strings: `3[tran_touch-ERROR]%s %d:create tran selftest proc entry failed`; `Tran Touch`; `3[tran_touch-ERROR]%s %d:tran platform is NULL!`; `tran-tpd`; `[tran_touch-INFO]%s %d:resume recover tran report rate state = %d`; `goodix`
- log strings: `[tran_touch-INFO]%s %d:Don't register reason %s`; `3[tran_touch-ERROR]%s %d:bootmode don't load touch !`; `[tran_touch-INFO]%s %d:start load controller vendor:%s ic:%s`; `3[tran_touch-ERROR]%s %d:tran_platform_t is NULL!`; `3[tran_touch-ERROR]%s %d:Create tp_report_rate_switch node fail`; `[tran_touch-INFO]%s %d:--`

## aw862xx_haptic.ko

- partition: `vendor_boot` | size: 327568 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `i2c:haptic_nv`
- named functions: **220** (showing 18)

```text
  activate_mode_show
  activate_mode_store
  activate_show
  activate_store
  aw8624_calculate_cali_data
  aw8624_check_qualify
  aw8624_cont_config
  aw8624_creat_node
  aw8624_get_f0
  aw8624_get_fifo_addr
  aw8624_get_first_wave_addr
  aw8624_get_gain
  aw8624_get_glb_state
  aw8624_get_irq_state
  aw8624_get_lra_resistance
  aw8624_get_osc_status
  aw8624_get_prctmode
  aw8624_get_ram_data
```

- kernel API use: i2c (5); gpio (4); irq (5); input (4); of/dt (5); sysfs (1); proc (2); work/timer (2); memory (3); probe (1)
- proc/sys nodes: `proc_create`; `sysfs_create_group`
- vendor/DT strings: `6[%s][%04d]%s: aw86224 or aw86225 detected`; `6[%s][%04d]%s: aw86214 detected`; `6[%s][%04d]%s: detected aw8624.`; `6[%s][%04d]%s: aw86223 detected`; `awinic,haptic_nv`; `description=AWINIC Haptic Driver`
- log strings: `3[%s][%04d]%s: input config failed`; `3[%s][%04d]%s: flag is error`; `3[%s][%04d]%s: chip uvlo int error`; `3[%s][%04d]%s: check_functionality failed`; `3[%s][%04d]%s: int request failed`; `3[%s][%04d]%s: aw_haptic->effect_id is error`
- firmware: `aw8624_osc_rtp_24K_5s.bin`; `aw8624_rtp.bin`; `aw8624_rtp_lighthouse.bin`; `aw8624_rtp_silk.bin`; `aw8622x_osc_rtp_12K_10s.bin`; `aw8622x_rtp.bin`

## camera_rsc_isp60.ko

- partition: `vendor` | size: 182376 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk-cmdq-drv-ext, mtk-smi, irq-dbg`
- aliases: `-`
- named functions: **52** (showing 18)

```text
  cleanup_module
  CmdqRSCHW
  compat_get_RSC_deque_req_data
  compat_get_RSC_enque_req_data
  compat_get_RSC_read_register_data
  compat_put_RSC_deque_req_data
  compat_put_RSC_enque_req_data
  compat_put_RSC_read_register_data
  _copy_from_user
  _copy_to_user
  deque_request
  enque_request
  init_frame
  init_module
  init_request
  init_ring_ctl
  ISP_Irq_RSC
  ISP_TaskletFunc_RSC
```

- kernel API use: irq (8); of/dt (4); sysfs (1); clk (5); work/timer (2); memory (6)
- proc/sys nodes: `device_create`; `__class_create`
- vendor/DT strings: `drivers/misc/mediatek/cameraisp/rsc/isp_6s/camera_rsc.c`; `mediatek,larb`; `mediatek,rsc`
- log strings: `6[STALN][%s] Failed to enque request, check cb`; `6[RSC]RSC_ENQUE copy_from_user failed`; `6[RSC]put_user failed`; `6[RSC]alloc_chrdev_region failed, %d`; `6[RSC]RSC_DEQUE_REQ frmcfg failed`; `6[RSC]COMPAT_RSC_ENQUE_REQ error!!!`

## ccci_md_clk.ko

- partition: `vendor` | size: 13800 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `ccci_util_lib`
- aliases: `-`
- named functions: **2** (showing 2)

```text
  init_module
  md_clk_probe
```

- kernel API use: clk (4)
- vendor/DT strings: `mediatek,ccci_md_clk`

## ccci_rtc.ko

- partition: `vendor` | size: 15360 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `ccci_util_lib`
- aliases: `-`
- named functions: **3** (showing 3)

```text
  ccci_rtc_probe
  init_module
  mtk_crystal_exist_status
```

- kernel API use: memory (1)
- vendor/DT strings: `mediatek,md_ccci_rtc`

## flashlights-aw36515.ko

- partition: `vendor` | size: 50688 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `flashlight`
- aliases: `of:N*T*Cmediatek,flashlights_aw36515, of:N*T*Cmediatek,flashlights_aw36515C*`
- named functions: **19** (showing 18)

```text
  aw36515_enable
  aw36515_i2c_probe
  aw36515_i2c_remove
  aw36515_init
  aw36515_ioctl
  aw36515_open
  aw36515_probe
  aw36515_release
  aw36515_remove
  aw36515_set_driver
  aw36515_set_level
  aw36515_strobe_store
  aw36515_timer_func_ch1
  aw36515_timer_func_ch2
  aw36515_uninit
  aw36515_work_disable_ch1
  aw36515_work_disable_ch2
  cleanup_module
```

- kernel API use: i2c (4); of/dt (2); work/timer (1); memory (2); probe (1)
- vendor/DT strings: `flashlights-aw36515`; `mediatek,flashlights_aw36515`; `mediatek,strobe_main`; `author=Jie.Liu <jie.liu@transsion.com>`; `description=Texas Instruments aw36515 flash driver`
- log strings: `6flashlights_aw36515: %s: Failed to init (%s)`; `3flashlights_aw36515: %s: FLASH_IOC_GET_DUTY_CURRENT is error,sub_duty must < 2`; `6flashlights_aw36515: %s: Failed to register platform driver`; `6flashlights_aw36515: %s: Failed with error channel`; `6flashlights_aw36515: %s: Failed to init pinctrl.`; `6flashlights_aw36515: %s: failed writing at 0x%02x`

## ft8726_fhdp_dsi_vdo_tm_tm_lh8n.ko

- partition: `vendor_boot` | size: 304792 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_panel_ext, mediatek-drm, opsMediator, tran_drm_panel_i2c`
- aliases: `of:N*T*Cft8726,fhdp,dsi,vdo,tm,tm,lh8n, of:N*T*Cft8726,fhdp,dsi,vdo,tm,tm,lh8nC*`
- named functions: **13** (showing 13)

```text
  cleanup_module
  init_module
  lcm_disable
  lcm_enable
  lcm_get_modes
  lcm_prepare
  lcm_probe
  lcm_remove
  lcm_shutdown
  lcm_unprepare
  mtk_panel_ext_param_set
  panel_ata_check
  panel_ext_reset
```

- kernel API use: gpio (4); of/dt (3); regulator (5); drm/panel (10)
- vendor/DT strings: `depends=mtk_panel_ext,mediatek-drm,opsMediator,tran_drm_panel_i2c`
- log strings: `3[error]%s: cannot get ctx->bias_neg %ld`; `error %zd writing seq: %ph`; `failed to add mode %ux%ux@%u`; `3[error]cannot get reset-gpios %ld`; `[error]%s: cannot get reset_gpio %ld`; `3[error]%s: cannot get ctx->bias_pos %ld`

## ili7807s_fhdp_dsi_vdo_txd_boe_lh8n.ko

- partition: `vendor_boot` | size: 324736 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_panel_ext, mediatek-drm, opsMediator, tran_drm_panel_i2c`
- aliases: `of:N*T*Cili7807s,fhdp,dsi,vdo,txd,boe,lh8n, of:N*T*Cili7807s,fhdp,dsi,vdo,txd,boe,lh8nC*`
- named functions: **14** (showing 14)

```text
  cleanup_module
  init_module
  lcm_disable
  lcm_disable_vdd
  lcm_enable
  lcm_get_modes
  lcm_panel_init
  lcm_prepare
  lcm_probe
  lcm_remove
  lcm_unprepare
  mtk_panel_ext_param_set
  panel_ata_check
  panel_ext_reset
```

- kernel API use: gpio (4); of/dt (3); regulator (5); drm/panel (10)
- vendor/DT strings: `depends=mtk_panel_ext,mediatek-drm,opsMediator,tran_drm_panel_i2c`
- log strings: `error %zd writing seq: %ph`; `failed to add mode %ux%ux@%u`; `3[error]cannot get reset-gpios %ld`; `[error]%s: cannot get reset_gpio %ld`; `<%s>disable vdd error!ret[%d]`; `<%s:%d>enable vdd error!ret[%d]`

## leds-aw22xxx.ko

- partition: `vendor_boot` | size: 84448 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `i2c:aw22xxx_led`
- named functions: **39** (showing 18)

```text
  aw22xxx_brightness_work
  aw22xxx_cfg_loaded
  aw22xxx_cfg_show
  aw22xxx_cfg_store
  aw22xxx_cfg_work_routine
  aw22xxx_effect_show
  aw22xxx_effect_store
  aw22xxx_fw_loaded
  aw22xxx_fw_show
  aw22xxx_fw_store
  aw22xxx_fw_timer_func
  aw22xxx_fw_work_routine
  aw22xxx_gain_show
  aw22xxx_gain_store
  aw22xxx_hwen_show
  aw22xxx_hwen_store
  aw22xxx_hw_reset
  aw22xxx_i2c_probe
```

- kernel API use: i2c (5); gpio (5); irq (3); of/dt (4); sysfs (4); work/timer (1); memory (1); probe (1)
- proc/sys nodes: `%s : sysfs_create_link failed`; `%s:sysfs_create_group fail`; `sysfs_remove_group`; `sysfs_create_group`; `sysfs_create_link`; `device_create_file`
- vendor/DT strings: `awinic,aw22xxx_led`; `6%s: chipid: aw22127`; `6%s: chipid: aw22118`
- log strings: `3%s: i2c_write cnt=%d error=%d`; `%s: int request failed`; `%s: aw22xxx_read_chipid failed ret=%d`; `3%s: fw update failed, please reset phone`; `%s: rst request failed`; `3%s: i2c master send error`
- firmware: `lamp1_dyna_allon.bin`; `lamp1_dyna_charging.bin`; `lamp1_dyna_flash.bin`; `lamp1_dyna_double_flash.bin`; `lamp1_dyna_incoming.bin`; `lamp1_static_game.bin`

## look_around.ko

- partition: `vendor` | size: 25424 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `transsion_tranlog`
- aliases: `-`
- named functions: **8** (showing 8)

```text
  check_page_look_around_ref_handler
  cleanup_module
  init_module
  kswapd_optimizate_around_status_change
  look_around_handler
  look_around_migrate_page_handler
  page_referenced_look_around
  test_clear_look_around_ref_handler
```

- vendor/DT strings: `../vendor/transsion/spd/vendor_vnd/feature/look_around/look_around.c`
- log strings: `3register look_around vendor_hooks failed! ret=%d`; `3register check_page_look_around_ref vendor_hooks failed! ret=%d`; `3%s get cloud id error! %s, default enable look around function`; `3%s get %s value failed, default enable look around function`

## mtk-mmc-autok.ko

- partition: `vendor_boot` | size: 241952 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **30** (showing 18)

```text
  autok_adjust_param
  autok_check_scan_res64
  autok_check_scan_res64_new
  autok_execute_tuning
  autok_init_hs200
  autok_init_hs400
  autok_init_sdr104
  autok_low_speed_switch_edge
  autok_msdc_tx_setting
  autok_pad_dly_sel
  autok_path_sel
  autok_result_dump
  autok_send_tune_cmd
  autok_tuning_parameter_init
  autok_vcore_merge_sel
  emmc_execute_autok
  emmc_execute_dvfs_autok
  execute_cmd_online_tuning
```

- kernel API use: memory (2)
- vendor/DT strings: `description=MediaTek SD/MMC Autok Driver`
- log strings: `6[AUTOK cmd] ======HS400 Failed======`; `6[AUTOK]Warning: 1T > %d`; `6[AUTOK] ======Autok Failed======`; `6[AUTOK] ======HS400 Failed======`; `6[AUTOK] ======Autok HS200 Failed======`; `6[AUTOK cmd] ======HS200 Failed======`

## mtk_mm_heap.ko

- partition: `vendor_boot` | size: 9224 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **1** (showing 1)

```text
  init_module
```


## mtk_tran_hvdcp20.ko

- partition: `vendor_boot` | size: 85968 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tran_common_class, charger_class, mtk_charger_framework, mtk_charger_algorithm_class`
- aliases: `of:N*T*Cmediatek,charger,hvdcp20, of:N*T*Cmediatek,charger,hvdcp20C*`
- named functions: **58** (showing 18)

```text
  cleanup_module
  hvdcp20_get_debug_level
  _hvdcp20_get_prop
  hvdcp20_hal_charger_enable_chip
  hvdcp20_hal_enable_cable_drop_comp
  hvdcp20_hal_enable_charger
  hvdcp20_hal_enable_termination
  hvdcp20_hal_enable_vbus_ovp
  hvdcp20_hal_get_bypass_energy
  hvdcp20_hal_get_bypass_status
  hvdcp20_hal_get_charger_cnt
  hvdcp20_hal_get_charger_type
  hvdcp20_hal_get_charging_current
  hvdcp20_hal_get_ibat
  hvdcp20_hal_get_input_current
  hvdcp20_hal_get_log_level
  hvdcp20_hal_get_min_charging_current
  hvdcp20_hal_get_min_input_current
```

- kernel API use: of/dt (1); power_supply (10)
- vendor/DT strings: `mediatek,charger,hvdcp20`; `author=qiuwei.wang <qiuwei.wang@transsion.com>`
- log strings: `5%s: get vbus failed: %d`; `5%s: Error : can't find primary charger`; `5%s: failed, ret = %d`; `5%s: failed, cable out`; `5%s: Error : can't find secondary charger`; `5%s: Error : can't find hvdcp20_chg charger`

## mtk_tran_tc30.ko

- partition: `vendor_boot` | size: 82352 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tran_common_class, charger_class, mtk_charger_framework, mtk_charger_algorithm_class`
- aliases: `of:N*T*Cmediatek,charger,tc30, of:N*T*Cmediatek,charger,tc30C*`
- named functions: **53** (showing 18)

```text
  cleanup_module
  init_module
  mtk_tc30_probe
  mtk_tc30_remove
  mtk_tc30_shutdown
  ta_dev_set_tc30_gpio_enable
  ta_dev_set_usb_ctrl_tc30
  tc30_get_debug_level
  _tc30_get_prop
  tc30_hal_charger_enable_chip
  tc30_hal_enable_cable_drop_comp
  tc30_hal_enable_charger
  tc30_hal_enable_termination
  tc30_hal_enable_vbus_ovp
  tc30_hal_get_bypass_energy
  tc30_hal_get_bypass_status
  tc30_hal_get_charger_cnt
  tc30_hal_get_charger_type
```

- kernel API use: of/dt (1); power_supply (10)
- vendor/DT strings: `mediatek,charger,tc30`; `author=qiuwei.wang <qiuwei.wang@transsion.com>`
- log strings: `5%s: get vbus failed: %d`; `5%s: Error : can't find primary charger`; `5%s: failed, ret = %d`; `5%s: failed, cable out`; `5%s: Error : can't find secondary charger`; `5%s: error state:%d`

## opsMediator.ko

- partition: `vendor_boot` | size: 16176 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **10** (showing 10)

```text
  cleanup_module
  init_module
  tran_call_lcm_disable_vdd
  tran_call_tp_cmd_handle
  tran_dsp_notifier_call_chain
  tran_dsp_register_client
  tran_dsp_unregister_client
  tran_register_tp_func
  __typeid__ZTSFjjPvE_global_addr
  __typeid__ZTSFvvE_global_addr
```

- vendor/DT strings: `[OPS_MEDIATOR]%s %d:tran interface module exit`; `[OPS_MEDIATOR]%s %d:tran interface module init`; `author=<Transsion_BSP@transsion.com>`; `description=Transsion touch panel driver`

## pca_rfc_ta.ko

- partition: `vendor_boot` | size: 30936 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `prop_ta_class, tran_auto_test, adapter_class, tcpc_class`
- aliases: `of:N*T*Crichtek,pca_rfc_ta, of:N*T*Crichtek,pca_rfc_taC*`
- named functions: **15** (showing 15)

```text
  cleanup_module
  init_module
  pca_get_rfc_switch_status
  pca_rfc_authenticate_ta
  pca_rfc_enable_wdt
  pca_rfc_get_measure_cap
  pca_rfc_get_status
  pca_rfc_get_ta_fw
  pca_rfc_is_cc
  pca_rfc_probe
  pca_rfc_remove
  pca_rfc_send_hardreset
  pca_rfc_set_cap
  pca_rfc_set_wdt
  pca_rfc_tcp_notifier_call
```

- kernel API use: of/dt (3); power_supply (2)
- log strings: `Get ita_step failed`; `Get ita_gap_cv_mode failed`; `Get ita_gap_per_vstep failed`; `Get vta_step failed`

## pnpmgr.ko

- partition: `vendor` | size: 175152 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_fpsgo`
- aliases: `-`
- named functions: **111** (showing 18)

```text
  aa_retarget_show
  aa_retarget_store
  activity_show
  activity_store
  adjust_loading_show
  adjust_loading_store
  bhr_opp_show
  bhr_opp_store
  bhr_show
  bhr_store
  boost_affinity_show
  boost_affinity_store
  boost_enable_show
  boost_enable_store
  boost_mode_show
  boost_mode_store
  cleanup_module
  _copy_from_user
```

- kernel API use: sysfs (4); memory (2)
- proc/sys nodes: `device_create`; `__class_create`; `sysfs_remove_group`; `sysfs_create_group`; `sysfs_notify`
- log strings: `3[pnpmgr]%s: set fpsgo fstb_soft_level failed, ret=%d`; `3[pnpmgr]%s: set fpsgo short_rescue_ns failed, ret=%d`; `3[pnpmgr]%s: set fpsgo margin_mode_dbnc_a failed, ret=%d`; `3[pnpmgr]%s: set fpsgo gbe_enable2 failed, ret=%d`; `3[pnpmgr]%s: set fpsgo gbe_enable1 failed, ret=%d`; `3[pnpmgr]%s: set fpsgo rescue_percent failed, ret=%d`

## prop_ta_class.ko

- partition: `vendor_boot` | size: 40168 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **43** (showing 18)

```text
  cleanup_module
  devm_prop_ta_classdev_register
  devm_prop_ta_classdev_release
  init_module
  prop_ta_classdev_register
  prop_ta_classdev_resume
  prop_ta_classdev_suspend
  prop_ta_classdev_unregister
  prop_ta_device_authentication
  prop_ta_device_enable_wdt
  prop_ta_device_get_by_name
  prop_ta_device_get_datecode
  prop_ta_device_get_fwcode
  prop_ta_device_get_max_current
  prop_ta_device_get_max_power_duration
  prop_ta_device_get_max_voltage
  prop_ta_device_get_mfinfo
  prop_ta_device_get_min_current
```

- kernel API use: sysfs (1)
- proc/sys nodes: `__class_create`; `device_create_with_groups`

## rfc_ta.ko

- partition: `vendor_boot` | size: 52024 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tran_common_class, charger_class, prop_ta_class`
- aliases: `of:N*T*Crichtek,rfc_ta, of:N*T*Crichtek,rfc_taC*, i2c:rfc_ta`
- named functions: **42** (showing 18)

```text
  cleanup_module
  init_module
  rfc_prop_ta_authentication
  rfc_prop_ta_enable_wdt
  rfc_prop_ta_get_datecode
  rfc_prop_ta_get_fwcode
  rfc_prop_ta_get_max_current
  rfc_prop_ta_get_max_power_duration
  rfc_prop_ta_get_max_voltage
  rfc_prop_ta_get_mfinfo
  rfc_prop_ta_get_min_current
  rfc_prop_ta_get_min_voltage
  rfc_prop_ta_get_output_control_support
  rfc_prop_ta_get_output_current
  rfc_prop_ta_get_output_voltage
  rfc_prop_ta_get_output_voltage_current
  rfc_prop_ta_get_power_limit
  rfc_prop_ta_get_status
```

- kernel API use: i2c (3); power_supply (3); probe (1)
- log strings: `get output control support failed:%d`

## sd_tray.ko

- partition: `vendor_boot` | size: 13688 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **5** (showing 5)

```text
  cleanup_module
  init_module
  sd_tray_proc_open
  sd_tray_proc_show
  tran_get_sd_tray_insert_status
```

- kernel API use: proc (1)
- proc/sys nodes: `proc_create`

## shrink_slabd.ko

- partition: `vendor` | size: 22104 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `transsion_tranlog`
- aliases: `-`
- named functions: **7** (showing 7)

```text
  cleanup_module
  init_module
  kshrink_slabd_func
  kswapd_optimizate_slab_status_change
  set_async_slabd_cpus
  should_shrink_async
  wakeup_shrink_slabd
```

- log strings: `3register_trace_android_vh_shrink_slab_bypass failed! ret=%d`; `3Failed to start shrink_slabd on node 0`; `3%s get cloud id error! %s, default enable async shrink_slab kernel thread`; `3%s get %s value failed, default enable async shrink_slab kernel thread`

## snd-soc-fs1599.ko

- partition: `vendor` | size: 135008 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `foursemi:fs15xx, of:N*T*Cfoursemi,fs15xx, of:N*T*Cfoursemi,fs15xxC*, i2c:fs15xx`
- named functions: **129** (showing 18)

```text
  cleanup_module
  _copy_from_user
  _copy_to_user
  exfsm_i2c_probe
  exfsm_i2c_remove
  fs15xx_ops
  fs15xx_reg_init
  fs15xx_set_mute
  fs15xx_shut_down
  fs15xx_start_up
  fsm_access_key
  fsm_add_card_controls
  fsm_add_codec_controls
  fsm_alloc_mem
  fsm_amp_select_get
  fsm_amp_select_put
  fsm_amp_switch_get
  fsm_amp_switch_put
```

- kernel API use: i2c (4); gpio (4); irq (4); of/dt (2); power_supply (1); work/timer (1); memory (1); misc (1); probe (1)
- vendor/DT strings: `fs1599.fsm`
- log strings: `3%s: %02X: update reg:%02X failed:%d`; `failed to request IRQ %d: %d`; `3%s: %02X: reading %zu bytes failed:%d`; `3%s: try init failed: %d`; `3%s: set bf:%04X failed`; `3%s: %02X: get MT[%d] info failed`

## tkv.ko

- partition: `vendor_boot` | size: 22064 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **8** (showing 8)

```text
  cleanup_module
  _copy_from_user
  get_tkv_base
  init_module
  tkv_get_cmd
  tkv_proc_open
  tkv_proc_show
  tkv_proc_write
```

- kernel API use: of/dt (2); proc (1)
- proc/sys nodes: `create /proc/tkv`; `proc_create`
- log strings: `%s: failed to get /chosen`; `%s: failed to get bootargs`

## tkv_recovery.ko

- partition: `vendor_boot` | size: 22256 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **8** (showing 8)

```text
  cleanup_module
  _copy_from_user
  get_tkv_recovery_base
  init_module
  tkv_recovery_get_cmd
  tkv_recovery_proc_open
  tkv_recovery_proc_show
  tkv_recovery_proc_write
```

- kernel API use: of/dt (2); proc (1)
- proc/sys nodes: `create /proc/tkv_recovery`; `proc_create`
- log strings: `%s: failed to get /chosen`; `%s: failed to get bootargs`

## tnek.ko

- partition: `vendor_boot` | size: 32864 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **18** (showing 18)

```text
  cleanup_module
  _copy_from_user
  _copy_to_user
  init_module
  tnek_api_exit
  tnek_api_init
  tnek_caller_api
  tnek_create_node
  tnek_free_node
  tnek_get_node_from_list
  tnek_get_tne_queue_len
  tnek_ioctl
  tnek_open
  tnek_poll
  tnek_read
  tnek_release
  tnek_wake_up_poll_and_read
  tnek_write
```

- kernel API use: irq (2); memory (2); misc (1)
- vendor/DT strings: `author=Transsion. SPD_TI`; `description=Transsion TNE Kernel Driver`
- log strings: `tnek: misc_register failed!`

## tran_auto_test.ko

- partition: `vendor_boot` | size: 55736 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tcpc_class, charger_class, adapter_class, mtk_charger_algorithm_class, mtk_charger_framework, thermal_interface, tran_common_class`
- aliases: `-`
- named functions: **19** (showing 18)

```text
  cleanup_module
  info_get
  info_set
  init_module
  pd_tcp_notifier_call
  tran_auto_test_set_property
  tran_get_chg_type
  tran_prop_is_writeable
  tran_psy_get_property
  tran_psy_set_property
  tran_sysfs_show
  tran_sysfs_store
  tran_test_check_psy
  tran_test_probe
  tran_test_remove
  tran_test_resume
  tran_test_suspend
  __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoiE_global_addr
```

- kernel API use: of/dt (2); sysfs (1); power_supply (8); thermal (3)
- proc/sys nodes: `sysfs_create_group`; `tran_sysfs_show`; `tran_sysfs_show.cfi_jt`; `tran_sysfs_store.cfi_jt`; `tran_test_sysfs_attrs`; `__typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoiE_global_addr`
- vendor/DT strings: `tran-auto-test`; `tran,auto_test`; `author=MediaTek`
- log strings: `3%s: Failed to register tat psy`; `3%s: get batt_psy failed`; `3get chg type failed, ret = %d`; `3%s: get master_charger_psy failed`; `3get vbus failed, ret = %d`; `3Failed to register battery psy`

## tran_battery_aging.ko

- partition: `vendor_boot` | size: 46152 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tran_chg`
- aliases: `of:N*T*Ctran,chg_aging, of:N*T*Ctran,chg_agingC*`
- named functions: **11** (showing 11)

```text
  AGING_FG_show
  battery_fg_aging
  cleanup_module
  ESTIMATE_RATE_show
  init_module
  PLUG_TIMES_show
  show_aging_calculate
  show_aging_reset
  store_aging_calculate
  store_aging_reset
  tran_aging_probe
```

- kernel API use: of/dt (1); sysfs (1)
- proc/sys nodes: `device_create_file`
- vendor/DT strings: `tran,chg_aging`
- log strings: `5phone_master [tran_aging_driver_init] done`; `5phone_master  failed to driver register`; `5Get tran_aging_parse_dt default failed`; `5Get battery_aging_module failed`

## tran_chg.ko

- partition: `vendor_boot` | size: 83704 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_charger_algorithm_class, charger_class, tran_common_class, thermal_interface`
- aliases: `of:N*T*Ctran,chg_fun, of:N*T*Ctran,chg_funC*`
- named functions: **35** (showing 18)

```text
  aging_mode_setup
  change_current_by_pcb_temp
  change_current_by_temp
  charger_current
  cleanup_module
  _copy_from_user
  get_temp_status
  init_module
  limit_current_write
  saletoll_get_addtion_time
  saletool_fg_accumulative
  set_charger_current
  set_jeita_charging_current
  set_jeita_charging_topoff_voltage
  show_battery_qmax
  show_CHG_CAPACITY_TEST
  show_fg_coulomb
  show_tran_bat_temp
```

- kernel API use: of/dt (5); sysfs (1); proc (3); power_supply (5); thermal (1); memory (1)
- proc/sys nodes: `1Error: Could not initialize /proc/tran_proc_limit_current_file`; `device_create_file`; `proc_create`
- vendor/DT strings: `tran,chg_fun`
- log strings: `5Get jeita_t2_to_t3_input_cur failed`; `5%s failed to driver register`; `5Get wireless_pcb_temp_step_two failed`; `5Get jeita_below_t0_topoff_voltage failed`; `5Get jeita_t2_to_t3_topoff_voltage failed`; `5Get jeita_t2_to_t3_chg_cur failed`

## tran_fp.ko

- partition: `vendor_boot` | size: 296848 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `spi-mt65xx, mcDrvModule, mtk_disp_notify`
- aliases: `of:N*T*Ctran_fp, of:N*T*Ctran_fpC*, of:N*T*Ctran_fp, of:N*T*Ctran_fpC*`
- named functions: **156** (showing 18)

```text
  cdf_fb_notifier_callback
  cdf_fp_irq_init
  cdfinger_customize_input_init
  cdfinger_interrupt_handler
  cdfinger_mode_init
  cdfinger_release_wakelock
  cdfinger_report_key_legacy
  cdfinger_thread_func
  cdfinger_wake_lock
  cdf_key_nav_adjust_type_value
  cdf_proc_deinit
  cdf_proc_init
  cdf_spi_transfer
  cf_fb_notifier_callback
  cf_fp_irq_deinit
  cf_fp_irq_init
  cf_proc_deinit
  cf_proc_init
```

- kernel API use: spi (1); gpio (7); irq (10); input (6); of/dt (7); sysfs (3); proc (2); regulator (7); work/timer (2); memory (3); misc (1)
- proc/sys nodes: `silfp_proc_create_node`; `3[Tran_FP][Error][%s][%d]%s, Failed to create /sys/kernel/tran_fp/vendor_name node`; `3[Tran_FP][Error][%s][%d]Create entry %s under /proc/ error!`; `3[Tran_FP][Error][%s][%d]%s, Failed to create /sys/kernel/tran_fp dir`; `3[Tran_FP][Error][%s][%d] sysfs_create_group failed`; `3[Tran_FP][Error][%s][%d] silfp_proc_create_node failed! retval = %d`
- vendor/DT strings: `FOCALTECH`; `6[Tran_FP][Info][%s][%d]this is G6 type optical finger chip without mcu or capacitance finger chip of Goodix`; `6[Tran_FP][Info][%s][%d]this is side type capacitance finger chip of Goodix`; `3[Tran_FP][Error][%s][%d][tran]cannot set spi default state, ret = %d`; `3[Tran_FP][Error][%s][%d]tran doesn't support this command(%#08x), _IOC_TYPE(cmd) = %c, _IOC_NR(cmd) = %#08x`; `6[Tran_FP][Info][%s][%d]chipone get irq`
- log strings: `6[Tran_FP][Info][%s][%d] entered!`; `3[Tran_FP][Error][%s][%d]resource_init failed! status = %d`; `3[Tran_FP][Error][%s][%d] tran_fp_input_init failed`; `6[Tran_FP][Debug][%s][%d] Linux Version %s`; `6[Tran_FP][Info][%s][%d] unregister lcm callback`; `3[Tran_FP][Error][%s][%d]Failed to copy data to user`

## tran_fre.ko

- partition: `vendor` | size: 208824 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `mtk_fpsgo`
- aliases: `-`
- named functions: **102** (showing 18)

```text
  cleanup_module
  __cmp_heavy_thr
  __cmp_pattern_idx
  __cmp_thr_idx
  fre_chk_magic_size
  fre_db_appcb_is_used
  fre_db_exit
  fre_db_gcb_init
  fre_db_gcb_is_used
  fre_db_get_appcb
  fre_db_get_appcb_status
  fre_db_get_appcb_struct
  fre_db_get_db_cmd
  fre_db_get_db_status
  fre_db_get_frame_heavy_thread
  fre_db_get_gcb
  fre_db_get_gcb_status
  fre_db_get_gcb_struct
```

- kernel API use: irq (4); memory (3)
- vendor/DT strings: `author=Transsion Inc.`; `description=Transsion FRE`
- log strings: `3FRE:fre_db_update_frame_all: update pattern failed! app_id=%d ret=%d`; `3FRE:fre_db_appcb_init: fre_db_mlearn_kthread_create failed!!!`; `3FRE:fre_db_unregister_pattern_idx: failed! idr_id=0x%x app_idx=%d`; `app_cb:error idx`; `3FRE:fre_thm_register_app_idx:tgid=%d, init thm_node failed, as status err=%x`; `3FRE:fre_db_register_stat_idx: failed! idr_id=0x%x app_idx=%d, size=%lu`

## tran_otg.ko

- partition: `vendor_boot` | size: 54504 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `charger_class, adapter_class`
- aliases: `of:N*T*Ctran,otg_fun, of:N*T*Ctran,otg_funC*`
- named functions: **26** (showing 18)

```text
  cleanup_module
  _copy_from_user
  emark_line_check
  get_psy_dwork
  init_module
  otg_ftm_init
  otg_ftm_ioctl
  otg_ftm_open
  otg_ftm_release
  otg_timer_callback
  otg_work_func
  pd_dfp_oc_recovery_func
  show_OTG_CTL
  show_otg_debug
  store_OTG_CTL
  store_otg_debug
  tran_get_otg_enable
  tran_get_otg_hight_temp_flag
```

- kernel API use: of/dt (6); sysfs (1); power_supply (8); work/timer (2); misc (1)
- proc/sys nodes: `device_create_file`
- vendor/DT strings: `tran,chg_fun`; `tran otg create OTG file failed`; `%s: tran pd hardrset ret=%d`; `tran otg get tan chg failed`; `tran,otg_fun`; `description=tran otg driver`
- log strings: `get vbus error`; `get primary_chg dev failed`; `ERROR:otg mode vbus short = %d`; `get charger type psy failed`; `6iio_read failed %d`; `3chg_comn failed to get atag,boot`

## tran_perf_util.ko

- partition: `vendor_boot` | size: 24584 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **5** (showing 5)

```text
  check_top_malloc
  cleanup_module
  get_all_cpustat
  init_module
  tran_perf_monitor_work_func
```

- kernel API use: work/timer (1); memory (1)
- vendor/DT strings: `6[K][Perf] TRAN Perf Statistic start (%02d-%02d %02d:%02d:%02d)`; `6[K][Perf] TRAN Perf Statistic done`

## tran_rhi.ko

- partition: `vendor_boot` | size: 43912 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **11** (showing 11)

```text
  cleanup_module
  _copy_from_user
  get_rom_avg_erase_tlc
  get_rom_life_time
  get_total_gc_count
  healthinfo_show
  healthinfo_show_open
  healthinfo_update_byuserspace_write
  healthinfo_upload
  init_module
  proc_healthinfo_upload_open
```

- kernel API use: proc (3); memory (1)
- proc/sys nodes: `3[tran_rhi]Error: Could not initialize /proc/%s`; `proc_create`
- log strings: `3[tran_rhi]:userspace write:%s`; `ecc_error=%d`; `uecc_error=`; `ecc_error=`; `3[tran_rhi]:delete`; `3[tran_rhi]:create`

## tran_water_detect.ko

- partition: `vendor_boot` | size: 41296 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `charger_class, tran_common_class, transsion_tranlog, bootprof, mtk_chg_type_det`
- aliases: `of:N*T*Ctranssion,_water_detect, of:N*T*Ctranssion,_water_detectC*`
- named functions: **17** (showing 17)

```text
  cleanup_module
  init_module
  tran_water_plug_out_reset
  tran_water_send_uevent_env
  water_detect_get_property
  water_detect_monitor
  water_detect_probe
  water_detect_remove
  water_detect_set_property
  water_detect_shutdown
  wd_hrtimer_func
  wd_notifier_call
  wd_resume
  wd_send_data
  wd_suspend
  wd_tid_state_change
  wd_update_status
```

- kernel API use: gpio (3); of/dt (4); power_supply (1)
- vendor/DT strings: `transsion, water_detect`; `description=Transsion WATER DETECTION FUNCTION`
- log strings: `3[WATER_DETECT] %s: failed to get atag,boot`; `3[WATER_DETECT] %s: parse gpio_y failed, gpio_y:%d`; `6[WATER_DETECT] %s: register water detect device failed`; `3[WATER_DETECT] %s: water detect parse dts failed, ret = %d`; `3[WATER_DETECT] %s: failed to get boot mode phandle`; `3[WATER_DETECT] %s: parse scheme failed,use default 0, ret:%d`

## trancam_driver_elapsedtime.ko

- partition: `vendor` | size: 13616 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **4** (showing 4)

```text
  cleanup_module
  init_module
  trancam_drv_elapsedtime
  trancam_drv_elapsedtime_init
```

- vendor/DT strings: `author=TRANSSION Inc.`; `description=TRANSSION CAM_DRV ELAPSEDTIME_UTILS`

## trans_sched.ko

- partition: `vendor` | size: 77824 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `scheduler`
- aliases: `-`
- named functions: **40** (showing 18)

```text
  android_rvh_check_preempt_wakeup_hook
  android_rvh_dequeue_task_hook
  android_rvh_enqueue_task_hook
  android_rvh_replace_next_task_fair_hook
  android_rvh_sched_fork_hook
  android_vh_build_sched_domains_hook
  android_vh_scheduler_tick_hook
  build_ux_sched_domains
  cleanup_module
  _copy_from_user
  _copy_from_user.70
  _copy_to_user
  delete_ux_record
  dequeue_ux_task
  dump_trans_rqs
  dump_ux_record
  enqueue_ux_task
  init_module
```

- kernel API use: proc (3); memory (2); misc (1)
- proc/sys nodes: `proc_create`
- vendor/DT strings: `../vendor/transsion/spd/uas/performance/kernel_module/build/kernel-5.x/../../src/sched_common.h`; `../vendor/transsion/spd/uas/performance/kernel_module/build/kernel-5.x/../../src/sched_common.c`; `description=Transsion Scheduler Driver.`
- log strings: `3[trans_sched][%s:%d]receive sched_scnce failed!`; `3[trans_sched][%s:%d]sched_state not available!`; `3[trans_sched][%s:%d]receive ux_data.thread_name failed!`; `[trans_sched][%s:%d]dequeue ux: cpu=%d, comm=%s, pid=%d, tgid=%d, total_run=%lu, sum_exec_runtime=%lu, ux_tags=%#x, magic=%#x,%#x`; `[trans_sched][%s:%d]skip pick ux: rqcpu=%d tskcpu=%d comm=%s, pid=%d, tgid=%d, ux_tags=%#x, total_run=%lu, magic=%#x,%#x`; `3[trans_sched][%s:%d]Invalid argument - %p`

## transsion_resmonitor.ko

- partition: `vendor` | size: 53296 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **34** (showing 18)

```text
  calc_cpu_status
  calculate_cpustat_time
  cleanup_module
  get_all_cpustat
  get_calc_cpustat
  get_cpu_info
  get_pid_meminfo
  get_proc_cpu
  init_module
  monitor_cpu
  monitor_cpu_info
  monitor_cpu_info_lite
  monitor_cpu_lite
  monitor_mem
  monitor_mem_info
  rlk_rs_monitor_work_func
  rlk_save_cpu_status
  rlk_save_kernel_status
```

- kernel API use: irq (2); proc (2); memory (1)
- proc/sys nodes: `proc_create`
- log strings: `3[k][Resource Monitor] Failed to start resource monitor thread.`

## transsion_tranlog.ko

- partition: `vendor_boot` | size: 108952 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `-`
- aliases: `-`
- named functions: **87** (showing 18)

```text
  alloc_msg
  arraylist_add
  arraylist_allocate
  arraylist_clear
  arraylist_copy
  arraylist_create
  arraylist_destroy
  arraylist_get
  arraylist_insert
  arraylist_join
  arraylist_pop
  arraylist_remove
  arraylist_set
  arraylist_size
  arraylist_slice
  arraylist_slice_end
  arraylist_splice
  athena_ctl_exit
```

- kernel API use: sysfs (1); memory (2); misc (1)
- proc/sys nodes: `sysfs_create_group`
- log strings: `3[athena]%s:copy to user failed`; `3[tranlog]create nv sysfs group failed`; `3[tranlog]index=%d`; `3[athena]%s:copy from user failed`; `3[athena]get the user exp error`; `3[tranlog][tranlog_dump] tag must not set all !!!!!`

## usb_switch.ko

- partition: `vendor_boot` | size: 44360 | vermagic: `5.10.198-android12-9+ SMP preempt mod_unload modversions aarch64`
- depends: `tran_common_class, mtk_charger_algorithm_class, tran_auto_test, prop_ta_class, charger_class, mtk_charger_framework, adapter_class`
- aliases: `-`
- named functions: **17** (showing 17)

```text
  cleanup_module
  dcp_get_ta_status
  dcp_reset_rfc
  dv2_is_rfc_adapter
  get_switch_device
  init_module
  rfc_detected_work
  switch_get_bootmode
  switch_get_charger_type
  switch_get_usb_type
  tran_usb_switch_ctl
  tran_usb_switch_ctl_check
  tran_usb_switch_parse_dt
  tran_usb_switch_probe
  usb_switch_get_property
  usb_switch_psy_notifier_cb
  usb_switch_set_property
```

- kernel API use: gpio (4); of/dt (4); power_supply (7); work/timer (1)
- vendor/DT strings: `tran,usb_switch`
- log strings: `5DV2_SWITCH:%s: failed to get atag,boot`; `5DV2_SWITCH:%s: failed to get bootmode phandle`; `5DV2_SWITCH:%s failed to driver register`; `5DV2_SWITCH:[tran_usb_switch_driver_init] done`; `5DV2_SWITCH:failed to register usb_switch`
