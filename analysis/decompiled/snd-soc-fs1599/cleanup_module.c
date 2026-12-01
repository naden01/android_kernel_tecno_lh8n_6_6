// cleanup_module  entry=0010a7fc

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  i2c_del_driver(&fsm_i2c_driver);
  return;
}

