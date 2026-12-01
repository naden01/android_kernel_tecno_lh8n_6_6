// cf_fb_notifier_callback  entry=0010bc38

undefined8 cf_fb_notifier_callback(undefined8 param_1,ulong param_2,int *param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  printk(&DAT_00115c12,"cf_fb_notifier_callback",0xa6,param_2 & 0xffffffff);
  if (param_2 == 1) {
    printk(&DAT_00113d56,"cf_fb_notifier_callback",0xab,param_3);
    if (*param_3 == 1) {
      printk(&DAT_00114fc6,"cf_fb_notifier_callback",0xb9);
      sprintf(&cf_fb_notifier_callback_screen_status,"SCREEN_STATUS=%s","OFF");
      *(undefined1 *)(lVar1 + 0x264) = 0;
    }
    else if (*param_3 == 0) {
      printk(&DAT_00117cdc,"cf_fb_notifier_callback",0xaf);
      sprintf(&cf_fb_notifier_callback_screen_status,"SCREEN_STATUS=%s","ON");
      *(undefined1 *)(lVar1 + 0x264) = 1;
      if (*(int *)(lVar1 + 0x268) != 0) {
        *(undefined4 *)(lVar1 + 0x238) = 2;
        __wake_up(lVar1 + 0x248,1,1,0);
      }
    }
    else {
      printk(&DAT_001148c9,"cf_fb_notifier_callback",0xbf);
    }
    printk(&DAT_00119197,"cf_fb_notifier_callback",0xc3,&cf_fb_notifier_callback_screen_status);
  }
  return 0;
}

