// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x2b3a43e29242445) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 == -0x69d27c8aa0683909) {
        pcVar1 = pca_rfc_get_ta_fw_cfi_jt;
      }
      else if (param_1 == -0x3ed41cba1385fe0b) {
        pcVar1 = pca_rfc_get_status_cfi_jt;
      }
      else {
        if (param_1 != -0x3ca904e8bf8b47cd) goto code_r0x00100230;
        pcVar1 = pca_rfc_enable_wdt_cfi_jt;
      }
    }
    else {
      if (param_1 == -0x3557318fb8d07b71) {
        if (((ulong)(param_2 + -0x101070) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x00100230;
      }
      if (param_1 == -0x9b271fb99dac7bd) {
        pcVar1 = pca_rfc_authenticate_ta_cfi_jt;
      }
      else {
        if (param_1 != -0x4dd79cfec3406ea) goto code_r0x00100230;
        pcVar1 = pca_rfc_send_hardreset_cfi_jt;
      }
    }
  }
  else if (param_1 < 0x72f497cd7c37dfb6) {
    if (param_1 == 0x2b3a43e29242445) {
      pcVar1 = init_module_cfi_jt;
    }
    else if (param_1 == 0x357a7f9954b09525) {
      pcVar1 = pca_rfc_get_measure_cap_cfi_jt;
    }
    else {
      if (param_1 != 0x5547e69333c34ee2) goto code_r0x00100230;
      pcVar1 = pca_rfc_set_cap_cfi_jt;
    }
  }
  else if (param_1 < 0x7e04a0fb7ad8bcd5) {
    if (param_1 == 0x72f497cd7c37dfb6) {
      pcVar1 = pca_rfc_is_cc_cfi_jt;
    }
    else {
      if (param_1 != 0x7d57972cd3914fb1) goto code_r0x00100230;
      pcVar1 = pca_rfc_tcp_notifier_call_cfi_jt;
    }
  }
  else if (param_1 == 0x7e04a0fb7ad8bcd5) {
    pcVar1 = cleanup_module_cfi_jt;
  }
  else {
    if (param_1 != 0x7e46647f09379fbc) goto code_r0x00100230;
    pcVar1 = pca_rfc_set_wdt_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x00100230:
  __cfi_check_fail(param_3);
  return;
}

