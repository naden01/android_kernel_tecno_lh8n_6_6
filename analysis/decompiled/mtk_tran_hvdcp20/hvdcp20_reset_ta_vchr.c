// hvdcp20_reset_ta_vchr  entry=001002b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int hvdcp20_reset_ta_vchr(long param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  long lVar6;
  undefined8 *in_x18;
  undefined8 *puVar7;
  bool bVar8;
  long lVar9;
  undefined8 unaff_x30;
  char local_4c [4];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_00105407,"hvdcp20_reset_ta_vchr");
  }
  lVar9 = *(long *)(param_1 + 0xe0);
  iVar3 = hvdcp20_hal_set_mivr(param_1,0,*(undefined4 *)(lVar9 + 0xe4));
  if ((iVar3 < 0) && (0 < hvdcp20_dbg_level)) {
    printk(&DAT_0010585e,"hvdcp20_reset_ta_vchr",iVar3);
    if (param_1 == 0) goto LAB_00100604;
LAB_00100314:
    puVar7 = *(undefined8 **)(param_1 + 0x6c0);
    if (puVar7[2] == 0) {
      iVar3 = charger_dev_set_dm_dp_dm_recover(*puVar7);
    }
    else {
      charger_dev_set_dm_dp_dm_recover();
      iVar3 = charger_dev_set_dp_3_0_v(*puVar7,0);
    }
    if (-1 < iVar3) {
      *(undefined4 *)(lVar9 + 0xb8) = 5000000;
      lVar6 = (*(long **)(param_1 + 0x6c0))[1];
      if (((lVar6 != 0) && (**(long **)(param_1 + 0x6c0) != 0)) && (*(int *)(param_1 + 0x10) == 1))
      {
        local_4c[0] = '\0';
        charger_dev_is_chip_enabled(lVar6,local_4c);
        if (local_4c[0] != '\0') {
          lVar6 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
          if (lVar6 != 0) {
            charger_dev_enable(lVar6,0);
          }
          printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
        }
      }
      iVar4 = hvdcp20_hal_get_vbus(param_1);
      if (-1 < hvdcp20_dbg_level) {
        printk(&DAT_0010527b,"hvdcp20_reset_ta_vchr",*(undefined4 *)(lVar9 + 0xb8),iVar4);
      }
      iVar2 = iVar4 - *(int *)(lVar9 + 0xb8);
      iVar1 = -iVar2;
      if (-1 < iVar2) {
        iVar1 = iVar2;
      }
      if (iVar1 < 0xf4241) {
LAB_00100560:
        *(undefined4 *)(lVar9 + 0xc0) = 0xffffffff;
        *(int *)(lVar9 + 0xc4) = iVar4;
        bVar8 = true;
      }
      else {
        lVar6 = (*(long **)(param_1 + 0x6c0))[1];
        if (((lVar6 != 0) && (**(long **)(param_1 + 0x6c0) != 0)) && (*(int *)(param_1 + 0x10) == 1)
           ) {
          local_4c[0] = '\0';
          charger_dev_is_chip_enabled(lVar6,local_4c);
          if (local_4c[0] != '\0') {
            lVar6 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
            if (lVar6 != 0) {
              charger_dev_enable(lVar6,0);
            }
            printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
          }
        }
        iVar4 = hvdcp20_hal_get_vbus(param_1);
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_0010527b,"hvdcp20_reset_ta_vchr",*(undefined4 *)(lVar9 + 0xb8),iVar4);
        }
        iVar2 = iVar4 - *(int *)(lVar9 + 0xb8);
        iVar1 = -iVar2;
        if (-1 < iVar2) {
          iVar1 = iVar2;
        }
        if (iVar1 < 0xf4241) goto LAB_00100560;
        lVar6 = (*(long **)(param_1 + 0x6c0))[1];
        if (((lVar6 != 0) && (**(long **)(param_1 + 0x6c0) != 0)) && (*(int *)(param_1 + 0x10) == 1)
           ) {
          local_4c[0] = '\0';
          charger_dev_is_chip_enabled(lVar6,local_4c);
          if (local_4c[0] != '\0') {
            lVar6 = *(long *)(*(long *)(param_1 + 0x6c0) + 8);
            if (lVar6 != 0) {
              charger_dev_enable(lVar6,0);
            }
            printk(&DAT_00105245,"hvdcp20_hal_enable_charger",1,0);
          }
        }
        iVar4 = hvdcp20_hal_get_vbus(param_1);
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_0010527b,"hvdcp20_reset_ta_vchr",*(undefined4 *)(lVar9 + 0xb8),iVar4);
        }
        iVar2 = iVar4 - *(int *)(lVar9 + 0xb8);
        iVar1 = -iVar2;
        if (-1 < iVar2) {
          iVar1 = iVar2;
        }
        if (iVar1 < 0xf4241) goto LAB_00100560;
        bVar8 = false;
      }
      uVar5 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),0);
      printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",0,uVar5);
      *(undefined4 *)(lVar9 + 0x114) = 0;
      *(undefined4 *)(lVar9 + 0x11c) = 0;
      if (bVar8) {
        uVar5 = hvdcp20_hal_get_vbus(param_1);
        *(undefined4 *)(lVar9 + 0xd0) = uVar5;
        if (-1 < hvdcp20_dbg_level) {
          printk(&DAT_0010520f,"hvdcp20_reset_ta_vchr");
        }
      }
      else {
        if (0 < hvdcp20_dbg_level) {
          printk(&DAT_0010554f,"hvdcp20_reset_ta_vchr",iVar3);
        }
        iVar4 = hvdcp20_hal_set_mivr(param_1,0,*(int *)(lVar9 + 0xbc) + -800000);
        iVar3 = -2;
        if ((iVar4 < 0) && (0 < hvdcp20_dbg_level)) {
          printk(&DAT_0010585e,"hvdcp20_reset_ta_vchr",iVar4);
          iVar3 = -2;
        }
      }
      goto LAB_00100610;
    }
  }
  else {
    if (param_1 != 0) goto LAB_00100314;
LAB_00100604:
    iVar3 = -0x16;
  }
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_0010554f,"hvdcp20_reset_ta_vchr",iVar3);
  }
LAB_00100610:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

