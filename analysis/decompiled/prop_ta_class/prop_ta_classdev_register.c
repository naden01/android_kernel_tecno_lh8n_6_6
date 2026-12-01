// prop_ta_classdev_register  entry=001011b8

undefined4 prop_ta_classdev_register(undefined8 param_1,undefined8 *param_2)

{
  undefined4 uVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar2 = device_create_with_groups
                    (prop_ta_class,param_1,0,param_2,param_2[3],&DAT_00101708,*param_2);
  param_2[1] = uVar2;
  uVar1 = (undefined4)uVar2;
  if (uVar2 < 0xfffffffffffff001) {
    uVar1 = 0;
  }
  return uVar1;
}

