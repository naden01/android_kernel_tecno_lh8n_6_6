// rfc_ta_i2c_set8  entry=001025cc

void rfc_ta_i2c_set8(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  rfc_ta_i2c_update8();
  return;
}

