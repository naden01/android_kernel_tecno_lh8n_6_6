// fsm_set_monitor  entry=00108624

undefined8 fsm_set_monitor(long param_1,ulong param_2)

{
  ulong *puVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (*(long *)(param_1 + 0x18) == 0)) {
    return 0xffffffea;
  }
  if ((DAT_00108be0._1_1_ >> 4 & 1) != 0) {
    if ((*(byte *)(param_1 + 0x2e6) >> 1 & 1) == 0) {
      puVar1 = (ulong *)(param_1 + 0xa8);
      if ((param_2 & 1) == 0) {
        if ((*puVar1 & 1) != 0) {
          cancel_delayed_work_sync(puVar1);
        }
      }
      else {
        queue_delayed_work_on(0x20,*(long *)(param_1 + 0x18),puVar1,0x4e2);
      }
    }
    else {
      if (*(int *)(param_1 + 0x1e8) < 1) {
        return 0xffffffea;
      }
      if ((param_2 & 1) == 0) {
        disable_irq();
      }
      else {
        enable_irq();
      }
    }
  }
  return 0;
}

