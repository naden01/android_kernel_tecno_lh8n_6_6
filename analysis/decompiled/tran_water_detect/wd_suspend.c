// wd_suspend  entry=00100ac8

undefined8 wd_suspend(long param_1)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x98);
  if (lVar1 == 0) {
    printk(&DAT_00101e04,"wd_suspend","wd_suspend");
  }
  else {
    printk(&DAT_001017f8,"wd_suspend","wd_suspend");
    mutex_lock(lVar1 + 0xc0);
    hrtimer_cancel(lVar1 + 0x68);
  }
  return 0;
}

