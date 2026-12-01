// cdf_fp_irq_init  entry=0010c5e4

int cdf_fp_irq_init(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00115c44,"cdf_fp_irq_init",0xde,*(undefined4 *)(g_tran_fp_datap + 0x1f0));
  iVar1 = request_threaded_irq
                    (*(undefined4 *)(g_tran_fp_datap + 0x1f0),cdfinger_interrupt_handler_cfi_jt,0,
                     0x2001,"cdfinger-irq");
  if (iVar1 == 0) {
    g_tran_fp_req_irq_times = 1;
    iVar1 = irq_set_irq_wake(*(undefined4 *)(g_tran_fp_datap + 0x1f0),1);
    if (iVar1 < 0) {
      printk(&DAT_00114ff0,"cdf_fp_irq_init",0xe7,iVar1);
      if ((*(int *)(g_tran_fp_datap + 0x1f0) != 0) && (g_tran_fp_req_irq_times == 1)) {
        free_irq();
        g_tran_fp_req_irq_times = 0;
      }
    }
  }
  else {
    printk(&DAT_00116b45,"cdf_fp_irq_init",0xe0,iVar1);
  }
  return iVar1;
}

