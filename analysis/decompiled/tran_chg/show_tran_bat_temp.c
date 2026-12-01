// show_tran_bat_temp  entry=00102e08

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long show_tran_bat_temp(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  long lVar2;
  undefined *puVar3;
  ulong uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  if (show_tran_bat_temp_info == 0) {
    lVar2 = power_supply_get_by_name("mtk-master-charger");
    if (lVar2 == 0) {
      if (0 < TRAN_THERMAL_LOG) {
        puVar3 = &DAT_0010456c;
LAB_00102f58:
        printk(puVar3,"show_tran_bat_temp");
      }
    }
    else {
      show_tran_bat_temp_info = power_supply_get_drvdata();
      if (show_tran_bat_temp_info != 0) goto LAB_00102ec8;
      if (0 < TRAN_THERMAL_LOG) {
        puVar3 = &DAT_001047ed;
        goto LAB_00102f58;
      }
    }
    uVar4 = 0;
  }
  else {
LAB_00102ec8:
    local_30 = 0;
    uVar4 = *(ulong *)(show_tran_bat_temp_info + 0x410);
    if ((uVar4 == 0) || (0xfffffffffffff000 < uVar4)) {
      printk(&DAT_00104818,"tran_get_battery_temperature");
      iVar1 = 0x1b;
    }
    else {
      power_supply_get_property(uVar4,0x33,&local_30);
      iVar1 = (int)local_30 / 10;
    }
    printk(&DAT_00104a90,"tran_get_battery_temperature",iVar1);
    uVar4 = (ulong)(iVar1 != -0x7f && iVar1 < 1);
  }
  iVar1 = sprintf(param_3,"%d\n",uVar4);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (long)iVar1;
}

