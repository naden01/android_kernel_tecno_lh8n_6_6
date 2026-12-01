// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x4aa3977fc3532e27) {
    if (param_1 == -0x57f74adf5a5cd53c) {
      pcVar1 = __typeid__ZTSFjjPvE_global_addr;
    }
    else if (param_1 == -0x127eafcc83d2f371) {
      pcVar1 = tran_dsp_notifier_call_chain_cfi_jt;
    }
    else {
      if (param_1 != 0x2b3a43e29242445) goto code_r0x001000f8;
      pcVar1 = init_module_cfi_jt;
    }
LAB_00100118:
    if (param_2 == pcVar1) {
      return;
    }
  }
  else {
    if (param_1 == 0x4aa3977fc3532e27) {
      pcVar1 = tran_dsp_unregister_client_cfi_jt;
    }
    else {
      if (param_1 == 0x5b47a89153d9f822) {
        pcVar1 = __cfi_jt_start;
        goto LAB_00100118;
      }
      if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x001000f8;
      pcVar1 = __typeid__ZTSFvvE_global_addr;
    }
    if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
      return;
    }
  }
code_r0x001000f8:
  __cfi_check_fail(param_3);
  return;
}

