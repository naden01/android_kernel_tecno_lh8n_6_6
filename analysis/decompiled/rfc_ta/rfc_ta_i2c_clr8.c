// rfc_ta_i2c_clr8  entry=001025f4

void rfc_ta_i2c_clr8(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  rfc_ta_i2c_update8(param_1,param_2,0,param_3);
  return;
}

