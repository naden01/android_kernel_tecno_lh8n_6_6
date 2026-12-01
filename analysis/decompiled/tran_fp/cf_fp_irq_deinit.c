// cf_fp_irq_deinit  entry=0010bbc4

int cf_fp_irq_deinit(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  free_irq(*(undefined4 *)(g_tran_fp_datap + 0x1f0));
  iVar1 = irq_set_irq_wake(*(undefined4 *)(g_tran_fp_datap + 0x1f0),0);
  if (iVar1 < 0) {
    printk(&DAT_00115429,"cf_fp_irq_deinit",100,iVar1);
  }
  return iVar1;
}

