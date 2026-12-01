// tc30_reset_ta_vchr  entry=00100274

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 tc30_reset_ta_vchr(long param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  long lVar5;
  undefined8 extraout_x1;
  undefined8 extraout_x1_00;
  undefined8 uVar6;
  undefined8 extraout_x1_01;
  undefined8 extraout_x1_02;
  undefined8 extraout_x1_03;
  undefined8 extraout_x1_04;
  undefined8 extraout_x1_05;
  undefined8 extraout_x1_06;
  undefined8 *in_x18;
  undefined8 uVar7;
  bool bVar8;
  long lVar9;
  long *plVar10;
  int *piVar11;
  undefined8 unaff_x30;
  undefined1 auVar12 [16];
  char local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  if (tc30_dbg_level < 0) {
    lVar9 = *(long *)(param_1 + 0xe0);
    if (param_1 == 0) goto LAB_00100300;
LAB_001002c0:
    iVar3 = charger_dev_set_tc30_gpio_enable(**(undefined8 **)(param_1 + 0x6c0),0);
    param_2 = extraout_x1;
    if (iVar3 < 0) goto LAB_00100300;
  }
  else {
    printk(&DAT_0010515f,"tc30_reset_ta_vchr");
    lVar9 = *(long *)(param_1 + 0xe0);
    param_2 = extraout_x1_00;
    if (param_1 != 0) goto LAB_001002c0;
LAB_00100300:
    if (0 < tc30_dbg_level) {
      printk(&DAT_001052cf,"tc30_reset_ta_vchr");
      param_2 = extraout_x1_02;
    }
  }
  iVar3 = tc30_hal_set_mivr(param_1,param_2,*(undefined4 *)(lVar9 + 0xe4));
  if ((iVar3 < 0) && (0 < tc30_dbg_level)) {
    printk(&DAT_001055bb,"tc30_reset_ta_vchr",iVar3);
    if (param_1 == 0) goto LAB_0010032c;
LAB_00100570:
    if (**(long **)(param_1 + 0x6c0) != 0) {
      charger_dev_set_input_current(**(long **)(param_1 + 0x6c0),2000000);
    }
    printk(&DAT_00104faf,"tc30_hal_set_input_current",0,2000000);
    *(undefined4 *)(lVar9 + 0xb8) = 5000000;
    lVar5 = (*(long **)(param_1 + 0x6c0))[1];
    if (((lVar5 != 0) && (**(long **)(param_1 + 0x6c0) != 0)) && (*(int *)(param_1 + 0x10) == 1)) {
      local_6c[0] = '\0';
      charger_dev_is_chip_enabled(lVar5,local_6c);
      if (local_6c[0] != '\0') {
        lVar5 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
        if (lVar5 != 0) {
          charger_dev_enable(lVar5,0);
        }
        printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
      }
    }
    uVar7 = 0;
  }
  else {
    if (param_1 != 0) goto LAB_00100570;
LAB_0010032c:
    if (0 < tc30_dbg_level) {
      printk(&DAT_00105229,"tc30_reset_ta_vchr",0xffffffea);
    }
    *(undefined4 *)(lVar9 + 0xb8) = 5000000;
    uVar7 = 0xffffffea;
  }
  piVar11 = (int *)(lVar9 + 0xb8);
  plVar10 = (long *)(param_1 + 0x6c0);
  auVar12 = tc30_hal_get_vbus(param_1);
  uVar6 = auVar12._8_8_;
  iVar3 = auVar12._0_4_;
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00105004,"tc30_reset_ta_vchr",*piVar11,auVar12._0_8_ & 0xffffffff);
    uVar6 = extraout_x1_03;
  }
  iVar2 = iVar3 - *piVar11;
  iVar1 = -iVar2;
  if (-1 < iVar2) {
    iVar1 = iVar2;
  }
  if (1000000 < iVar1) {
    if (param_1 != 0) {
      lVar5 = ((long *)*plVar10)[1];
      if (((lVar5 != 0) && (*(long *)*plVar10 != 0)) && (*(int *)(param_1 + 0x10) == 1)) {
        local_6c[0] = '\0';
        charger_dev_is_chip_enabled(lVar5,local_6c);
        if (local_6c[0] != '\0') {
          if (*(long *)(*plVar10 + 8) != 0) {
            charger_dev_enable(*(long *)(*plVar10 + 8),0);
          }
          printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
        }
      }
    }
    auVar12 = tc30_hal_get_vbus(param_1);
    uVar6 = auVar12._8_8_;
    iVar3 = auVar12._0_4_;
    if (-1 < tc30_dbg_level) {
      printk(&DAT_00105004,"tc30_reset_ta_vchr",*piVar11,auVar12._0_8_ & 0xffffffff);
      uVar6 = extraout_x1_04;
    }
    iVar2 = iVar3 - *piVar11;
    iVar1 = -iVar2;
    if (-1 < iVar2) {
      iVar1 = iVar2;
    }
    if (1000000 < iVar1) {
      if (param_1 != 0) {
        lVar5 = ((long *)*plVar10)[1];
        if (((lVar5 != 0) && (*(long *)*plVar10 != 0)) && (*(int *)(param_1 + 0x10) == 1)) {
          local_6c[0] = '\0';
          charger_dev_is_chip_enabled(lVar5,local_6c);
          if (local_6c[0] != '\0') {
            if (*(long *)(*plVar10 + 8) != 0) {
              charger_dev_enable(*(long *)(*plVar10 + 8),0);
            }
            printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
          }
        }
      }
      auVar12 = tc30_hal_get_vbus(param_1);
      uVar6 = auVar12._8_8_;
      iVar3 = auVar12._0_4_;
      if (-1 < tc30_dbg_level) {
        printk(&DAT_00105004,"tc30_reset_ta_vchr",*piVar11,auVar12._0_8_ & 0xffffffff);
        uVar6 = extraout_x1_06;
      }
      iVar2 = iVar3 - *piVar11;
      iVar1 = -iVar2;
      if (-1 < iVar2) {
        iVar1 = iVar2;
      }
      if (1000000 < iVar1) {
        bVar8 = false;
        goto joined_r0x00100450;
      }
    }
  }
  *(undefined4 *)(lVar9 + 0xc0) = 0xffffffff;
  *(int *)(lVar9 + 0xc4) = iVar3;
  bVar8 = true;
