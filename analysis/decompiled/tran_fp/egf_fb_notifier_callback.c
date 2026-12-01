// egf_fb_notifier_callback  entry=0010fccc

undefined8 egf_fb_notifier_callback(long param_1,long param_2,int *param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == 1) {
    if (*param_3 == 1) {
      printk(&DAT_0011590d,"egf_fb_notifier_callback",0x11c);
      mutex_lock(param_1 + -0x78);
      *(undefined4 *)(param_1 + 0x298) = 0;
    }
    else {
      if (*param_3 != 0) {
        return 0;
      }
      printk(&DAT_00112897,"egf_fb_notifier_callback",0x115);
      mutex_lock(param_1 + -0x78);
      *(undefined4 *)(param_1 + 0x298) = 1;
    }
    mutex_unlock(param_1 + -0x78);
  }
  return 0;
}

