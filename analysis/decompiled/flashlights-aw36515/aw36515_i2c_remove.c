// aw36515_i2c_remove  entry=00100be4

undefined8 aw36515_i2c_remove(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  *(undefined8 *)(param_1 + 0xb0) = 0;
  kfree(*(undefined8 *)(param_1 + 0xb8));
  return 0;
}

