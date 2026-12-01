// cleanup_module  entry=00109dec

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tpd_device_exit",0x272);
  platform_driver_unregister(&tpd_driver);
  printk("[tran_touch]----------%s: Exit(%d)----------\n","tpd_device_exit",0x274);
  return;
}

