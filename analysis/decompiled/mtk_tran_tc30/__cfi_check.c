// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x2b3a43e29242445) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 == -0x4260ebb633ab377a) {
        pcVar1 = mtk_tc30_shutdown_cfi_jt;
      }
      else if (param_1 == -0x3fec9e6f3bc2fa79) {
        pcVar1 = tc30_set_dcs_pcb_current_cfi_jt;
      }
      else {
        if (param_1 != -0x3b030bacf3fdbe52) goto code_r0x001001e8;
        pcVar1 = _tc30_is_algo_running_cfi_jt;
      }
    }
    else {
      if (param_1 == -0x3557318fb8d07b71) {
        if (((ulong)(param_2 + -0x1049a8) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x001001e8;
      }
      if (param_1 == -0x2f4d1f62071c2393) {
        pcVar1 = __cfi_jt_start;
      }
      else {
        if (param_1 != -0x1f16b85598305e81) goto code_r0x001001e8;
        pcVar1 = _tc30_notifier_call_cfi_jt;
      }
    }
  }
  else if (param_1 < 0x610739750dd2346e) {
    if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = init_module_cfi_jt;
    }
    else if (param_1 == 0x2b499f973444673f) {
      pcVar1 = _tc30_set_prop_cfi_jt;
    }
    else {
      if (param_1 != 0x49b250892d3af8d1) goto code_r0x001001e8;
      pcVar1 = _tc30_set_setting_cfi_jt;
    }
  }
  else {
    if (param_1 == 0x610739750dd2346e) {
      if (((ulong)(param_2 + -0x1049c8) >> 3 | (long)param_2 << 0x3d) < 4) {
        return;
      }
      goto code_r0x001001e8;
    }
    if (param_1 == 0x73c083af86995381) {
      pcVar1 = tc30_set_sc_pcb_current_cfi_jt;
    }
    else {
      if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x001001e8;
      pcVar1 = cleanup_module_cfi_jt;
    }
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001001e8:
  __cfi_check_fail(param_3);
  return;
}

