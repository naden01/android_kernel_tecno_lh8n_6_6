// tran_fp_irq_init  entry=00108940

void tran_fp_irq_init(void)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(g_tran_fp_datap + 0x200) != 0) &&
     (iVar1 = pinctrl_select_state
                        (*(long *)(g_tran_fp_datap + 0x200),*(undefined8 *)(g_tran_fp_datap + 0x208)
                        ), iVar1 != 0)) {
    printk(&DAT_00114208,"tran_fp_irq_init",0x4ae,iVar1);
  }
  pcVar2 = *(code **)(g_tran_fp_datap + 0x360);
  if (6 < ((ulong)(pcVar2 + -0x10ffd0) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x2b3a43e29242445,pcVar2);
  }
  (*pcVar2)();
  return;
}

