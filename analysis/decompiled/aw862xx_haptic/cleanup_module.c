// cleanup_module  entry=0011b5cc

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((boot_mode & 0xfffffffe) != 8) {
    i2c_del_driver(&aw_i2c_driver);
  }
  return;
}

