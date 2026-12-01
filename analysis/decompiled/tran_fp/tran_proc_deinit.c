// tran_proc_deinit  entry=001092c8

void tran_proc_deinit(long param_1)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar1 = *(code **)(param_1 + 0x370);
  if (0xd < ((ulong)(pcVar1 + -0x10ff00) >> 3 | (long)pcVar1 << 0x3d)) {
    __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar1);
  }
  (*pcVar1)(param_1);
  return;
}

