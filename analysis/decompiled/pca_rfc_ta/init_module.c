// init_module  entry=00101a24

void init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __platform_driver_register(&pca_rfc_platdrv,&__this_module);
  return;
}

