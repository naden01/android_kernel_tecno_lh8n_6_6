// ff_ctl_device_irq  entry=0010e19c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 ff_ctl_device_irq(int param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  disable_irq_nosync();
  queue_work_on(0x20,*(undefined8 *)(param_2 + 0x2f8),&ff_core_work);
  if (*(int *)(param_2 + 0x1f0) == param_1) {
    if ((*ff_g_config == '\0') || (*(long *)(param_2 + 0x460) == 0)) {
      queue_work_on(0x20,_system_wq,param_2 + 0x2c8);
    }
    else {
      kill_fasync(param_2 + 0x460,0x1d,1);
    }
  }
  enable_irq(param_1);
  return 1;
}

