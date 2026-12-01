// prop_ta_device_get_by_name  entry=00101010

undefined8 prop_ta_device_get_by_name(undefined8 param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = class_find_device(prop_ta_class,0,param_1,prop_ta_match_device_by_name_cfi_jt);
  uVar2 = 0;
  if (lVar1 != 0) {
    uVar2 = *(undefined8 *)(lVar1 + 0x98);
  }
  return uVar2;
}

