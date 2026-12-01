// hvdcp20_set_ta_vchr  entry=00103188

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 hvdcp20_set_ta_vchr(long param_1,uint param_2)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  long lVar9;
  undefined *puVar10;
  long *plVar11;
  ulong uVar12;
  undefined8 *in_x18;
  long lVar13;
  uint uVar14;
  uint uVar15;
  undefined8 unaff_x30;
  char local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  uVar12 = (ulong)param_2 / 1000;
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_001061ad,"hvdcp20_set_ta_vchr",uVar12);
  }
  lVar13 = *(long *)(param_1 + 0xe0);
  uVar14 = 0;
  uVar15 = 0;
  do {
    iVar4 = hvdcp20_hal_get_vbus(param_1);
    if (-1 < hvdcp20_dbg_level) {
      printk(&DAT_00105407,"_hvdcp20_set_ta_vchr");
    }
    if (*(char *)(*(long *)(param_1 + 0xe0) + 0xa8) != '\0') {
      if (hvdcp20_dbg_level < 1) {
        iVar5 = -1;
      }
      else {
        printk(&DAT_001055c9,"_hvdcp20_set_ta_vchr");
        iVar5 = -1;
      }
      goto LAB_001032c8;
    }
    if (param_1 == 0) {
      iVar5 = -0x16;
LAB_001032bc:
      if (0 < hvdcp20_dbg_level) {
        puVar10 = &DAT_00105eef;
LAB_001034bc:
        printk(puVar10,"_hvdcp20_set_ta_vchr",iVar5);
      }
    }
    else {
      plVar11 = *(long **)(param_1 + 0x6c0);
      if (((plVar11[1] != 0) && (*plVar11 != 0)) && (*(int *)(param_1 + 0x10) == 1)) {
        local_6c[0] = '\0';
        charger_dev_is_chip_enabled(plVar11[1],local_6c);
        if (local_6c[0] != '\0') {
          lVar9 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
          if (lVar9 != 0) {
            charger_dev_enable(lVar9,0);
          }
          printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
        }
        plVar11 = *(long **)(param_1 + 0x6c0);
      }
      lVar9 = plVar11[2];
      if (lVar9 == 0) {
        lVar9 = *plVar11;
      }
      iVar5 = charger_dev_set_dp_0_6_v(lVar9);
      if (iVar5 < 0) goto LAB_001032bc;
      iVar5 = charger_dev_set_dp_3_0_v(**(undefined8 **)(param_1 + 0x6c0),1);
      if (iVar5 < 0) {
        if (hvdcp20_dbg_level < 1) goto LAB_001032c8;
        puVar10 = &DAT_00105c49;
        goto LAB_001034bc;
      }
      lVar9 = (*(long **)(param_1 + 0x6c0))[2];
      if (lVar9 == 0) {
        lVar9 = **(long **)(param_1 + 0x6c0);
      }
      iVar5 = charger_dev_set_dm_0_6_v(lVar9);
      if (iVar5 < 0) {
        if (0 < hvdcp20_dbg_level) {
          puVar10 = &DAT_00105b53;
          goto LAB_001034bc;
        }
      }
      else {
        msleep(0xfa);
        iVar5 = 0;
      }
    }
LAB_001032c8:
    iVar6 = hvdcp20_hal_get_vbus(param_1);
    iVar3 = iVar6 - param_2;
    iVar7 = -iVar3;
    if (-1 < iVar3) {
      iVar7 = iVar3;
    }
    if (0 < hvdcp20_dbg_level) {
      printk(&DAT_001061c6,"hvdcp20_set_ta_vchr",iVar5,iVar7,iVar6,param_2);
    }
    if ((iVar5 == 0) && (iVar7 < 1000000)) {
      if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_001058c9,"hvdcp20_set_ta_vchr",iVar4 / 1000,iVar6 / 1000,uVar12);
      }
      uVar8 = 0;
      goto LAB_00103580;
    }
    if (param_1 != 0) {
      charger_dev_set_dp_3_0_v(**(undefined8 **)(param_1 + 0x6c0),0);
    }
    iVar7 = hvdcp20_hal_set_mivr(param_1,0,*(undefined4 *)(lVar13 + 0xe4));
    if ((iVar7 < 0) && (0 < hvdcp20_dbg_level)) {
      printk(&DAT_0010585e,"hvdcp20_set_ta_vchr",iVar7);
    }
    uVar2 = (uint)(1 < uVar14 || iVar5 == 0);
    uVar14 = uVar14 + (uVar2 ^ 1);
    uVar15 = uVar15 + uVar2;
    if ((-1 < hvdcp20_dbg_level) &&
       (printk(&DAT_00105483,"hvdcp20_set_ta_vchr",uVar14,uVar15,iVar4 / 1000,iVar6 / 1000,uVar12),
       -1 < hvdcp20_dbg_level)) {
      uVar1 = *(undefined1 *)(lVar13 + 0xa8);
      uVar8 = hvdcp20_hal_get_charger_type(param_1);
      printk(&DAT_00105c6a,"hvdcp20_set_ta_vchr",uVar1,uVar8,uVar15,2);
    }
    if (((*(char *)(lVar13 + 0xa8) != '\0') ||
        (iVar4 = hvdcp20_hal_get_charger_type(param_1), 1 < uVar15)) || (iVar4 != 5)) {
      if (iVar6 < 2500000) {
        hrtimer_start_range_ns(&hvdcp20_huawei_hrtimer,1500000000,0,1);
        *(undefined1 *)(pinfo + 0x164) = 1;
        printk(&DAT_0010621e,"hvdcp20_set_ta_vchr");
      }
      uVar8 = 0xfffffffe;
      if (*(char *)(lVar13 + 0xa8) != '\0') {
        uVar8 = 0xffffffff;
      }
      if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_00105a15,"hvdcp20_set_ta_vchr",*(int *)(lVar13 + 0xb8) / 1000,iVar6 / 1000,
               uVar12);
      }
LAB_00103580:
      if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return uVar8;
    }
  } while( true );
}

