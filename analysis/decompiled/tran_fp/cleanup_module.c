// cleanup_module  entry=00119b30

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001142df,"tran_fp_exit",0x940);
  if (g_fp_name_flg == 7) {
    platform_driver_unregister(&tran_fp_platform_driver);
  }
  driver_unregister(&PTR_s_tran_fp_00110d40);
  return;
}

