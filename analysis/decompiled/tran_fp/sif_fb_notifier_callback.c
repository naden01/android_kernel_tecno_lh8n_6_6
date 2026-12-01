// sif_fb_notifier_callback  entry=0010ed90

undefined8 sif_fb_notifier_callback(long param_1,long param_2,int *param_3)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 == 1) {
    printk(&DAT_001189c0,"sif_fb_notifier_callback",0x107,"sif_fb_notifier_callback",param_3);
    if (*param_3 == 1) {
      printk(&DAT_00118657,"sif_fb_notifier_callback",0x111,"sif_fb_notifier_callback");
      *(undefined4 *)(param_1 + 0x230) = 1;
      uVar1 = 2;
    }
    else {
      if (*param_3 != 2) {
        printk(&DAT_001189f3,"sif_fb_notifier_callback",0x117,"sif_fb_notifier_callback");
        return 0;
      }
      printk(&DAT_00119288,"sif_fb_notifier_callback",0x10b,"sif_fb_notifier_callback");
      uVar1 = 3;
      *(undefined4 *)(param_1 + 0x230) = 0;
    }
    tran_netlink_send(param_1 + -0x1c0,uVar1);
  }
  return 0;
}

