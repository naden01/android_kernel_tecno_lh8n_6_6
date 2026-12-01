// aw36515_timer_func_ch1  entry=00100db8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw36515_timer_func_ch1(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  queue_work_on(0x20,_system_wq,&aw36515_work_ch1);
  return 0;
}

