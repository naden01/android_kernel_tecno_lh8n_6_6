// silfp_irq_handler  entry=0010eac4

undefined8 silfp_irq_handler(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(int *)(param_2 + 0x3a0) == 0) {
    pm_wakeup_ws_event(*(undefined8 *)(g_tran_fp_datap + 0x240),0x9c4,0);
    queue_work_on(0x20,*(undefined8 *)(param_2 + 0x2f8),param_2 + 0x2c8);
    complete(param_2 + 0x3a8);
  }
  return 1;
}

