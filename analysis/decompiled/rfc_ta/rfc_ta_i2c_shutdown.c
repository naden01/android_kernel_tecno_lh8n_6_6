// rfc_ta_i2c_shutdown  entry=00100548

void rfc_ta_i2c_shutdown(long param_1)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0xb8);
  _dev_info(param_1 + 0x20,&DAT_00103292,"rfc_ta_i2c_shutdown");
  *(undefined4 *)(lVar1 + 0x1b8) = 1;
  return;
}

