// hvdcp20_hal_get_min_charging_current  entry=001046ec

undefined8 hvdcp20_hal_get_min_charging_current(long param_1,int param_2,undefined4 *param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  if (param_2 == 1) {
    lVar1 = (*(long **)(param_1 + 0x6c0))[1];
  }
  else {
    if (param_2 != 0) goto LAB_00104744;
    lVar1 = **(long **)(param_1 + 0x6c0);
  }
  if (lVar1 != 0) {
    charger_dev_get_min_charging_current(lVar1,param_3);
  }
LAB_00104744:
  printk(&DAT_00105245,"hvdcp20_hal_get_min_charging_current",param_2,*param_3);
  return 0;
}

