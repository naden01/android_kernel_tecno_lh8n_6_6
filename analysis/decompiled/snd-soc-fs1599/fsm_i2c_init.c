// fsm_i2c_init  entry=001086c0

void fsm_i2c_init(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  i2c_register_driver(&__this_module,&fsm_i2c_driver);
  return;
}

