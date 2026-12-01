// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x2b3a43e29242445) {
    if (param_1 < -0x4260ebb633ab377a) {
      if (param_1 != -0x7bac8aab7e3ebcda) {
        if (param_1 != -0x57be845bca9148ef) goto code_r0x001001ac;
        pcVar1 = wd_suspend_cfi_jt;
LAB_00100198:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x001001ac;
      }
      pcVar1 = water_detect_set_property_cfi_jt;
    }
    else if (param_1 == -0x4260ebb633ab377a) {
      pcVar1 = water_detect_shutdown_cfi_jt;
    }
    else {
      if (param_1 == -0x3557318fb8d07b71) {
        pcVar1 = water_detect_probe_cfi_jt;
        goto LAB_00100198;
      }
      if (param_1 != -0x2d599a56a718702c) goto code_r0x001001ac;
      pcVar1 = water_detect_get_property_cfi_jt;
    }
  }
  else if (param_1 < 0x641d19c7be126e92) {
    if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = init_module_cfi_jt;
    }
    else {
      if (param_1 != 0x39e63916c3db07da) goto code_r0x001001ac;
      pcVar1 = wd_hrtimer_func_cfi_jt;
    }
  }
  else if (param_1 == 0x641d19c7be126e92) {
    pcVar1 = water_detect_monitor_cfi_jt;
  }
  else {
    if (param_1 == 0x7d57972cd3914fb1) {
      pcVar1 = wd_tid_state_change_cfi_jt;
      goto LAB_00100198;
    }
    if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x001001ac;
    pcVar1 = cleanup_module_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001001ac:
  __cfi_check_fail(param_3);
  return;
}

