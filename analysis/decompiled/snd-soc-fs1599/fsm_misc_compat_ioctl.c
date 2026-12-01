// fsm_misc_compat_ioctl  entry=00106c18

void fsm_misc_compat_ioctl(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  iVar1 = (int)param_2;
  if (iVar1 < -0x3ffb83f5) {
    if (iVar1 == -0x7ffb83f7) {
      param_2 = 0x80087c09;
    }
    else if (iVar1 == -0x7ffb83f4) {
      param_2 = 0x80087c0c;
    }
  }
  else if (iVar1 == -0x3ffb83f5) {
    param_2 = 0xc0087c0b;
  }
  else if (iVar1 == 0x40047c0d) {
    param_2 = 0x40087c0d;
  }
  *in_x18 = unaff_x30;
  fsm_misc_ioctl(param_1,param_2,param_3);
  return;
}

