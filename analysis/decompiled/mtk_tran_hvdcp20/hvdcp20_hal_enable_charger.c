// hvdcp20_hal_enable_charger  entry=00103bd0

undefined8 hvdcp20_hal_enable_charger(long param_1,int param_2,uint param_3)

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
    if (param_2 != 0) goto LAB_00103c28;
    lVar1 = **(long **)(param_1 + 0x6c0);
  }
  if (lVar1 != 0) {
    charger_dev_enable(lVar1,param_3 & 1);
  }
LAB_00103c28:
  printk(&DAT_00105245,"hvdcp20_hal_enable_charger",param_2,param_3 & 1);
  return 0;
}

