// prop_ta_device_set_output_control  entry=00100520

undefined8 prop_ta_device_set_output_control(long param_1,ulong param_2)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x10) == 0) ||
     (pcVar2 = *(code **)(*(long *)(param_1 + 0x10) + 0x68), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (4 < ((ulong)(pcVar2 + -0x101410) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0xd341b14eeb2b3622,pcVar2);
      param_2 = param_2 & 0xffffffff;
    }
    uVar1 = (*pcVar2)(param_1,param_2);
  }
  return uVar1;
}

