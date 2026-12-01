// clk_enable_set  entry=0010ceb0

undefined8 clk_enable_set(undefined8 param_1,undefined8 param_2,char *param_3)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  printk(&DAT_00112816,"clk_enable_set",0x85,*param_3);
  if (*(long *)(lVar1 + 8) == 0) {
    printk(&DAT_00117d05,"clk_enable_set",0x93);
    uVar2 = 0;
  }
  else {
    if (*param_3 == '1') {
      mt_spi_enable_master_clk();
    }
    printk(&DAT_0011283e,"clk_enable_set",0x8b);
    if (*param_3 == '0') {
      mt_spi_disable_master_clk(*(undefined8 *)(lVar1 + 8));
    }
    printk(&DAT_00117933,"clk_enable_set",0x8f);
    uVar2 = 1;
  }
  return uVar2;
}

