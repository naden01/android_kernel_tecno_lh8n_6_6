// cdf_fb_notifier_callback  entry=0010c964

undefined8 cdf_fb_notifier_callback(long param_1,long param_2,int *param_3)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == 1) {
    if (*param_3 == 1) {
      printk(&DAT_0011590d,"cdf_fb_notifier_callback",0x136);
      mutex_lock(param_1 + -0x78);
      iVar1 = *(int *)(param_1 + 0x29c);
      *(undefined4 *)(param_1 + 0x298) = 0;
    }
    else {
      if (*param_3 != 0) {
        return 0;
      }
      printk(&DAT_00112897,"cdf_fb_notifier_callback",0x12a);
      mutex_lock(param_1 + -0x78);
      iVar1 = *(int *)(param_1 + 0x29c);
      *(undefined4 *)(param_1 + 0x298) = 1;
    }
    if (iVar1 == 0) {
      *(undefined4 *)(param_1 + 0x250) = 1;
      __wake_up(param_1 + 0x88,1,1,0);
      lVar2 = g_tran_fp_datap;
      printk(&DAT_001191bd,"cdfinger_async_Report",0x49);
      kill_fasync(lVar2 + 0x460,0x1d,1);
      printk(&DAT_00118618,"cdfinger_async_Report",0x4b);
    }
    mutex_unlock(param_1 + -0x78);
  }
  return 0;
}

