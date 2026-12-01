// tran_fp_platform_probe  entry=00101550

undefined8 tran_fp_platform_probe(undefined8 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001128c7,"tran_fp_platform_probe",0x79b);
  *(undefined8 *)(g_tran_fp_datap + 0x10) = param_1;
  return 0;
}

