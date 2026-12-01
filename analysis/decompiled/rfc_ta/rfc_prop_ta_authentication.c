// rfc_prop_ta_authentication  entry=00101b48

undefined8 rfc_prop_ta_authentication(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  _dev_info(*(undefined8 *)(param_1 + -0x10),&DAT_00103292,"rfc_prop_ta_authentication");
  return 0;
}

