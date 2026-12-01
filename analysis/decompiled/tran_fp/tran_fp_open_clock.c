// tran_fp_open_clock  entry=00109b08

undefined8 tran_fp_open_clock(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((open_clk_count & 1) == 0) {
    mt_spi_enable_master_clk(*(undefined8 *)(param_1 + 8));
    printk(&DAT_001123db,"tran_fp_open_clock",0x2a7);
    open_clk_count = 1;
    close_clk_count = 1;
  }
  return 0;
}

