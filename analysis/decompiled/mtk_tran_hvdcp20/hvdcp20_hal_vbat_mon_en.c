// hvdcp20_hal_vbat_mon_en  entry=00104068

undefined4 hvdcp20_hal_vbat_mon_en(long param_1,undefined8 param_2,uint param_3)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    uVar1 = charger_dev_enable_6pin_battery_charging(**(undefined8 **)(param_1 + 0x6c0),param_3 & 1)
    ;
    printk(&DAT_00105669,"hvdcp20_hal_vbat_mon_en",param_3 & 1,uVar1);
  }
  return uVar1;
}

