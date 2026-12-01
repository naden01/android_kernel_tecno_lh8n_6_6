// init_module  entry=00102424

void init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __platform_driver_register(&water_detect_platdrv,&__this_module);
  return;
}

