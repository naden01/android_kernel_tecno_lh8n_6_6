// cleanup_module  entry=00103e00

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  platform_driver_unregister(&tran_auto_test_driver);
  return;
}

