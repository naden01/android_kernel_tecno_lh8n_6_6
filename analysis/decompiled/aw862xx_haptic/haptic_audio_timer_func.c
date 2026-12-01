// haptic_audio_timer_func  entry=0010df90

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 haptic_audio_timer_func(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = *(int *)(param_1 + -0x34);
  queue_work_on(0x20,_system_wq,param_1 + 0x58);
  hrtimer_start_range_ns
            (param_1,(long)((iVar1 % 1000000) * 1000) + (long)(iVar1 / 1000000) * 1000000000,0,1);
  return 0;
}

