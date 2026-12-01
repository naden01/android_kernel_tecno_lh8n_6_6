// __cfi_check  entry=00100000

void __cfi_check(long param_1,code *param_2,undefined8 param_3)

{
  code *pcVar1;
  
  if (param_1 < 0x953fbb950393253) {
    if (param_1 < -0x2ee0710dce68437c) {
      if (param_1 < -0x550b9e52359ac614) {
        if (param_1 == -0x77338b146cdc8ca2) {
          pcVar1 = fsm_firmware_inited_cfi_jt;
        }
        else {
          if (param_1 != -0x749213c658cf941a) goto code_r0x0010039c;
          pcVar1 = snd_soc_info_volsw_cfi_jt;
        }
      }
      else {
        if (param_1 == -0x550b9e52359ac614) {
          pcVar1 = fsm_work_monitor_cfi_jt;
          goto LAB_00100354;
        }
        if (param_1 == -0x3987c0e26ee29729) {
          pcVar1 = fsm_irq_hander_cfi_jt;
        }
        else {
          if (param_1 != -0x3836f674db632490) goto code_r0x0010039c;
          pcVar1 = __typeid__ZTSFiP7fsm_deviE_global_addr;
        }
      }
    }
    else if (param_1 < 0x18f5bb1f4c60bc2) {
      if (param_1 != -0x2ee0710dce68437c) {
        if (param_1 == -0x8dc801903aca538) {
          pcVar1 = fsm_misc_open_cfi_jt;
        }
        else {
          if (param_1 != -0x890743871a4a53) goto code_r0x0010039c;
          pcVar1 = fsm_misc_ioctl_cfi_jt;
        }
LAB_00100354:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 2) {
          return;
        }
        goto code_r0x0010039c;
      }
      pcVar1 = delayed_work_timer_fn_cfi_jt;
    }
    else {
      if (param_1 == 0x18f5bb1f4c60bc2) {
        pcVar1 = __typeid__ZTSFiP7fsm_devE_global_addr;
LAB_001003d4:
        if (((ulong)((long)param_2 - (long)pcVar1) >> 3 | (long)param_2 << 0x3d) < 3) {
          return;
        }
        goto code_r0x0010039c;
      }
      if (param_1 == 0x2b3a43e29242445) {
        pcVar1 = init_module_cfi_jt;
      }
      else {
        if (param_1 != 0x7ff5a213d37b1a6) goto code_r0x0010039c;
        pcVar1 = fsm_misc_read_cfi_jt;
      }
    }
  }
  else if (param_1 < 0x369ba1b7d1376e4f) {
    if (param_1 < 0x1d7ed092cb04d3f1) {
      if (param_1 != 0x953fbb950393253) {
        if (param_1 != 0x18aafba39062885f) goto code_r0x0010039c;
        pcVar1 = exfsm_i2c_probe_cfi_jt;
        goto LAB_00100354;
      }
      pcVar1 = __cfi_jt_start;
    }
    else if (param_1 == 0x1d7ed092cb04d3f1) {
      pcVar1 = fsm_misc_write_cfi_jt;
    }
    else {
      if (param_1 == 0x2882621ee1337d31) {
        if (((ulong)(param_2 + -0x108830) >> 3 | (long)param_2 << 0x3d) < 10) {
          return;
        }
        goto code_r0x0010039c;
      }
      if (param_1 != 0x321969b888d4949e) goto code_r0x0010039c;
      pcVar1 = no_llseek_cfi_jt;
    }
  }
  else if (param_1 < 0x7e04a0fb7ad8bcd5) {
    if (param_1 == 0x369ba1b7d1376e4f) {
      pcVar1 = fsm_i2c_shutdown_cfi_jt;
    }
    else if (param_1 == 0x3f37d41cb2ab5cb3) {
      pcVar1 = fsm_add_card_controls_cfi_jt;
    }
    else {
      if (param_1 != 0x6cf58e448911dfd5) goto code_r0x0010039c;
      pcVar1 = fsm_speaker_controls_cfi_jt;
    }
  }
  else {
    if (param_1 == 0x7e04a0fb7ad8bcd5) {
      pcVar1 = fsm_speaker_onn_cfi_jt;
      goto LAB_001003d4;
    }
    if (param_1 != 0x7e6c99e1529760f9) {
      if (param_1 != 0x7ea68a074636b5b8) goto code_r0x0010039c;
      pcVar1 = exfsm_i2c_remove_cfi_jt;
      goto LAB_00100354;
    }
    pcVar1 = fsm_add_codec_controls_cfi_jt;
  }
  if (param_2 == pcVar1) {
    return;
  }
code_r0x0010039c:
  __cfi_check_fail(param_3);
  return;
}

