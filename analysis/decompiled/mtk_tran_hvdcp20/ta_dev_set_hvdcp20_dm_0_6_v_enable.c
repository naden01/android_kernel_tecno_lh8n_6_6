// ta_dev_set_hvdcp20_dm_0_6_v_enable  entry=00104404

undefined8 ta_dev_set_hvdcp20_dm_0_6_v_enable(long param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar2 = 0xffffffea;
  }
  else {
    lVar1 = (*(long **)(param_1 + 0x6c0))[2];
    if (lVar1 == 0) {
      lVar1 = **(long **)(param_1 + 0x6c0);
    }
    uVar2 = charger_dev_set_dm_0_6_v(lVar1);
  }
  return uVar2;
}

