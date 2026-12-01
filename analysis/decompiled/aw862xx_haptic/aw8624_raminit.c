// aw8624_raminit  entry=001028c0

void aw8624_raminit(undefined8 param_1,ulong param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = 0x20;
  if ((param_2 & 1) == 0) {
    uVar1 = 0;
  }
  haptic_nv_i2c_write_bits(param_1,4,0xffffffdf,uVar1);
  return;
}

