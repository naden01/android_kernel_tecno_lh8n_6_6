// init_module  entry=00103244

int init_module(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = __platform_driver_register(&aw36515_platform_driver,&__this_module);
  if (iVar1 != 0) {
    printk(&DAT_001025f7,"flashlight_aw36515_init");
  }
  return iVar1;
}

