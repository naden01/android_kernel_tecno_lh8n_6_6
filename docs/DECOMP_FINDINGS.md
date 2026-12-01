# Ghidra decompilation findings

15 source-less modules decompiled into `work/decompiled/`.
Ghidra pseudocode is analyst inference, not original source; it is used here only to recover
device-tree bindings and the shape of each driver, not to reproduce code verbatim.

## adaptive-ts (74 functions)

- DT properties: `bootargs`, `gesture_function`, `psensor_function`, `supplier-num`, `touch,lcm_name`
- /proc nodes: `border_suppression`, `custom_mistouch`, `game_mode`, `game_state`, `gesture_function`, `gesture_state`, `tp_report_rate_switch`, `tp_selftest`, `tp_transient_report_rate_switch`, `tran_edge_level`, `tran_selftest_data`
- vendor strings: `GestureIdTranslate`, `TRAN_ACTIVE_MODE`, `TRAN_GESTURE_SUSPEND_MODE`, `TRAN_NOT_RUN_MODE`, `TRAN_PS_SUSPEND_MODE`, `TRAN_SUSPEND_MODE`, `goodix`, `mtk_register_dsp_notify`, `mtk_unregister_dsp_notify`, `register_ts_controller`, `tp_transient_report_rate_read`, `tp_transient_report_rate_switch`

## aw862xx_haptic (209 functions)

- DT properties: `aw862xx_i2c_addr`
- /proc nodes: `tiktap_buf`
- vendor strings: `awinic_int`, `awinic_rst`, `tran_lra_get_boot_mode`

## flashlights-aw36515 (21 functions)

- DT properties: `decouple`

## leds-aw22xxx (41 functions)

- DT properties: `aw22xxx,brightness`, `aw22xxx,imax`, `aw22xxx,max_brightness`, `aw22xxx,name`
- sysfs attributes: `tran_led_cmd`
- vendor strings: `store_tran_led_cmd`

## mtk_tran_hvdcp20 (61 functions)

- DT properties: `cable_imp_threshold`, `dcs_chg1_charger_current`, `dcs_chg2_charger_current`, `dcs_input_current`, `dual_polling_ieoc`, `hvdcp20_ichg_level_threshold`, `hvdcp20_switch_5v_current`, `min_charger_voltage`, `sc_charger_current`, `sc_input_current`, `ta_start_battery_soc`, `ta_stop_battery_soc`, `vbat_cable_imp_threshold`, `vbat_threshold`

## mtk_tran_tc30 (55 functions)

- DT properties: `cable_imp_threshold`, `dcs_chg1_charger_current`, `dcs_chg2_charger_current`, `dcs_input_current`, `dual_polling_ieoc`, `min_charger_voltage`, `sc_charger_current`, `sc_input_current`, `ta_start_battery_soc`, `ta_stop_battery_soc`, `tc30_ichg_level_threshold`, `tc30_switch_5v_current`, `vbat_cable_imp_threshold`, `vbat_threshold`

## opsMediator (10 functions)

- vendor strings: `tran_module_exit`, `tran_module_init`, `tran_register_tp_func`

## pca_rfc_ta (18 functions)

- DT properties: `adapter_name`, `i2c_no_support_dma`, `ita_gap_cv_mode`, `ita_gap_per_vstep`, `ita_step`, `pwr_lmt`, `support_cc`, `support_meas_cap`, `support_s65w`, `support_status`, `vta_step`

## prop_ta_class (38 functions)


## rfc_ta (43 functions)


## snd-soc-fs1599 (129 functions)

- DT properties: `fsm,re25-dft`

## tran_auto_test (20 functions)

- DT properties: `battery_drop_cv_en`
- vendor strings: `tran-auto-test`, `tran_auto_test_set_property`, `tran_batt`, `tran_get_alg_running_vol`, `tran_get_chg_type`, `tran_get_mtk_battery`, `tran_irq_test`, `tran_ntc`, `tran_test_check_psy`, `tran_test_probe`, `tran_test_remove`

## tran_chg (39 functions)

- DT properties: `enable_pcb_tml`, `jeita_above_t4_chg_cur`, `jeita_above_t4_input_cur`, `jeita_above_t4_topoff_voltage`, `jeita_below_neg10_chg_cur`, `jeita_below_neg10_input_chg_cur`, `jeita_below_t0_chg_cur`, `jeita_below_t0_input_cur`, `jeita_below_t0_topoff_voltage`, `jeita_t0_to_t1_chg_cur`, `jeita_t0_to_t1_input_cur`, `jeita_t0_to_t1_topoff_voltage`, `jeita_t1_to_t2_topoff_voltage`, `jeita_t2_to_t3_chg_cur`, `jeita_t2_to_t3_input_cur`, `jeita_t2_to_t3_topoff_voltage`, `jeita_t3_to_t4_chg_cur`, `jeita_t3_to_t4_input_cur`, `jeita_t3_to_t4_topoff_voltage`, `kom_pcb_cur_step_one`, `kom_pcb_cur_step_two`, `kom_pcb_min_chg_cur`, `kom_pcb_temp_step_one`, `kom_pcb_temp_step_two`, `pcb_cur_step_one`, `pcb_cur_step_two`, `pcb_min_chg_cur`, `pcb_temp_step_one`, `pcb_temp_step_two`, `wireless_pcb_cur_step_one`, `wireless_pcb_cur_step_two`, `wireless_pcb_min_chg_cur`, `wireless_pcb_temp_step_one`, `wireless_pcb_temp_step_two`
- /proc nodes: `limit_current`, `tran_chg_limit_current`
- sysfs attributes: `BATTERY_QMAX`, `CHG_CAPACITY_TEST`, `fg_coulomb`, `pcb_thermal_debug`, `tran_bat_temp`, `tran_call_state`, `tran_cam`, `tran_set_current`
- vendor strings: `show_tran_bat_temp`, `show_tran_set_current`, `store_tran_call_state`, `tran_battery_driver_init`, `tran_chg_get_bootmode`, `tran_chg_limit_current`, `tran_ctl_aging_capacity`, `tran_get_battery_temperature`, `tran_get_gauge_property`, `tran_get_uisoc`

## tran_fp (153 functions)

- DT properties: `cdfinger`, `chipone`, `debounce`, `focaltech`, `goodix`, `netlink-event`, `regulator-always-on`, `regulator-max-microvolt`, `regulator-min-microvolt`, `silead`, `sunwave`, `tran,gpio_pwr`, `tran,gpio_pwr-std`, `vmch-supply`, `vqmmc-supply`
- /proc nodes: `fp_id`, `fpsensor`
- vendor strings: `CHIPONE_ICNF7316`, `FOCALTECH_FT9362`, `FOCALTECH_FT9371`, `FOCALTECH_FT9391`, `FOCALTECH_FT9396`, `FOCALTECH_FT9399`, `cdf_spi_transfer`, `chipone`, `chipone_read_sensor_id`, `egf_spi_transfer`, `egisfp_interrupt_free`, `egisfp_interrupt_init`

## tran_water_detect (20 functions)

- DT properties: `polling_interval`, `scheme`
- vendor strings: `tran_chg_control`, `tran_water_detect`, `tran_wd_enable`
