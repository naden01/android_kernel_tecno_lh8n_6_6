// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x1e3d0ffe3d0499e9) {
    if (param_1 < -0x2ee0710dce68437c) {
      if (param_1 < -0x57be845bca9148ef) {
        if (param_1 < -0x66d421a09845f9f8) {
          if (param_1 != -0x77338b146cdc8ca2) {
            if (param_1 != -0x7349a5b82339787f) goto code_r0x001005e4;
            pcVar1 = __typeid__ZTSFvP9aw_hapticPhE_global_addr;
            goto LAB_00100684;
          }
          pcVar1 = ram_load_cfi_jt;
        }
        else {
          if (param_1 == -0x66d421a09845f9f8) {
            if (((ulong)(param_2 + -0x114c08) >> 3 | (long)param_2 << 0x3d) < 0x25) {
              return;
            }
            goto code_r0x001005e4;
          }
          if (param_1 != -0x6133f297c79a0d86) goto code_r0x001005e4;
          pcVar1 = haptic_set_gain_cfi_jt;
        }
      }
      else {
        if (param_1 < -0x45b5b65755d334a0) {
          if (param_1 != -0x57be845bca9148ef) {
            if ((param_1 == -0x550b9e52359ac614) &&
               (((ulong)(param_2 + -0x114e50) >> 3 | (long)param_2 << 0x3d) < 7)) {
              return;
            }
            goto code_r0x001005e4;
          }
          pcVar1 = aw_i2c_suspend_cfi_jt;
          goto LAB_001006a0;
        }
        if (param_1 == -0x45b5b65755d334a0) {
          if (((ulong)(param_2 + -0x114b20) >> 3 | (long)param_2 << 0x3d) < 0xb) {
            return;
          }
          goto code_r0x001005e4;
        }
        if (param_1 != -0x3987c0e26ee29729) goto code_r0x001005e4;
        pcVar1 = irq_handle_cfi_jt;
      }
    }
    else if (param_1 < -0xf062a2b4af2f2e7) {
      if (param_1 < -0x19e2b3353d7f3625) {
        if (param_1 == -0x2ee0710dce68437c) {
          pcVar1 = delayed_work_timer_fn_cfi_jt;
        }
        else {
          if (param_1 != -0x1d0b89c45569b643) goto code_r0x001005e4;
          pcVar1 = haptic_playback_cfi_jt;
        }
      }
      else {
        if (param_1 == -0x19e2b3353d7f3625) {
          pcVar1 = __typeid__ZTSFvP9aw_hapticPhiE_global_addr;
LAB_00100684:
          if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 4) {
            return;
          }
          goto code_r0x001005e4;
        }
        if (param_1 != -0x1811b1d263100d64) goto code_r0x001005e4;
        pcVar1 = haptic_upload_effect_cfi_jt;
      }
    }
    else {
      if (param_1 < 0x2b3a43e29242445) {
        if (param_1 == -0xf062a2b4af2f2e7) {
          pcVar1 = __typeid__ZTSFlP9aw_hapticlPcE_global_addr;
        }
        else {
          if (param_1 != -0x890743871a4a53) goto code_r0x001005e4;
          pcVar1 = tiktap_unlocked_ioctl_cfi_jt;
        }
        goto LAB_001006a0;
      }
      if (param_1 == 0x2b3a43e29242445) {
        pcVar1 = init_module_cfi_jt;
      }
      else if (param_1 == 0x18aafba39062885f) {
        pcVar1 = aw_i2c_probe_cfi_jt;
      }
      else {
        if (param_1 != 0x1d7ed092cb04d3f1) goto code_r0x001005e4;
        pcVar1 = tiktap_write_proc_cfi_jt;
      }
    }
  }
  else if (param_1 < 0x3fa1e69bf068c404) {
    if (param_1 < 0x2afca5cad8734755) {
      if (param_1 < 0x280e06efeabacbd6) {
        if (param_1 == 0x1e3d0ffe3d0499e9) {
          if (((ulong)(param_2 + -0x114d30) >> 3 | (long)param_2 << 0x3d) < 0x24) {
            return;
          }
        }
        else if ((param_1 == 0x1eb60b6cdedc3d1a) &&
                (((ulong)(param_2 + -0x1149f0) >> 3 | (long)param_2 << 0x3d) < 0x22)) {
          return;
        }
        goto code_r0x001005e4;
      }
      if (param_1 != 0x280e06efeabacbd6) {
        if ((param_1 == 0x288d426c28175a36) &&
           (((ulong)(param_2 + -0x114980) >> 3 | (long)param_2 << 0x3d) < 10)) {
          return;
        }
        goto code_r0x001005e4;
      }
      pcVar1 = __typeid__ZTSFvP9aw_haptichhE_global_addr;
LAB_00100668:
      if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 6) {
        return;
      }
      goto code_r0x001005e4;
    }
    if (param_1 < 0x379d36f049eb9a81) {
      if (param_1 == 0x2afca5cad8734755) {
        pcVar1 = __typeid__ZTSFiP9aw_hapticE_global_addr;
        goto LAB_00100668;
      }
      if (param_1 != 0x2f9400389bfca2f3) goto code_r0x001005e4;
      pcVar1 = haptic_erase_cfi_jt;
    }
    else {
      if (param_1 != 0x379d36f049eb9a81) {
        if (param_1 != 0x39e63916c3db07da) goto code_r0x001005e4;
        pcVar1 = vibrator_timer_func_cfi_jt;
        goto LAB_001006a0;
      }
      pcVar1 = tiktap_file_mmap_cfi_jt;
    }
  }
  else {
    if (param_1 < 0x6e57651cf302bec9) {
      if (param_1 < 0x43d24bb971e2ee3d) {
        if (param_1 == 0x3fa1e69bf068c404) {
          pcVar1 = __typeid__ZTSFmP9aw_hapticE_global_addr;
        }
        else {
          if (param_1 != 0x4247a681b54a0cf7) goto code_r0x001005e4;
          pcVar1 = __typeid__ZTSFvP9aw_hapticPhjE_global_addr;
        }
      }
      else {
        if (param_1 != 0x43d24bb971e2ee3d) {
          if (param_1 != 0x67966ce7b3be8732) goto code_r0x001005e4;
          pcVar1 = brightness_get_cfi_jt;
          goto LAB_001006d8;
        }
        pcVar1 = __typeid__ZTSFvP9aw_hapticjE_global_addr;
      }
LAB_001006a0:
      if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
        return;
      }
      goto code_r0x001005e4;
    }
    if (param_1 < 0x7c2752fa94f10174) {
      if (param_1 != 0x6e57651cf302bec9) {
        if (param_1 != 0x79d8ee8be3446dc5) goto code_r0x001005e4;
        pcVar1 = __typeid__ZTSFvP9aw_hapticbE_global_addr;
        goto LAB_00100684;
      }
      pcVar1 = brightness_set_cfi_jt;
    }
    else {
      if (param_1 == 0x7c2752fa94f10174) {
        pcVar1 = __typeid__ZTSFvP9aw_hapticPjE_global_addr;
        goto LAB_001006a0;
      }
      if (param_1 == 0x7e04a0fb7ad8bcd5) {
        pcVar1 = cleanup_module_cfi_jt;
      }
      else {
        if (param_1 != 0x7ea68a074636b5b8) goto code_r0x001005e4;
        pcVar1 = aw_i2c_remove_cfi_jt;
      }
    }
  }
LAB_001006d8:
  if (param_2 == pcVar1) {
    return;
  }
code_r0x001005e4:
  __cfi_check_fail(param_3);
  return;
}

