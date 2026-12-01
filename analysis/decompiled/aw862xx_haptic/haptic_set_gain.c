// haptic_set_gain  entry=0010efc0

void haptic_set_gain(long param_1,uint param_2)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x2d8);
  printk(&DAT_0011731e,"haptic_nv",0xe59,"haptic_set_gain",param_2 & 0xffff);
  *(uint *)(lVar1 + 0x5c) = param_2 & 0xffff;
  queue_work_on(0x20,*(undefined8 *)(lVar1 + 0x898),lVar1 + 0x748);
  return;
}

