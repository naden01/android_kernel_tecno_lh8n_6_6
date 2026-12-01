// prop_ta_device_get_max_power_duration  entry=00100dd0

undefined8 prop_ta_device_get_max_power_duration(long param_1,undefined8 param_2)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x10) == 0) ||
     (pcVar2 = *(code **)(*(long *)(param_1 + 0x10) + 0xd0), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (10 < ((ulong)(pcVar2 + -0x101448) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0xc478b0730b0cab00,pcVar2);
    }
    uVar1 = (*pcVar2)(param_1,param_2);
  }
  return uVar1;
}

