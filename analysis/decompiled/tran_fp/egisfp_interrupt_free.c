// egisfp_interrupt_free  entry=0010fb38

undefined8 egisfp_interrupt_free(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00112874,"egisfp_interrupt_free",0xbb);
  uVar1 = _raw_spin_lock_irqsave(param_1 + 0x47c);
  *(undefined4 *)(param_1 + 0x4d0) = 0;
  if (*(int *)(param_1 + 0x4dc) == 1) {
    printk(&DAT_001181d9,"egisfp_interrupt_free",0xc0);
    disable_irq_nosync(*(undefined4 *)(param_1 + 0x1f0));
    del_timer_sync(param_1 + 0x498);
    *(undefined4 *)(param_1 + 0x4dc) = 0;
  }
  _raw_spin_unlock_irqrestore(param_1 + 0x47c,uVar1);
  return 0;
}

