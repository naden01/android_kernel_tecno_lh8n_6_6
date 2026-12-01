// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x1e3d0ffe3d0499e9) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 != -0x7946ee14de9d94fb) {
        if ((param_1 == -0x66d421a09845f9f8) &&
           (((ulong)(param_2 + -0x103438) >> 3 | (long)param_2 << 0x3d) < 8)) {
          return;
        }
        goto code_r0x001001ec;
      }
      pcVar1 = saletool_fg_accumulative_cfi_jt;
    }
    else if (param_1 == -0x3557318fb8d07b71) {
      pcVar1 = tran_battery_probe_cfi_jt;
    }
    else {
      if (param_1 == 0x2b3a43e29242445) {
        pcVar1 = init_module_cfi_jt;
LAB_00100190:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x001001ec;
      }
      if (param_1 != 0x1d7ed092cb04d3f1) goto code_r0x001001ec;
      pcVar1 = limit_current_write_cfi_jt;
    }
  }
  else if (param_1 < 0x3fa0413ad9fdec28) {
    if (param_1 == 0x1e3d0ffe3d0499e9) {
      if (((ulong)(param_2 + -0x103478) >> 3 | (long)param_2 << 0x3d) < 7) {
        return;
      }
      goto code_r0x001001ec;
    }
    if (param_1 != 0x35ef755b77db3187) goto code_r0x001001ec;
    pcVar1 = tran_ctl_aging_capacity_cfi_jt;
  }
  else if (param_1 == 0x3fa0413ad9fdec28) {
    pcVar1 = set_jeita_charging_current_cfi_jt;
  }
  else {
    if (param_1 != 0x505249ea2f21866c) {
      if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x001001ec;
      pcVar1 = aging_mode_setup_cfi_jt;
      goto LAB_00100190;
    }
    pcVar1 = tran_chg_get_bootmode_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001001ec:
  __cfi_check_fail(param_3);
  return;
}

