// init_module  entry=0010a798

int init_module(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = i2c_register_driver(&__this_module,&fsm_i2c_driver);
  if (iVar1 != 0) {
    printk(&DAT_00109520,"fsm_mod_init",iVar1);
  }
  return iVar1;
}

