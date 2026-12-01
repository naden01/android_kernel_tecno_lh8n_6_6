// hvdcp20_hal_get_vbus  entry=00103d40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void hvdcp20_hal_get_vbus(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  int local_34;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_34 = 0;
  if (param_1 == 0) {
    iVar1 = -0x16;
    goto LAB_00103d8c;
  }
  iVar1 = charger_dev_get_vbus(**(undefined8 **)(param_1 + 0x6c0),&local_34);
  if (iVar1 < 0) {
    local_30 = 0;
    if (get_pmic_vbus_chg_psy == 0) {
      get_pmic_vbus_chg_psy = power_supply_get_by_name("mtk_charger_type");
      if (get_pmic_vbus_chg_psy != 0) goto LAB_00103ddc;
LAB_00103de4:
      printk(&DAT_001064c0,"get_pmic_vbus");
      iVar1 = -1;
    }
    else {
LAB_00103ddc:
      if (0xfffffffffffff000 < get_pmic_vbus_chg_psy) goto LAB_00103de4;
      iVar1 = power_supply_get_property(get_pmic_vbus_chg_psy,0xc,&local_30);
    }
    local_34 = (int)local_30 * 1000;
    printk(&DAT_00105567,"get_pmic_vbus");
    if (iVar1 < 0) {
      printk(&DAT_001052c0,"hvdcp20_hal_get_vbus",iVar1);
    }
  }
  iVar1 = local_34;
LAB_00103d8c:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}

