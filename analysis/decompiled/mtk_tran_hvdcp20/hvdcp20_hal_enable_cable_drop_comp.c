// hvdcp20_hal_enable_cable_drop_comp  entry=00104028

undefined8 hvdcp20_hal_enable_cable_drop_comp(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  uVar1 = charger_dev_enable_cable_drop_comp(**(undefined8 **)(param_1 + 0x6c0),0);
  return uVar1;
}

