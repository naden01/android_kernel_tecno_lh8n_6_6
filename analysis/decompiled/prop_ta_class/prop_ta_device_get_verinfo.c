// prop_ta_device_get_verinfo  entry=001006d0

undefined8 prop_ta_device_get_verinfo(long param_1,undefined8 param_2,ulong param_3)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(undefined8 **)(param_1 + 0x10) == (undefined8 *)0x0) ||
     (pcVar2 = (code *)**(undefined8 **)(param_1 + 0x10), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (3 < ((ulong)(pcVar2 + -0x1014a0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1ccdb45fe5a334b9,pcVar2);
      param_3 = param_3 & 0xffffffff;
    }
    uVar1 = (*pcVar2)(param_1,param_2,param_3);
  }
  return uVar1;
}

