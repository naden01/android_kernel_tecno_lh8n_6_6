// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x2b3a43e29242445) {
    if (param_1 < -0x3557318fb8d07b71) {
      if (param_1 < -0x57be845bca9148ef) {
        if (param_1 != -0x7bcbda558eb245e5) {
          if (param_1 == -0x66d421a09845f9f8) {
            pcVar1 = gf_debug_show_cfi_jt;
LAB_00100500:
            if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 6) {
              return;
            }
            goto code_r0x00100444;
          }
          if (param_1 != -0x5aa91963c08ccbd5) goto code_r0x00100444;
          pcVar1 = __typeid__ZTSFvP12tran_fp_dataE_global_addr;
LAB_001004e4:
          if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 5) {
            return;
          }
          goto code_r0x00100444;
        }
        pcVar1 = tran_fp_poll_cfi_jt;
        goto LAB_00100464;
      }
      if (param_1 != -0x57be845bca9148ef) {
        if (param_1 != -0x550b9e52359ac614) {
          if (param_1 != -0x3987c0e26ee29729) goto code_r0x00100444;
          pcVar1 = gf_irq_cfi_jt;
LAB_001002f4:
          if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 9) {
            return;
          }
          goto code_r0x00100444;
        }
        pcVar1 = sf_ctl_device_event_cfi_jt;
LAB_001004a0:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 3) {
          return;
        }
        goto code_r0x00100444;
      }
      pcVar1 = tran_fp_suspend_cfi_jt;
    }
    else if (param_1 < -0x1b5b53449908aa65) {
      if (param_1 != -0x3557318fb8d07b71) {
        if (param_1 == -0x30335305f2d90c1c) {
          if (((ulong)(param_2 + -0x10ff00) >> 3 | (long)param_2 << 0x3d) < 0xe) {
            return;
          }
          goto code_r0x00100444;
        }
        if (param_1 != -0x2ee0710dce68437c) goto code_r0x00100444;
        pcVar1 = int_timer_handle_cfi_jt;
        goto LAB_00100464;
      }
      pcVar1 = tran_fp_platform_probe_cfi_jt;
    }
    else if (param_1 < -0x8dc801903aca538) {
      if (param_1 == -0x1b5b53449908aa65) {
        pcVar1 = __typeid__ZTSFiP12tran_fp_datajjE_global_addr;
        goto LAB_00100464;
      }
      if (param_1 != -0xec78b8726b9c1e8) goto code_r0x00100444;
      pcVar1 = ic_name_show_cfi_jt;
    }
    else {
      if (param_1 == -0x8dc801903aca538) {
        pcVar1 = tran_fp_open_cfi_jt;
        goto LAB_001004e4;
      }
      if (param_1 != -0x890743871a4a53) goto code_r0x00100444;
      pcVar1 = tran_fp_ioctl_cfi_jt;
    }
LAB_001004c8:
    if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
      return;
    }
  }
  else {
    if (param_1 < 0x1d4d08bec0d758d0) {
      if (0x1988e11120acdc5b < param_1) {
        if (param_1 == 0x1988e11120acdc5c) {
          pcVar1 = tran_fp_probe_cfi_jt;
        }
        else if (param_1 == 0x1b6c344e75cfc4ea) {
          pcVar1 = ic_name_store_cfi_jt;
        }
        else {
          if (param_1 != 0x1b8c2353e0d59f4a) goto code_r0x00100444;
          pcVar1 = __typeid__ZTSFiP12tran_fp_databE_global_addr;
        }
        goto LAB_001004c8;
      }
      if (param_1 == 0x2b3a43e29242445) {
        pcVar1 = __typeid__ZTSFivE_global_addr;
LAB_00100478:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 7) {
          return;
        }
        goto code_r0x00100444;
      }
      if (param_1 != 0x7ff5a213d37b1a6) {
        if (param_1 != 0x913123bfd37872b) goto code_r0x00100444;
        pcVar1 = __typeid__ZTSFiPhE_global_addr;
        goto LAB_001002f4;
      }
      pcVar1 = seq_read_cfi_jt;
    }
    else if (param_1 < 0x641d19c7be126e92) {
      if (param_1 == 0x1d4d08bec0d758d0) {
        pcVar1 = tran_fp_fasync_cfi_jt;
      }
      else {
        if (param_1 == 0x1e3d0ffe3d0499e9) {
          pcVar1 = gf_debug_store_cfi_jt;
          goto LAB_00100478;
        }
        if (param_1 != 0x5233d5bc7887ae44) goto code_r0x00100444;
        pcVar1 = silfp_proc_show_cfi_jt;
      }
    }
    else {
      if (0x7d57972cd3914fb0 < param_1) {
        if (param_1 == 0x7d57972cd3914fb1) {
          pcVar1 = gf_fb_notifier_callback_cfi_jt;
          goto LAB_00100500;
        }
        if (param_1 != 0x7e04a0fb7ad8bcd5) goto code_r0x00100444;
        pcVar1 = tran_fasync_for_lcm_full_HBM_cfi_jt;
        goto LAB_001004a0;
      }
      if (param_1 == 0x641d19c7be126e92) {
        pcVar1 = cdfinger_thread_func_cfi_jt;
      }
      else {
        if (param_1 != 0x68131453fce1715e) goto code_r0x00100444;
        pcVar1 = tran_netlink_recv_cfi_jt;
      }
    }
LAB_00100464:
    if (param_2 == pcVar1) {
      return;
    }
  }
code_r0x00100444:
  __cfi_check_fail(param_3);
  return;
}

