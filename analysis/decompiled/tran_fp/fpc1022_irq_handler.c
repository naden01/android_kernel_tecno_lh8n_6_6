// fpc1022_irq_handler  entry=0010cdc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 fpc1022_irq_handler(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DataMemoryBarrier(2,1);
  pm_wakeup_ws_event(*(undefined8 *)(param_2 + 0x240),500,0);
  queue_work_on(0x20,_system_wq,g_tran_fp_datap + 0x2c8);
  return 1;
}

