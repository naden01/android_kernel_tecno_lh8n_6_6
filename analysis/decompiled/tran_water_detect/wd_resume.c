// wd_resume  entry=00100b40

undefined8 wd_resume(long param_1)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x98);
  if (lVar1 == 0) {
    printk(&DAT_00101e04,"wd_resume","wd_resume");
  }
  else {
    printk(&DAT_001017f8,"wd_resume","wd_resume");
    mutex_unlock(lVar1 + 0xc0);
    if (((*(int *)(lVar1 + 0xf0) != 0) && (*(char *)(lVar1 + 0xf4) == '\0')) &&
       (*(char *)(lVar1 + 0x38) == '\0')) {
      hrtimer_start_range_ns(lVar1 + 0x68,0,0,1);
    }
  }
  return 0;
}

