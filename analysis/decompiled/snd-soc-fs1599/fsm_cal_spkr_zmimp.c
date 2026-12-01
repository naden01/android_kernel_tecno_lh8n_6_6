// fsm_cal_spkr_zmimp  entry=00103b60

uint fsm_cal_spkr_zmimp(long param_1,ushort param_2)

{
  uint uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 != 0) {
    if (*(int *)(param_1 + 0x2b8) == 0) {
      printk(&DAT_0010a001,"fsm_cal_spkr_zmimp",*(undefined1 *)(param_1 + 0x2c9));
      return 0;
    }
    if (param_2 != 0) {
      uVar1 = 0;
      if (param_2 != 0) {
        uVar1 = (*(int *)(param_1 + 0x2b8) * (uint)*(byte *)(param_1 + 0x2e0) * 0x400) /
                (uint)param_2;
      }
      return uVar1;
    }
  }
  return 0xffff;
}

