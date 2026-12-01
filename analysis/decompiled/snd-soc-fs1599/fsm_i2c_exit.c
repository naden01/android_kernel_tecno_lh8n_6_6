// fsm_i2c_exit  entry=001087c4

void fsm_i2c_exit(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  i2c_del_driver(&fsm_i2c_driver);
  return;
}

