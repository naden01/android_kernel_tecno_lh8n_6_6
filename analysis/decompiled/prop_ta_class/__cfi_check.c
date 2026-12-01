// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < -0x20ac7946e8a1ed3c) {
    if (param_1 < -0x456f1acda78e3a69) {
      if (param_1 < -0x57be845bca9148ef) {
        if (param_1 == -0x7b5fe632b6bd9d28) {
          pcVar1 = __typeid__ZTSFiP16prop_ta_classdevPbE_global_addr;
        }
        else {
          if (param_1 != -0x690c1470ba56f82b) goto code_r0x00100320;
          pcVar1 = prop_ta_device_get_by_name_cfi_jt;
        }
      }
      else {
        if (param_1 == -0x57be845bca9148ef) {
          pcVar1 = prop_ta_classdev_suspend_cfi_jt;
          goto LAB_0010030c;
        }
        if (param_1 != -0x48ef54602b463a27) goto code_r0x00100320;
        pcVar1 = devm_prop_ta_classdev_release_cfi_jt;
      }
    }
    else {
      if (-0x321550839cdcca6d < param_1) {
        if (param_1 != -0x321550839cdcca6c) {
          if ((param_1 == -0x2cbe4eb114d4c9de) &&
             (((ulong)(param_2 + -0x101410) >> 3 | (long)param_2 << 0x3d) < 5)) {
            return;
          }
          goto code_r0x00100320;
        }
        pcVar1 = prop_ta_classdev_register_cfi_jt;
LAB_0010030c:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x00100320;
      }
      if (param_1 != -0x456f1acda78e3a69) {
        if ((param_1 == -0x3b874f8cf4f35500) &&
           (((ulong)(param_2 + -0x101448) >> 3 | (long)param_2 << 0x3d) < 0xb)) {
          return;
        }
        goto code_r0x00100320;
      }
      pcVar1 = prop_ta_match_device_by_name_cfi_jt;
    }
  }
  else if (param_1 < 0x222ddd84b4fe2996) {
    if (param_1 < 0x96d367956ce9c79) {
      if (param_1 == -0x20ac7946e8a1ed3c) {
        pcVar1 = __typeid__ZTSFiP16prop_ta_classdevPjS1_E_global_addr;
      }
      else {
        if (param_1 != 0x2b3a43e29242445) goto code_r0x00100320;
        pcVar1 = init_module_cfi_jt;
      }
    }
    else {
      if (param_1 != 0x96d367956ce9c79) {
        if ((param_1 == 0x1ccdb45fe5a334b9) &&
           (((ulong)(param_2 + -0x1014a0) >> 3 | (long)param_2 << 0x3d) < 4)) {
          return;
        }
        goto code_r0x00100320;
      }
      pcVar1 = prop_ta_classdev_unregister_cfi_jt;
    }
  }
  else if (param_1 < 0x526049136dd4bcc1) {
    if (param_1 == 0x222ddd84b4fe2996) {
      pcVar1 = __typeid__ZTSFiP16prop_ta_classdevE_global_addr;
    }
    else {
      if (param_1 != 0x3ec38f5d83898f51) goto code_r0x00100320;
      pcVar1 = __typeid__ZTSFiP16prop_ta_classdevbE_global_addr;
    }
  }
  else if (param_1 == 0x526049136dd4bcc1) {
    pcVar1 = __typeid__ZTSFiP16prop_ta_classdevjjE_global_addr;
  }
  else {
    if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x00100320;
    pcVar1 = cleanup_module_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x00100320:
  __cfi_check_fail(param_3);
  return;
}

