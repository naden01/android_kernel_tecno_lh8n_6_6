// ff_fp_irq_init  entry=0010cca4

int ff_fp_irq_init(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00115c44,"ff_fp_irq_init",0xdb,*(undefined4 *)(g_tran_fp_datap + 0x1f0));
  iVar1 = devm_request_threaded_irq
                    (*(long *)(g_tran_fp_datap + 0x10) + 0x10,
                     *(undefined4 *)(g_tran_fp_datap + 0x1f0),fpc1022_irq_handler_cfi_jt,0,0x6001,
                     "fpc_irq");
  if (iVar1 == 0) {
    g_tran_fp_req_irq_times = 1;
    iVar1 = irq_set_irq_wake(*(undefined4 *)(g_tran_fp_datap + 0x1f0),1);
    if (iVar1 < 0) {
      printk(&DAT_00114ff0,"ff_fp_irq_init",0xe4,iVar1);
      if ((*(int *)(g_tran_fp_datap + 0x1f0) != 0) && (g_tran_fp_req_irq_times == 1)) {
        devm_free_irq(*(long *)(g_tran_fp_datap + 0x10) + 0x10);
        g_tran_fp_req_irq_times = 0;
      }
    }
  }
  else {
    printk(&DAT_00116b45,"ff_fp_irq_init",0xdd,iVar1);
  }
  return iVar1;
}

