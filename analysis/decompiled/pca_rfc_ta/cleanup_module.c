// cleanup_module  entry=00101a58

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  platform_driver_unregister(&pca_rfc_platdrv);
  return;
}

