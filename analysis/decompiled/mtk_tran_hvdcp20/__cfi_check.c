// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x2b3a43e29242445) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 == -0x4260ebb633ab377a) {
        pcVar1 = mtk_hvdcp20_shutdown_cfi_jt;
      }
      else if (param_1 == -0x3fec9e6f3bc2fa79) {
        pcVar1 = hvdcp20_set_dcs_pcb_current_cfi_jt;
      }
      else {
        if (param_1 != -0x3b030bacf3fdbe52) goto code_r0x00100240;
        pcVar1 = _hvdcp20_is_algo_running_cfi_jt;
      }
    }
    else {
      if (param_1 == -0x3557318fb8d07b71) {
        if (((ulong)(param_2 + -0x104be8) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x00100240;
      }
      if (param_1 == -0x2f4d1f62071c2393) {
        pcVar1 = _hvdcp20_get_prop_cfi_jt;
      }
      else {
        if (param_1 != -0x1f16b85598305e81) goto code_r0x00100240;
        pcVar1 = _hvdcp20_notifier_call_cfi_jt;
      }
    }
  }
  else if (param_1 < 0x49b250892d3af8d1) {
    if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = init_module_cfi_jt;
    }
    else if (param_1 == 0x2b499f973444673f) {
      pcVar1 = _hvdcp20_set_prop_cfi_jt;
    }
    else {
      if (param_1 != 0x39e63916c3db07da) goto code_r0x00100240;
      pcVar1 = hvdcp20_huawei_hrtimer_func_cfi_jt;
    }
  }
  else if (param_1 < 0x73c083af86995381) {
    if (param_1 != 0x49b250892d3af8d1) {
      if ((param_1 == 0x610739750dd2346e) &&
         (((ulong)(param_2 + -0x104c08) >> 3 | (long)param_2 << 0x3d) < 4)) {
        return;
      }
      goto code_r0x00100240;
    }
    pcVar1 = _hvdcp20_set_setting_cfi_jt;
  }
  else if (param_1 == 0x73c083af86995381) {
    pcVar1 = hvdcp20_set_sc_pcb_current_cfi_jt;
  }
  else {
    if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x00100240;
    pcVar1 = cleanup_module_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x00100240:
  __cfi_check_fail(param_3);
  return;
}

