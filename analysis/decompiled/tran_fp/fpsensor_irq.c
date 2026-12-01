// fpsensor_irq  entry=0010bb4c

undefined8 fpsensor_irq(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DataMemoryBarrier(2,1);
  pm_wakeup_ws_event(*(undefined8 *)(param_2 + 0x240),0xfa,0);
  *(undefined4 *)(g_tran_fp_datap + 0x238) = 1;
  __wake_up(param_2 + 0x248,1,1,0);
  return 1;
}

