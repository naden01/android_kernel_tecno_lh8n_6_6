// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x18aafba39062885f) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 == -0x550b9e52359ac614) {
        pcVar1 = aw36515_work_disable_ch1_cfi_jt;
        goto LAB_001001b4;
      }
      if (param_1 != -0x368d240354e417e8) goto code_r0x001001dc;
      pcVar1 = aw36515_strobe_store_cfi_jt;
    }
    else {
      if (param_1 == -0x3557318fb8d07b71) {
        pcVar1 = __cfi_jt_start;
LAB_001001b4:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x001001dc;
      }
      if (param_1 != 0x12bb694ef6a16aa) {
        if ((param_1 == 0x2b3a43e29242445) &&
           (((ulong)(param_2 + -0x101f60) >> 3 | (long)param_2 << 0x3d) < 3)) {
          return;
        }
        goto code_r0x001001dc;
      }
      pcVar1 = aw36515_ioctl_cfi_jt;
    }
  }
  else if (param_1 < 0x47ce015a85343a42) {
    if (param_1 != 0x18aafba39062885f) {
      if (param_1 != 0x39e63916c3db07da) goto code_r0x001001dc;
      pcVar1 = aw36515_timer_func_ch1_cfi_jt;
      goto LAB_001001b4;
    }
    pcVar1 = aw36515_i2c_probe_cfi_jt;
  }
  else if (param_1 == 0x47ce015a85343a42) {
    pcVar1 = aw36515_set_driver_cfi_jt;
  }
  else if (param_1 == 0x7e04a0fb7ad8bcd5) {
    pcVar1 = cleanup_module_cfi_jt;
  }
  else {
    if (param_1 != 0x7ea68a074636b5b8) goto code_r0x001001dc;
    pcVar1 = aw36515_i2c_remove_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001001dc:
  __cfi_check_fail(param_3);
  return;
}

