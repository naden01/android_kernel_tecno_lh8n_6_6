// aw862xx_raminit  entry=00107498

void aw862xx_raminit(undefined8 param_1,ulong param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = 8;
  if ((param_2 & 1) == 0) {
    uVar1 = 0;
  }
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,uVar1);
  return;
}

