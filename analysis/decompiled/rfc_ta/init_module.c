// init_module  entry=00103684

void init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  i2c_register_driver(&__this_module,&rfc_ta_i2c_driver);
  return;
}

