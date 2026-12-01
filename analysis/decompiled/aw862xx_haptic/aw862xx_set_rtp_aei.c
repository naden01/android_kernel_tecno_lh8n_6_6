// aw862xx_set_rtp_aei  entry=00108c00

void aw862xx_set_rtp_aei(undefined8 param_1,ulong param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = 0;
  if ((param_2 & 1) == 0) {
    uVar1 = 0x10;
  }
  haptic_nv_i2c_write_bits(param_1,3,0xffffffef,uVar1);
  return;
}

