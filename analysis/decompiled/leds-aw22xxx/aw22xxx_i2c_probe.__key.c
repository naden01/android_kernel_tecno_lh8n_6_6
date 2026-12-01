// aw22xxx_i2c_probe.__key  entry=00100000

void aw22xxx_i2c_probe___key(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x18aafba39062885f) {
    if (param_1 < -0x550b9e52359ac614) {
      if (param_1 == -0x77338b146cdc8ca2) {
        if (((ulong)(param_2 + -0x103ea8) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x001001c8;
      }
      if (param_1 != -0x66d421a09845f9f8) goto code_r0x001001c8;
      pcVar1 = aw22xxx_gain_show_cfi_jt;
LAB_00100198:
      if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 0xb) {
        return;
      }
      goto code_r0x001001c8;
    }
    if (param_1 == -0x550b9e52359ac614) {
      if (((ulong)(param_2 + -0x103e88) >> 3 | (long)param_2 << 0x3d) < 4) {
        return;
      }
      goto code_r0x001001c8;
    }
    if (param_1 == -0x3987c0e26ee29729) {
      pcVar1 = aw22xxx_irq_cfi_jt;
    }
    else {
      if (param_1 != 0x2b3a43e29242445) goto code_r0x001001c8;
      pcVar1 = __cfi_jt_start;
    }
  }
  else if (param_1 < 0x6e57651cf302bec9) {
    if (param_1 == 0x18aafba39062885f) {
      pcVar1 = aw22xxx_i2c_probe_cfi_jt;
    }
    else {
      if (param_1 == 0x1e3d0ffe3d0499e9) {
        pcVar1 = aw22xxx_gain_store_cfi_jt;
        goto LAB_00100198;
      }
      if (param_1 != 0x39e63916c3db07da) goto code_r0x001001c8;
      pcVar1 = aw22xxx_fw_timer_func_cfi_jt;
    }
  }
  else if (param_1 == 0x6e57651cf302bec9) {
    pcVar1 = aw22xxx_set_brightness_cfi_jt;
  }
  else if (param_1 == 0x7e04a0fb7ad8bcd5) {
    pcVar1 = cleanup_module_cfi_jt;
  }
  else {
    if (param_1 != 0x7ea68a074636b5b8) goto code_r0x001001c8;
    pcVar1 = aw22xxx_i2c_remove_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001001c8:
  __cfi_check_fail(param_3);
  return;
}

