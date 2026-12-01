// cleanup_module  entry=001036b8

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  i2c_del_driver(&rfc_ta_i2c_driver);
  return;
}

