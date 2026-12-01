// init_module  entry=00106334

void init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __platform_driver_register(&tc30_driver,&__this_module);
  return;
}

