// init_module  entry=0011b4f4

int init_module(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0011728a,"haptic_nv",0xf7e,"aw_i2c_init","v1.7.0.1");
  boot_mode = tran_lra_get_boot_mode();
  if ((boot_mode & 0xfffffffe) == 8) {
    printk(&DAT_00117ca9,"haptic_nv",0xf82,"aw_i2c_init",boot_mode);
    iVar1 = 0;
  }
  else {
    iVar1 = i2c_register_driver(&__this_module,&aw_i2c_driver);
    if (iVar1 != 0) {
      printk(&DAT_00118fc2,"haptic_nv",0xf89,"aw_i2c_init");
    }
  }
  return iVar1;
}

