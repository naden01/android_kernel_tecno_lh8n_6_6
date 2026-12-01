// rfc_ta_i2c_resume  entry=001005e0

undefined8 rfc_ta_i2c_resume(long param_1)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x98);
  _dev_info(param_1,&DAT_00103292,"rfc_ta_i2c_resume");
  mutex_unlock(lVar1 + 0x60);
  return 0;
}

