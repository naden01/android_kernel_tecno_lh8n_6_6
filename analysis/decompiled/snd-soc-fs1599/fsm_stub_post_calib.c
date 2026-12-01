// fsm_stub_post_calib  entry=00104104

undefined8 fsm_stub_post_calib(long param_1)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar1 = 0xffffffea;
  }
  else {
    pcVar2 = *(code **)(param_1 + 0x270);
    if (pcVar2 == (code *)0x0) {
      printk(&DAT_00109ab3,"fsm_stub_post_calib",*(undefined1 *)(param_1 + 0x2c9));
      uVar1 = 0;
    }
    else {
      if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
      }
      uVar1 = (*pcVar2)(param_1);
    }
  }
  return uVar1;
}

