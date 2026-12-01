// init_module  entry=00119a50

int init_module(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001142df,"tran_fp_init",0x933);
  iVar1 = __spi_register_driver(&__this_module,&tran_fp_driver);
  if (iVar1 < 0) {
    printk(&DAT_00116778,"tran_fp_init",0x937);
  }
  return iVar1;
}

