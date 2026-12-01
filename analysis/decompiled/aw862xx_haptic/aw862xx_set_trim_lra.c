// aw862xx_set_trim_lra  entry=00108bd0

void aw862xx_set_trim_lra(undefined8 param_1,undefined4 param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  haptic_nv_i2c_write_bits(param_1,0x5a,0xffffffc0,param_2);
  return;
}

