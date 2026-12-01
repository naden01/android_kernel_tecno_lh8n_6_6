// aw8624_vbat_mode_config  entry=00102fb4

void aw8624_vbat_mode_config(undefined8 param_1,char param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  haptic_nv_i2c_write_bits(param_1,0x66,0xffffffbf,(ulong)(param_2 == '\x01') << 6);
  return;
}

