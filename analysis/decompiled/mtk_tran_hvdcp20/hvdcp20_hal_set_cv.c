// hvdcp20_hal_set_cv  entry=001040d4

undefined8 hvdcp20_hal_set_cv(long param_1,int param_2,undefined4 param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    return 0xffffffea;
  }
  if (param_2 == 1) {
    lVar1 = (*(long **)(param_1 + 0x6c0))[1];
    if (lVar1 == 0) {
      return 0;
    }
  }
  else {
    if (param_2 != 0) {
      return 0;
    }
    lVar1 = **(long **)(param_1 + 0x6c0);
    if (lVar1 == 0) {
      return 0;
    }
  }
  charger_dev_set_constant_voltage(lVar1,param_3);
  return 0;
}

