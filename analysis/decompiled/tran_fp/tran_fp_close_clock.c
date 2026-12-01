// tran_fp_close_clock  entry=00109b74

undefined8 tran_fp_close_clock(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (close_clk_count == '\x01') {
    mt_spi_disable_master_clk(*(undefined8 *)(param_1 + 8));
    printk(&DAT_001123db,"tran_fp_close_clock",0x2b6);
    close_clk_count = '\0';
    open_clk_count = 0;
  }
  return 0;
}

