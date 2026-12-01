// ta_dev_set_hvdcp20_et_dm_dp_dm_recover  entry=00104484

undefined8 ta_dev_set_hvdcp20_et_dm_dp_dm_recover(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 *puVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    puVar2 = *(undefined8 **)(param_1 + 0x6c0);
    if (puVar2[2] == 0) {
      uVar1 = charger_dev_set_dm_dp_dm_recover(*puVar2);
    }
    else {
      charger_dev_set_dm_dp_dm_recover();
      uVar1 = charger_dev_set_dp_3_0_v(*puVar2,0);
    }
  }
  return uVar1;
}

