// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0xf8ea10d0b8f3433) {
    if (param_1 < -0x4260ebb633ab377a) {
      if (param_1 < -0x550b9e52359ac614) {
        if (param_1 == -0x66d421a09845f9f8) {
          pcVar1 = show_gesture_test_cfi_jt;
LAB_00100384:
          if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 4) {
            return;
          }
          goto code_r0x001003d4;
        }
        if (param_1 != -0x57f74adf5a5cd53c) goto code_r0x001003d4;
        pcVar1 = tran_call_tp_cmd_handle_cfi_jt;
      }
      else {
        if (param_1 == -0x550b9e52359ac614) {
          pcVar1 = controller_match_work_cfi_jt;
          goto LAB_00100350;
        }
        if (param_1 == -0x53c887a672ae5243) {
          pcVar1 = mtk_report_proximity_event_cfi_jt;
        }
        else {
          if (param_1 != -0x530e21862dd8f955) goto code_r0x001003d4;
          pcVar1 = __typeid__ZTSFiPjE_global_addr;
        }
      }
    }
    else {
      if (-0x8dc801903aca539 < param_1) {
        if (param_1 == -0x8dc801903aca538) {
          pcVar1 = __typeid__ZTSFiP5inodeP4fileE_global_addr;
          goto LAB_00100384;
        }
        if (param_1 != 0x2b3a43e29242445) {
          if ((param_1 == 0x7ff5a213d37b1a6) &&
             (((ulong)(param_2 + -0x106038) >> 3 | (long)param_2 << 0x3d) < 0xb)) {
            return;
          }
          goto code_r0x001003d4;
        }
        pcVar1 = __typeid__ZTSFivE_global_addr;
LAB_00100350:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 3) {
          return;
        }
        goto code_r0x001003d4;
      }
      if (param_1 != -0x4260ebb633ab377a) {
        if (param_1 != -0x3557318fb8d07b71) goto code_r0x001003d4;
        pcVar1 = tpd_probe_cfi_jt;
        goto LAB_001003c0;
      }
      pcVar1 = tran_shutdown_cfi_jt;
    }
  }
  else {
    if (0x47ce015a85343a41 < param_1) {
      if (param_1 < 0x5233d5bc7887ae44) {
        if (param_1 == 0x47ce015a85343a42) {
          pcVar1 = GestureIdTranslate_cfi_jt;
        }
        else {
          if (param_1 != 0x4fc348806e209b62) goto code_r0x001003d4;
          pcVar1 = __typeid__ZTSFiP12tran_ts_coreE_global_addr;
        }
      }
      else {
        if (param_1 == 0x5233d5bc7887ae44) {
          pcVar1 = seq_file_demo_show_cfi_jt;
          goto LAB_001003ac;
        }
        if (param_1 != 0x7d57972cd3914fb1) {
          if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x001003d4;
          pcVar1 = __typeid__ZTSFvvE_global_addr;
          goto LAB_00100350;
        }
        pcVar1 = mtk_power_misc_psy_event_cfi_jt;
      }
LAB_001003c0:
      if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
        return;
      }
      goto code_r0x001003d4;
    }
    if (param_1 < 0x1e3d0ffe3d0499e9) {
      if (param_1 != 0xf8ea10d0b8f3433) {
        if ((param_1 == 0x1d7ed092cb04d3f1) &&
           (((ulong)(param_2 + -0x105fe0) >> 3 | (long)param_2 << 0x3d) < 9)) {
          return;
        }
        goto code_r0x001003d4;
      }
      pcVar1 = __typeid__ZTSFiPcE_global_addr;
    }
    else {
      if (param_1 == 0x1e3d0ffe3d0499e9) {
        pcVar1 = store_gesture_test_cfi_jt;
        goto LAB_00100384;
      }
      if (param_1 == 0x1fcf5d88a180f740) {
        pcVar1 = __cfi_jt_start;
        goto LAB_001003c0;
      }
      if (param_1 != 0x321969b888d4949e) goto code_r0x001003d4;
      pcVar1 = seq_lseek_cfi_jt;
    }
  }
LAB_001003ac:
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001003d4:
  __cfi_check_fail(param_3);
  return;
}

