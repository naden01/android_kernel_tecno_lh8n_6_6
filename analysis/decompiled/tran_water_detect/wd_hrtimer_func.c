// wd_hrtimer_func  entry=00100d34

undefined8 wd_hrtimer_func(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  *(undefined4 *)(param_1 + -8) = 1;
  __wake_up(param_1 + -0x20,3,1,0);
  return 0;
}

