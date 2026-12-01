// mtk_plat_deinit  entry=00105a9c

undefined8 mtk_plat_deinit(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","mtk_plat_deinit",0x130);
  iVar1 = mtk_disp_notifier_unregister(param_1 + 0x228);
  if (iVar1 != 0) {
    printk(&DAT_001087d8,"mtk_unregister_dsp_notify",0x83);
  }
  printk("[tran_touch]----------%s: Exit(%d)----------\n","mtk_plat_deinit",0x13a);
  return 0;
}

