// tran_get_fp_sensor_chip_id  entry=00106df0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_get_fp_sensor_chip_id(long param_1)

{
  char *__dest;
  undefined8 uVar1;
  char *__src;
  int iVar2;
  undefined *puVar3;
  char *__src_00;
  ulong uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  code *pcVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char *local_60;
  undefined4 local_58;
  undefined4 uStack_54;
  char local_50;
  undefined2 uStack_4f;
  undefined5 uStack_4d;
  undefined8 local_48;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  __dest = (char *)(param_1 + 0x118);
  local_38 = ___stack_chk_guard;
  local_48 = 0;
  local_40 = 0;
  local_58 = 0;
  uStack_54 = 0;
  local_50 = '\0';
  uStack_4f = 0;
  uStack_4d = 0;
  local_60 = __dest;
  iVar2 = tran_read_fp_chip_id();
  if (iVar2 < 0) {
    puVar3 = &DAT_00112d29;
    uVar5 = 0x30b;
  }
  else {
    printk(&DAT_001130f2,"tran_get_fp_sensor_chip_id",0x310,__dest);
    __src_00 = strsep(&local_60,"_");
    __src = local_60;
    if (local_60 != (char *)0x0) {
      strcpy((char *)&local_48,__src_00);
      strcpy((char *)&local_58,__src);
      *(undefined8 *)(param_1 + 0x128) = 0;
      *(undefined8 *)(param_1 + 0x130) = 0;
      __dest[0] = '\0';
      __dest[1] = '\0';
      __dest[2] = '\0';
      __dest[3] = '\0';
      __dest[4] = '\0';
      __dest[5] = '\0';
      __dest[6] = '\0';
      __dest[7] = '\0';
      *(undefined8 *)(param_1 + 0x120) = 0;
      strcpy(__dest,(char *)&local_58);
      iVar2 = (int)local_48;
      local_60 = (char *)&local_58;
      if (iVar2 == 0x444f4f47 && local_48._3_4_ == 0x584944) {
        if ((local_58 == 0x39334647 && CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x363739)
           || (local_58 == 0x39334647 && CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x363539)
           ) {
          printk(&DAT_001122ed,"tran_get_fp_sensor_chip_id",800);
          printk(&DAT_00116262,"tran_get_fp_sensor_chip_id",0x321);
          g_fp_name_flg = 3;
          *(code **)(param_1 + 0x360) = gf_fp_irq_init_cfi_jt;
          *(code **)(param_1 + 0x370) = gf_proc_deinit_cfi_jt;
          *(code **)(param_1 + 0x368) = gf_proc_init_cfi_jt;
          uVar5 = s_goodix_tee_00114c3b._0_8_;
          *(char **)(param_1 + 0x278) = "goodix_fp";
          *(undefined8 *)(param_1 + 900) = 0x271000002710;
          *(undefined4 *)(param_1 + 0xff) = 0x656574;
          *(undefined8 *)(param_1 + 0xf8) = uVar5;
        }
        else if ((local_58 == 0x35395747 &&
                  CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x383735) ||
                (local_58 == 0x35395747 &&
                 CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x383935)) {
          printk(&DAT_00115a97,"tran_get_fp_sensor_chip_id",0x325);
          printk(&DAT_00116262,"tran_get_fp_sensor_chip_id",0x326);
          g_fp_name_flg = 3;
          *(char **)(param_1 + 0x278) = "goodix_fp";
          *(code **)(param_1 + 0x360) = gf_fp_irq_init_cfi_jt;
          *(code **)(param_1 + 0x368) = gf_proc_init_cfi_jt;
          uVar5 = CONCAT17(s_goodix_opt_tee_001138d8[7],s_goodix_opt_tee_001138d8._0_7_);
          uVar1 = CONCAT71(s_goodix_opt_tee_001138d8._8_7_,s_goodix_opt_tee_001138d8[7]);
          *(code **)(param_1 + 0x370) = gf_proc_deinit_cfi_jt;
          *(undefined8 *)(param_1 + 900) = 0x271000002710;
          *(undefined8 *)(param_1 + 0xff) = uVar1;
          *(undefined8 *)(param_1 + 0xf8) = uVar5;
        }
        uVar5 = 0;
        DAT_00110940 = &gf_sysfs_entries;
        *(code **)(param_1 + 0x1c0) = gf_fb_notifier_callback_cfi_jt;
        goto LAB_00106f8c;
      }
      if (local_48 == 0x454e4f50494843) {
        if ((((CONCAT44(uStack_54,local_58) == 0x32313337464e4349 &&
               CONCAT26(uStack_4f,CONCAT15(local_50,CONCAT41(uStack_54,local_58._3_1_))) ==
               0x4c423231333746) ||
             (CONCAT44(uStack_54,local_58) == 0x32333337464e4349 &&
              CONCAT26(uStack_4f,CONCAT15(local_50,CONCAT41(uStack_54,local_58._3_1_))) ==
              0x4c413233333746)) ||
            (CONCAT44(uStack_54,local_58) == 0x39313337464e4349 &&
             CONCAT26(uStack_4f,CONCAT15(local_50,CONCAT41(uStack_54,local_58._3_1_))) ==
             0x4c413931333746)) ||
           (CONCAT44(uStack_54,local_58) == 0x36313337464e4349 && local_50 == '\0')) {
          printk(&DAT_00114145,"tran_get_fp_sensor_chip_id",0x334);
        }
        printk(&DAT_00117b98,"tran_get_fp_sensor_chip_id",0x336);
        g_fp_name_flg = 2;
        *(code **)(param_1 + 0x360) = cf_fp_irq_init_cfi_jt;
        *(code **)(param_1 + 0x368) = cf_proc_init_cfi_jt;
        *(char **)(param_1 + 0x278) = "fpsensor";
        *(code **)(param_1 + 0x370) = cf_proc_deinit_cfi_jt;
        *(undefined8 *)(param_1 + 900) = 0x7d0000003e8;
        uVar1 = s_chipone_tee_00115f82._0_8_;
        *(undefined4 *)(param_1 + 0x100) = 0x656574;
        uVar5 = 0;
        *(undefined8 *)(param_1 + 0xf8) = uVar1;
        *(code **)(param_1 + 0x1c0) = cf_fb_notifier_callback_cfi_jt;
        goto LAB_00106f8c;
      }
      if (local_48 == 0x534e455354524f46 && (short)local_40 == 0x45) {
        if (local_58 == 0x37395346 && CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x323237) {
          printk(&DAT_001184cd,"tran_get_fp_sensor_chip_id",0x342);
        }
        printk(&DAT_00117101,"tran_get_fp_sensor_chip_id",0x344);
        g_fp_name_flg = 1;
        *(char **)(param_1 + 0x278) = "fortsense_fp";
        *(code **)(param_1 + 0x360) = sf_fp_irq_init_cfi_jt;
        *(code **)(param_1 + 0x368) = sf_proc_init_cfi_jt;
        uVar1 = CONCAT62(s_fortsense_tee_00117896._8_6_,s_fortsense_tee_00117896._6_2_);
        *(code **)(param_1 + 0x370) = sf_proc_deinit_cfi_jt;
        uVar5 = CONCAT26(s_fortsense_tee_00117896._6_2_,s_fortsense_tee_00117896._0_6_);
        *(undefined8 *)(param_1 + 900) = 0x1770000007d0;
        *(undefined8 *)(param_1 + 0xfe) = uVar1;
        *(undefined8 *)(param_1 + 0xf8) = uVar5;
        DAT_00110940 = (undefined **)&sf_sysfs_entries;
        *(undefined8 *)(param_1 + 0x2c8) = 0xfffffffe0;
        *(long *)(param_1 + 0x2d0) = param_1 + 0x2d0;
        *(long *)(param_1 + 0x2d8) = param_1 + 0x2d0;
        *(code **)(param_1 + 0x2e0) = sf_ctl_device_event_cfi_jt;
        pcVar7 = sf_fb_notifier_callback_cfi_jt;
      }
      else {
        if (local_48 == 0x4345544c41434f46 && (short)local_40 == 0x48) {
          if (((local_58 == 0x33395446 && CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x313733
               ) || (local_58 == 0x33395446 &&
                     CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x323633)) ||
             ((local_58 == 0x33395446 && CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x313933
              || ((local_58 == 0x33395446 &&
                   CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x363933 ||
                  (local_58 == 0x33395446 &&
                   CONCAT31((undefined3)uStack_54,local_58._3_1_) == 0x393933)))))) {
            printk(&DAT_001138e7,"tran_get_fp_sensor_chip_id",0x352);
          }
          printk(&DAT_00114470,"tran_get_fp_sensor_chip_id",0x354);
          g_fp_name_flg = 8;
          *(char **)(param_1 + 0x278) = "focaltech_fp";
          *(code **)(param_1 + 0x368) = ftf_proc_init_cfi_jt;
          *(code **)(param_1 + 0x360) = ftf_fp_irq_init_cfi_jt;
          *(code **)(param_1 + 0x370) = ftf_proc_deinit_cfi_jt;
          *(undefined8 *)(param_1 + 900) = 0xbb800001388;
          uVar5 = CONCAT26(s_focaltech_tee_00118010._6_2_,s_focaltech_tee_00118010._0_6_);
          uVar1 = CONCAT62(s_focaltech_tee_00118010._8_6_,s_focaltech_tee_00118010._6_2_);
          *(code **)(param_1 + 0x1c0) = ftf_fb_notifier_callback_cfi_jt;
          *(undefined8 *)(param_1 + 0x2c8) = 0xfffffffe0;
          *(undefined8 *)(param_1 + 0xfe) = uVar1;
          *(undefined8 *)(param_1 + 0xf8) = uVar5;
          *(long *)(param_1 + 0x2d0) = param_1 + 0x2d0;
          *(long *)(param_1 + 0x2d8) = param_1 + 0x2d0;
          uVar5 = 0;
          *(code **)(param_1 + 0x2e0) = ff_ctl_device_event_cfi_jt;
          goto LAB_00106f8c;
        }
        if (iVar2 != 0x454c4953 || local_48._3_4_ != 0x444145) {
          if (local_48 == 0x5245474e49464443 && (char)local_40 == '\0') {
            if (CONCAT44(uStack_54,local_58) == 0x4d53303839535046 && local_50 == '\0') {
              printk(&DAT_00114f52,"tran_get_fp_sensor_chip_id",0x37f);
            }
            printk(&DAT_00114194,"tran_get_fp_sensor_chip_id",0x381);
            g_fp_name_flg = 5;
            *(char **)(param_1 + 0x278) = "fpsdev0";
            *(code **)(param_1 + 0x360) = cdf_fp_irq_init_cfi_jt;
            *(code **)(param_1 + 0x368) = cdf_proc_init_cfi_jt;
            uVar5 = CONCAT35(s_cdfinger_tee_0011851e._5_3_,s_cdfinger_tee_0011851e._0_5_);
            uVar1 = CONCAT53(s_cdfinger_tee_0011851e._8_5_,s_cdfinger_tee_0011851e._5_3_);
            *(code **)(param_1 + 0x370) = cdf_proc_deinit_cfi_jt;
            *(undefined8 *)(param_1 + 900) = 0x7d0000003e8;
            *(undefined8 *)(param_1 + 0xfd) = uVar1;
            *(undefined8 *)(param_1 + 0xf8) = uVar5;
            init_timer_key(param_1 + 0x418,int_timer_handle_cfi_jt,0,"cdfinger_fp_timer",0);
            add_timer(param_1 + 0x418);
            *(code **)(param_1 + 0x378) = cdfinger_customize_input_init_cfi_jt;
            uVar4 = kthread_create_on_node
                              (cdfinger_thread_func_cfi_jt,param_1,0xffffffff,"finger_thread");
            if (uVar4 < 0xfffffffffffff001) {
              wake_up_process(uVar4);
              uVar5 = 0;
              *(ulong *)(param_1 + 0x450) = uVar4;
              *(code **)(param_1 + 0x1c0) = cdf_fb_notifier_callback_cfi_jt;
              goto LAB_00106f8c;
            }
            *(ulong *)(param_1 + 0x450) = uVar4;
            puVar3 = &DAT_00112343;
            uVar5 = 0x387;
          }
          else {
            puVar3 = &DAT_001173f8;
            uVar5 = 0x391;
          }
          goto LAB_00106e48;
        }
        if (((CONCAT44(uStack_54,local_58) == 0x373531364c5347) ||
            (CONCAT44(uStack_54,local_58) == 0x393531364c5347)) ||
           (CONCAT44(uStack_54,local_58) == 0x333931364c5347)) {
          printk(&DAT_0011208b,"tran_get_fp_sensor_chip_id",0x361);
          g_fp_name_flg = 4;
          *(char **)(param_1 + 0x278) = "silead_fp";
          *(code **)(param_1 + 0x370) = sif_proc_deinit_cfi_jt;
          *(code **)(param_1 + 0x368) = sif_proc_init_cfi_jt;
          uVar5 = s_silead_tee_001135aa._0_8_;
          *(code **)(param_1 + 0x360) = sif_fp_irq_init_cfi_jt;
          *(undefined8 *)(param_1 + 900) = 0xbb800001388;
          *(undefined4 *)(param_1 + 0xff) = 0x656574;
          *(undefined8 *)(param_1 + 0xf8) = uVar5;
          puVar3 = &DAT_00115f95;
          uVar6 = 0x362;
LAB_001076ac:
          printk(puVar3,"tran_get_fp_sensor_chip_id",uVar6);
        }
        else if (CONCAT44(uStack_54,local_58) == 0x323030374c5347) {
          printk(&DAT_0011208b,"tran_get_fp_sensor_chip_id",0x367);
          g_fp_name_flg = 4;
          *(code **)(param_1 + 0x360) = sif_fp_irq_init_cfi_jt;
          *(code **)(param_1 + 0x368) = sif_proc_init_cfi_jt;
          uVar5 = CONCAT17(s_silead_opt_tee_0011801e[7],s_silead_opt_tee_0011801e._0_7_);
          uVar1 = CONCAT71(s_silead_opt_tee_0011801e._8_7_,s_silead_opt_tee_0011801e[7]);
          *(code **)(param_1 + 0x370) = sif_proc_deinit_cfi_jt;
          *(char **)(param_1 + 0x278) = "silead_fp";
          puVar3 = &DAT_001190e3;
          uVar6 = 0x368;
          *(undefined8 *)(param_1 + 900) = 0xbb800001388;
          *(undefined8 *)(param_1 + 0xff) = uVar1;
          *(undefined8 *)(param_1 + 0xf8) = uVar5;
          goto LAB_001076ac;
        }
        printk(&DAT_001173b1,"tran_get_fp_sensor_chip_id",0x36a);
        slf_write_reg(&tran_chip_config,0xe4,0xb5);
        uVar5 = wakeup_source_register(0,"silfp_wakelock_hal");
        *(undefined8 *)(param_1 + 0x3c8) = uVar5;
        *(undefined4 *)(param_1 + 0x40c) = 0;
        *(undefined8 *)(param_1 + 0x2c8) = 0xfffffffe0;
        *(long *)(param_1 + 0x2d0) = param_1 + 0x2d0;
        *(long *)(param_1 + 0x2d8) = param_1 + 0x2d0;
        *(undefined4 *)(param_1 + 0x3a8) = 0;
        *(code **)(param_1 + 0x2e0) = silfp_work_func_cfi_jt;
        __init_swait_queue_head(param_1 + 0x3b0,"&x->wait",&__init_completion___key);
        pcVar7 = sif_fb_notifier_callback_cfi_jt;
      }
      uVar5 = 0;
      *(code **)(param_1 + 0x1c0) = pcVar7;
      goto LAB_00106f8c;
    }
    puVar3 = &DAT_00118817;
    uVar5 = 0x314;
  }
LAB_00106e48:
  printk(puVar3,"tran_get_fp_sensor_chip_id",uVar5);
  uVar5 = 0xffffffff;
LAB_00106f8c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}

