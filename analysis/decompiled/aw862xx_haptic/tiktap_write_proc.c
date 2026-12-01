// tiktap_write_proc  entry=001141b0

long tiktap_write_proc(undefined8 param_1,undefined8 param_2,long param_3)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_3 == 1) {
    uVar1 = 0xff09;
  }
  else {
    if (param_3 != 2) {
      return param_3;
    }
    uVar1 = 0xff0b;
  }
  tiktap_unlocked_ioctl(param_1,uVar1,0);
  return param_3;
}

