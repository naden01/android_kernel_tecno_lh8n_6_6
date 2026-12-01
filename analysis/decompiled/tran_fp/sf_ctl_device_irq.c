// sf_ctl_device_irq  entry=0010b328

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 sf_ctl_device_irq(undefined4 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  disable_irq_nosync();
  queue_work_on(0x20,_system_wq,g_tran_fp_datap + 0x2c8);
  pm_wakeup_ws_event(*(undefined8 *)(g_tran_fp_datap + 0x240),0x4e2,0);
  enable_irq(param_1);
  return 1;
}

