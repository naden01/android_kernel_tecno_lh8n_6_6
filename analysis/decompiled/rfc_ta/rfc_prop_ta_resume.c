// rfc_prop_ta_resume  entry=00101720

undefined8 rfc_prop_ta_resume(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  _dev_info(*(undefined8 *)(param_1 + -0x10),&DAT_00103292,"rfc_prop_ta_resume");
  return 0;
}

