// rfc_prop_ta_set_current  entry=00101688

void rfc_prop_ta_set_current(long param_1,int param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  _dev_info(*(undefined8 *)(param_1 + -0x10),"%s %d\n","rfc_prop_ta_set_current",param_2);
  rfc_ta_i2c_update32((undefined8 *)(param_1 + -0x10),param_2 << 0x10,0xffff0000);
  return;
}

