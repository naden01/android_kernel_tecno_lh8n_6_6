// init_module  entry=00103dcc

void init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __platform_driver_register(&tran_auto_test_driver,&__this_module);
  return;
}

