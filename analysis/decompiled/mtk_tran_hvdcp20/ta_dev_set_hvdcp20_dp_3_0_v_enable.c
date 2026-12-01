// ta_dev_set_hvdcp20_dp_3_0_v_enable  entry=001043c4

undefined8 ta_dev_set_hvdcp20_dp_3_0_v_enable(long param_1,uint param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  uVar1 = charger_dev_set_dp_3_0_v(**(undefined8 **)(param_1 + 0x6c0),param_2 & 1);
  return uVar1;
}

