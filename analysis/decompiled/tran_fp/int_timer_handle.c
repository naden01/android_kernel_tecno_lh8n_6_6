// int_timer_handle  entry=0010c4ec

void int_timer_handle(void)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = g_tran_fp_datap;
  printk(&DAT_001191bd,"int_timer_handle",0xbd);
  iVar1 = *(int *)(lVar2 + 0x474);
  if (iVar1 == 4) {
    if (*(int *)(lVar2 + 0x470) != 1) goto LAB_0010c5b8;
    input_event(*(undefined8 *)(lVar2 + 0x138),1,0xfe,0);
    input_event(*(undefined8 *)(lVar2 + 0x138),0,0,0);
    iVar1 = *(int *)(lVar2 + 0x474);
    *(undefined4 *)(lVar2 + 0x470) = 0;
  }
  if (iVar1 == 8) {
    *(undefined4 *)(lVar2 + 0x46c) = 0;
    lVar2 = g_tran_fp_datap;
    printk(&DAT_001191bd,"cdfinger_async_Report",0x49);
    kill_fasync(lVar2 + 0x460,0x1d,1);
    printk(&DAT_00118618,"cdfinger_async_Report",0x4b);
  }
LAB_0010c5b8:
  printk(&DAT_00118618,"int_timer_handle",200);
  return;
}

