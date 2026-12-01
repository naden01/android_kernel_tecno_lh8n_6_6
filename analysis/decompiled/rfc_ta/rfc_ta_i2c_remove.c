// rfc_ta_i2c_remove  entry=0010050c

undefined8 rfc_ta_i2c_remove(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  _dev_info(param_1 + 0x20,&DAT_00103292,"rfc_ta_i2c_remove");
  return 0;
}

