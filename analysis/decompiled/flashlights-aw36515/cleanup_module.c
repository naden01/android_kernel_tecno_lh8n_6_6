// cleanup_module  entry=001032a4

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  platform_driver_unregister(&aw36515_platform_driver);
  return;
}

