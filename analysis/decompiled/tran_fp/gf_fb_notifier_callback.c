// gf_fb_notifier_callback  entry=0010a1c8

undefined8 gf_fb_notifier_callback(long param_1,long param_2,int *param_3)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001185ee,"gf_fb_notifier_callback",0xef,"gf_fb_notifier_callback",0xef);
  if (param_2 != 1) {
    return 0;
  }
  printk(&DAT_00113d56,"gf_fb_notifier_callback",0xf8,*param_3);
  if (*param_3 == 1) {
    printk(&DAT_00113974,"gf_fb_notifier_callback",0x100);
    uVar1 = 2;
  }
  else {
    if (*param_3 != 0) {
      printk(&DAT_001175fe,"gf_fb_notifier_callback",0x111);
      goto LAB_0010a2c0;
    }
    printk(&DAT_001127db,"gf_fb_notifier_callback",0xfb);
    uVar1 = 3;
  }
  tran_netlink_send(param_1 + -0x1c0,uVar1);
LAB_0010a2c0:
  printk(&DAT_00111ec9,"gf_fb_notifier_callback",0x114,"gf_fb_notifier_callback",0x114);
  return 0;
}

