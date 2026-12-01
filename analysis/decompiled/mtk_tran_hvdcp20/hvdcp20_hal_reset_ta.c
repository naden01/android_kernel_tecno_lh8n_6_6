// hvdcp20_hal_reset_ta  entry=00103ce8

ulong hvdcp20_hal_reset_ta(long param_1)

{
  ulong uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    uVar1 = charger_dev_reset_ta(**(undefined8 **)(param_1 + 0x6c0));
    if ((int)uVar1 != 0) {
      printk(&DAT_00106012,"hvdcp20_hal_reset_ta",uVar1 & 0xffffffff);
      uVar1 = 0xffffffff;
    }
  }
  return uVar1;
}

