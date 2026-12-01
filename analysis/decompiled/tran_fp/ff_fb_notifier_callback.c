// ff_fb_notifier_callback  entry=0010ce14

undefined8 ff_fb_notifier_callback(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00118e32,"ff_fb_notifier_callback",0xfb);
  return 0;
}

