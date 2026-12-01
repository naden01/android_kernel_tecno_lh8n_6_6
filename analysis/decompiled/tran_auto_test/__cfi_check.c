// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < -0x28d626f3dd7602c3) {
    if (param_1 < -0x63273ef546479399) {
      if (param_1 == -0x6e86697d59f67dfc) {
        pcVar1 = tran_psy_get_property_cfi_jt;
      }
      else if (param_1 == -0x69b0548934bf7054) {
        pcVar1 = tran_auto_test_set_property_cfi_jt;
      }
      else {
        if (param_1 != -0x66d421a09845f9f8) goto code_r0x0010023c;
        pcVar1 = tran_sysfs_show_cfi_jt;
      }
    }
    else {
      if (param_1 != -0x63273ef546479399) {
        if (param_1 == -0x57be845bca9148ef) {
          pcVar1 = tran_test_suspend_cfi_jt;
        }
        else {
          if (param_1 != -0x3557318fb8d07b71) goto code_r0x0010023c;
          pcVar1 = tran_test_probe_cfi_jt;
        }
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x0010023c;
      }
      pcVar1 = __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoPiE_global_addr;
    }
  }
  else if (param_1 < 0x1e3d0ffe3d0499e9) {
    if (param_1 == -0x28d626f3dd7602c3) {
      pcVar1 = tran_psy_set_property_cfi_jt;
    }
    else if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = init_module_cfi_jt;
    }
    else {
      if (param_1 != 0x16ed97fe685a4ebe) goto code_r0x0010023c;
      pcVar1 = tran_prop_is_writeable_cfi_jt;
    }
  }
  else if (param_1 < 0x7d57972cd3914fb1) {
    if (param_1 == 0x1e3d0ffe3d0499e9) {
      pcVar1 = tran_sysfs_store_cfi_jt;
    }
    else {
      if (param_1 != 0x2a58dd6084607b6e) goto code_r0x0010023c;
      pcVar1 = __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoiE_global_addr;
    }
  }
  else if (param_1 == 0x7d57972cd3914fb1) {
    pcVar1 = pd_tcp_notifier_call_cfi_jt;
  }
  else {
    if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x0010023c;
    pcVar1 = cleanup_module_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x0010023c:
  __cfi_check_fail(param_3);
  return;
}

