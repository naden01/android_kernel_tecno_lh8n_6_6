// vibrator_timer_func  entry=0010d25c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 vibrator_timer_func(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00117f6f,"haptic_nv",0xa3d,"vibrator_timer_func");
  *(undefined4 *)(param_1 + -0x2c8) = 0;
  queue_work_on(0x20,_system_wq,param_1 + 0x420);
  return 0;
}

