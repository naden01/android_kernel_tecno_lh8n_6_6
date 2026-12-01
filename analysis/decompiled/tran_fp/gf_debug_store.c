// gf_debug_store  entry=0010a428

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 gf_debug_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  ulong uVar5;
  undefined8 uVar6;
  long lVar7;
  undefined8 *in_x18;
  long lVar8;
  code *pcVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined8 unaff_x30;
  undefined8 ****local_178;
  undefined8 ****local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 ****local_120;
  undefined8 ****local_118;
  undefined8 uStack_110;
  undefined4 *local_108;
  undefined4 *puStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulong local_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 ****local_90;
  undefined8 ****local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  lVar8 = *(long *)(param_1 + 0x98);
  iVar2 = strncmp(param_3,"-8",2);
  if (iVar2 == 0) {
    printk(&DAT_001153d2,"gf_debug_store",0x6e);
    mt_spi_enable_master_clk(*(undefined8 *)(lVar8 + 8));
  }
  else {
    iVar2 = strncmp(param_3,"-9",2);
    if (iVar2 == 0) {
      printk(&DAT_00113c8a,"gf_debug_store",0x72);
      mt_spi_disable_master_clk(*(undefined8 *)(lVar8 + 8));
    }
    else {
      iVar2 = strncmp(param_3,"-10",3);
      if (iVar2 == 0) {
        printk(&DAT_00116af6,"gf_debug_store",0x76);
        tran_init_eint(lVar8);
        lVar7 = (*(long **)(lVar8 + 8))[0xe];
        if (lVar7 == 0) {
          lVar7 = **(long **)(lVar8 + 8);
        }
        iVar2 = request_threaded_irq
                          (*(undefined4 *)(lVar8 + 0x1f0),0,gf_irq_cfi_jt,0x2001,lVar7,lVar8);
        if (iVar2 == 0) {
          printk(&DAT_0011810b,"gf_debug_store",0x7c);
        }
        else {
          printk(&DAT_00113cde,"gf_debug_store",0x7e,iVar2);
        }
        pcVar9 = *(code **)(lVar8 + 0x358);
        *(undefined1 *)(lVar8 + 0x1d9) = 1;
        if (4 < ((ulong)(pcVar9 + -0x10ff70) >> 3 | (long)pcVar9 << 0x3d)) {
          __cfi_slowpath(0xa556e69c3f73342b,pcVar9);
        }
        (*pcVar9)(lVar8);
        *(code **)(lVar8 + 0x1c0) = gf_fb_notifier_callback_cfi_jt;
        *(undefined1 *)(lVar8 + 0x1db) = 0;
        puVar4 = &DAT_00113247;
        uVar6 = 0x91;
      }
      else {
        iVar2 = strncmp(param_3,"-11",3);
        if (iVar2 == 0) {
          printk(&DAT_00112417,"gf_debug_store",0x94);
          pcVar9 = *(code **)(lVar8 + 0x350);
          if (4 < ((ulong)(pcVar9 + -0x10ff70) >> 3 | (long)pcVar9 << 0x3d)) {
            __cfi_slowpath(0xa556e69c3f73342b,pcVar9);
          }
          (*pcVar9)(lVar8);
          goto LAB_0010a62c;
        }
        iVar2 = strncmp(param_3,"-12",3);
        if (iVar2 == 0) {
          printk(&DAT_00114861,"gf_debug_store",0x98);
          pinctrl_select_state(*(undefined8 *)(lVar8 + 0x200),*(undefined8 *)(lVar8 + 0x210));
          __const_udelay(0x8312b0);
          gpio_to_desc(*(undefined4 *)(lVar8 + 0x1e8));
          uVar3 = gpiod_get_raw_value_cansleep();
          printk(&DAT_00117860,"tran_fp_reset_gpio_high",0x238,*(undefined4 *)(lVar8 + 0x1e8),uVar3)
          ;
          goto LAB_0010a62c;
        }
        iVar2 = strncmp(param_3,"-13",3);
        if (iVar2 == 0) {
          printk(&DAT_00117631,"gf_debug_store",0x9c,g_fp_vendor_id);
          puVar10 = *(undefined4 **)(lVar8 + 0x140);
          *puVar10 = 0xf0;
          puVar11 = puVar10 + 1;
          *(undefined1 *)puVar11 = 0xf1;
          uStack_f0 = 0;
          local_e8 = 0;
          uStack_e0 = 0;
          local_d8 = 0;
          uStack_d0 = 0;
          local_c8 = 0;
          local_b8 = 0;
          local_a8 = 0;
          uStack_a0 = 0;
          local_98 = 0;
          local_90 = (undefined8 ****)0x0;
          local_88 = (undefined8 ****)0x0;
          uStack_80 = 0;
          local_78 = 0;
          *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
          local_120 = &local_120;
          uStack_110 = 0;
          local_128 = 0;
          local_138 = 0;
          uStack_130 = 0;
          local_148 = 0;
          uStack_140 = 0;
          local_158 = 0;
          uStack_150 = 0;
          local_168 = 0;
          uStack_160 = 0;
          uStack_c0 = 0x50800;
          local_b0 = (ulong)tran_spi_speed;
          local_f8 = 3;
          local_178 = &local_178;
          local_170 = &local_178;
          local_118 = local_120;
          local_108 = puVar10;
          puStack_100 = puVar10;
          uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
          if ((uVar5 & 1) != 0) {
            local_178 = &local_90;
            local_170 = &local_90;
            local_90 = &local_178;
            local_88 = &local_178;
          }
          spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
          uStack_f0 = 0;
          local_e8 = 0;
          uStack_e0 = 0;
          local_d8 = 0;
          uStack_d0 = 0;
          local_c8 = 0;
          local_b8 = 0;
          local_a8 = 0;
          uStack_a0 = 0;
          local_98 = 0;
          local_90 = (undefined8 ****)0x0;
          local_88 = (undefined8 ****)0x0;
          uStack_80 = 0;
          local_78 = 0;
          local_120 = &local_120;
          *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
          uStack_110 = 0;
          local_128 = 0;
          local_138 = 0;
          uStack_130 = 0;
          local_148 = 0;
          uStack_140 = 0;
          local_158 = 0;
          uStack_150 = 0;
          local_168 = 0;
          uStack_160 = 0;
          uStack_c0 = 0x50800;
          local_b0 = (ulong)tran_spi_speed;
          local_f8 = 5;
          local_178 = &local_178;
          local_170 = &local_178;
          local_118 = local_120;
          local_108 = puVar11;
          puStack_100 = puVar11;
          uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
          if ((uVar5 & 1) != 0) {
            local_178 = &local_90;
            local_170 = &local_90;
            local_90 = &local_178;
            local_88 = &local_178;
          }
          spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
          uVar1 = *(uint *)((long)puVar10 + 5);
          printk(&DAT_00118df1,"gf_debug_store",0x9e,uVar1 & 0xff,uVar1 >> 8 & 0xff,
                 uVar1 >> 0x10 & 0xff,uVar1 >> 0x18);
          goto LAB_0010a62c;
        }
        puVar4 = &DAT_00118142;
        uVar6 = 0xa0;
      }
      printk(puVar4,"gf_debug_store",uVar6);
    }
  }
LAB_0010a62c:
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

