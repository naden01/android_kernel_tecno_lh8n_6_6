// brightness_set  entry=0010d1a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void brightness_set(long param_1,undefined4 param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0xb0f,"brightness_set");
  if (*(char *)(param_1 + -0xaf) == '\0') {
    printk(&DAT_001177d2,"haptic_nv",0xb11,"brightness_set");
  }
  else {
    *(undefined4 *)(param_1 + -0x6c) = param_2;
    mutex_lock(param_1 + 0x210);
    *(undefined1 *)(param_1 + -0xa4) = 1;
    *(undefined4 *)(param_1 + -0x80) = *(undefined4 *)(param_1 + -0x6c);
    mutex_unlock(param_1 + 0x210);
    queue_work_on(0x20,_system_wq,param_1 + 0x668);
  }
  return;
}

