// fp_eint_func_ll  entry=0010f6e8

undefined8 fp_eint_func_ll(undefined8 param_1,long param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00112ef5,"fp_eint_func_ll",0x4f);
  uVar1 = _raw_spin_lock_irqsave(param_2 + 0x47c);
  if (*(int *)(param_2 + 0x4dc) == 1) {
    *(undefined4 *)(param_2 + 0x4d0) = 1;
    disable_irq_nosync(*(undefined4 *)(param_2 + 0x1f0));
    printk(&DAT_00117d74,"fp_eint_func_ll",0x55);
    *(undefined4 *)(param_2 + 0x4dc) = 0;
  }
  _raw_spin_unlock_irqrestore(param_2 + 0x47c,uVar1);
  __wake_up(param_2 + 0x248,1,1,0);
  pm_wakeup_dev_event(*(undefined8 *)(param_2 + 8),2000,0);
  return 1;
}

