// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x1ccdb45fe5a334b9) {
    if (param_1 < -0x2cbe4eb114d4c9de) {
      if (param_1 != -0x7b5fe632b6bd9d28) {
        if (param_1 != -0x57be845bca9148ef) {
          if ((param_1 == -0x3b874f8cf4f35500) &&
             (((ulong)(param_2 + -0x102988) >> 3 | (long)param_2 << 0x3d) < 0xb)) {
            return;
          }
          goto code_r0x0010028c;
        }
        pcVar1 = rfc_ta_i2c_suspend_cfi_jt;
LAB_001002e0:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x0010028c;
      }
      pcVar1 = rfc_prop_ta_get_output_control_support_cfi_jt;
    }
    else if (param_1 < 0x2b3a43e29242445) {
      if (param_1 == -0x2cbe4eb114d4c9de) {
        if (((ulong)(param_2 + -0x102960) >> 3 | (long)param_2 << 0x3d) < 5) {
          return;
        }
        goto code_r0x0010028c;
      }
      if (param_1 != -0x20ac7946e8a1ed3c) goto code_r0x0010028c;
      pcVar1 = rfc_prop_ta_get_output_voltage_current_cfi_jt;
    }
    else if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = __cfi_jt_start;
    }
    else {
      if (param_1 != 0x18aafba39062885f) goto code_r0x0010028c;
      pcVar1 = rfc_ta_i2c_probe_cfi_jt;
    }
  }
  else if (param_1 < 0x526049136dd4bcc1) {
    if (param_1 < 0x369ba1b7d1376e4f) {
      if (param_1 == 0x1ccdb45fe5a334b9) {
        if (((ulong)(param_2 + -0x102908) >> 3 | (long)param_2 << 0x3d) < 4) {
          return;
        }
      }
      else if ((param_1 == 0x222ddd84b4fe2996) &&
              (((ulong)(param_2 + -0x102940) >> 3 | (long)param_2 << 0x3d) < 3)) {
        return;
      }
      goto code_r0x0010028c;
    }
    if (param_1 == 0x369ba1b7d1376e4f) {
      pcVar1 = rfc_ta_i2c_shutdown_cfi_jt;
    }
    else {
      if (param_1 != 0x3ec38f5d83898f51) goto code_r0x0010028c;
      pcVar1 = rfc_prop_ta_enable_wdt_cfi_jt;
    }
  }
  else if (param_1 < 0x7e04a0fb7ad8bcd5) {
    if (param_1 != 0x526049136dd4bcc1) {
      if (param_1 != 0x5467804439f863d7) goto code_r0x0010028c;
      pcVar1 = __typeid__ZTSFiP8rfc_infohhE_global_addr;
      goto LAB_001002e0;
    }
    pcVar1 = rfc_prop_ta_set_voltage_current_cfi_jt;
  }
  else if (param_1 == 0x7e04a0fb7ad8bcd5) {
    pcVar1 = cleanup_module_cfi_jt;
  }
  else {
    if (param_1 != 0x7ea68a074636b5b8) goto code_r0x0010028c;
    pcVar1 = rfc_ta_i2c_remove_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x0010028c:
  __cfi_check_fail(param_3);
  return;
}

