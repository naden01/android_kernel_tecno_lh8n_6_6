// fsm_stub_wait_test  entry=001042d8

undefined8 fsm_stub_wait_test(long param_1)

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
    if (((DAT_00108be0 >> 6 & 1) == 0) ||
       (pcVar2 = *(code **)(param_1 + 600), pcVar2 == (code *)0x0)) {
      uVar1 = 0;
    }
    else {
      if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
      }
      uVar1 = (*pcVar2)(param_1);
    }
    if (((DAT_00108be0 >> 0x12 & 1) != 0) &&
       (pcVar2 = *(code **)(param_1 + 0x280), pcVar2 != (code *)0x0)) {
      if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
      }
      uVar1 = (*pcVar2)(param_1);
    }
  }
  return uVar1;
}

