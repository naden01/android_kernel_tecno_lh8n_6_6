// tc30_set_ta_vchr  entry=00103108

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 tc30_set_ta_vchr(long param_1,uint param_2)

{
  long lVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  long lVar10;
  undefined8 extraout_x1;
  undefined8 uVar11;
  undefined8 extraout_x1_00;
  ulong uVar12;
  undefined8 *in_x18;
  long lVar13;
  uint uVar14;
  uint uVar15;
  undefined8 unaff_x30;
  undefined1 auVar16 [16];
  char local_6c [4];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  uVar12 = (ulong)param_2 / 1000;
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00105de4,"tc30_set_ta_vchr",uVar12);
  }
  lVar13 = *(long *)(param_1 + 0xe0);
  uVar14 = 0;
  uVar15 = 0;
  do {
    iVar5 = tc30_hal_get_vbus(param_1);
    if (-1 < tc30_dbg_level) {
      printk(&DAT_0010515f,"_tc30_set_ta_vchr");
    }
    if (*(char *)(*(long *)(param_1 + 0xe0) + 0xa8) == '\0') {
      if (param_1 == 0) {
        iVar6 = -0x16;
      }
      else {
        lVar10 = **(long **)(param_1 + 0x6c0);
        lVar1 = (*(long **)(param_1 + 0x6c0))[1];
        if (((lVar1 != 0) && (lVar10 != 0)) && (*(int *)(param_1 + 0x10) == 1)) {
          local_6c[0] = '\0';
          charger_dev_is_chip_enabled(lVar1,local_6c);
          if (local_6c[0] != '\0') {
            lVar10 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
            if (lVar10 != 0) {
              charger_dev_enable(lVar10,0);
            }
            printk(&DAT_00104faf,"tc30_hal_enable_charger",1,0);
          }
          lVar10 = **(long **)(param_1 + 0x6c0);
        }
        iVar6 = charger_dev_set_tc30_gpio_enable(lVar10,1);
        if (-1 < iVar6) {
          msleep(0xfa);
          iVar6 = 0;
          goto LAB_00103218;
        }
      }
      if (0 < tc30_dbg_level) {
        printk(&DAT_001052cf,"_tc30_set_ta_vchr",iVar6);
      }
    }
    else {
      if (0 < tc30_dbg_level) {
        printk(&DAT_00105363,"_tc30_set_ta_vchr");
      }
      iVar6 = -1;
    }
LAB_00103218:
    auVar16 = tc30_hal_get_vbus(param_1);
    uVar11 = auVar16._8_8_;
    iVar7 = auVar16._0_4_;
    iVar4 = iVar7 - param_2;
    iVar8 = -iVar4;
    if (-1 < iVar4) {
      iVar8 = iVar4;
    }
    if (0 < tc30_dbg_level) {
      printk(&DAT_00105dfd,"tc30_set_ta_vchr",iVar6,iVar8,auVar16._0_8_ & 0xffffffff,param_2);
      uVar11 = extraout_x1_00;
    }
    if ((iVar6 == 0) && (iVar8 < 1000000)) {
      if (tc30_dbg_level < 0) {
        uVar9 = 0;
      }
      else {
        printk(&DAT_0010561f,"tc30_set_ta_vchr",iVar5 / 1000,iVar7 / 1000,uVar12);
        uVar9 = 0;
      }
      goto LAB_00103450;
    }
    if (param_1 != 0) {
      charger_dev_set_tc30_gpio_enable(**(undefined8 **)(param_1 + 0x6c0),0);
      uVar11 = extraout_x1;
    }
    iVar8 = tc30_hal_set_mivr(param_1,uVar11,*(undefined4 *)(lVar13 + 0xe4));
    if ((iVar8 < 0) && (0 < tc30_dbg_level)) {
      printk(&DAT_001055bb,"tc30_set_ta_vchr",iVar8);
    }
    uVar3 = (uint)(1 < uVar14 || iVar6 == 0);
    uVar14 = uVar14 + (uVar3 ^ 1);
    uVar15 = uVar15 + uVar3;
    if ((-1 < tc30_dbg_level) &&
       (printk(&DAT_001051cd,"tc30_set_ta_vchr",uVar14,uVar15,iVar5 / 1000,iVar7 / 1000,uVar12),
       -1 < tc30_dbg_level)) {
      uVar2 = *(undefined1 *)(lVar13 + 0xa8);
      uVar9 = tc30_hal_get_charger_type(param_1);
      printk(&DAT_00105984,"tc30_set_ta_vchr",uVar2,uVar9,uVar15,2);
    }
    if (*(char *)(lVar13 + 0xa8) != '\0') {
      uVar9 = 0xffffffff;
      goto joined_r0x00103430;
    }
    iVar5 = tc30_hal_get_charger_type(param_1);
  } while ((uVar15 < 2) && (iVar5 == 5));
  uVar9 = 0xfffffffe;
  if (*(char *)(lVar13 + 0xa8) != '\0') {
    uVar9 = 0xffffffff;
  }
joined_r0x00103430:
  if (-1 < tc30_dbg_level) {
    printk(&DAT_00105798,"tc30_set_ta_vchr",*(int *)(lVar13 + 0xb8) / 1000,iVar7 / 1000,uVar12);
  }
LAB_00103450:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}