joined_r0x00100450:
  if (param_1 != 0) {
    uVar4 = charger_dev_enable_6pin_battery_charging(*(undefined8 *)*plVar10,0);
    printk(&DAT_0010541a,"tc30_hal_vbat_mon_en",0,uVar4);
    uVar6 = extraout_x1_01;
  }
  *(undefined4 *)(lVar9 + 0x114) = 0;
  *(undefined4 *)(lVar9 + 0x11c) = 0;
  if (bVar8) {
    uVar4 = tc30_hal_get_vbus(param_1);
    *(undefined4 *)(lVar9 + 0xd0) = uVar4;
    if (-1 < tc30_dbg_level) {
      printk(&DAT_00104f77,"tc30_reset_ta_vchr");
    }
  }
  else {
    if (0 < tc30_dbg_level) {
      printk(&DAT_001052cf,"tc30_reset_ta_vchr",uVar7);
      uVar6 = extraout_x1_05;
    }
    iVar3 = tc30_hal_set_mivr(param_1,uVar6,*(int *)(lVar9 + 0xbc) + -800000);
    uVar7 = 0xfffffffe;
    if ((iVar3 < 0) && (0 < tc30_dbg_level)) {
      printk(&DAT_001055bb,"tc30_reset_ta_vchr",iVar3);
      uVar7 = 0xfffffffe;
    }
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar7;
}

