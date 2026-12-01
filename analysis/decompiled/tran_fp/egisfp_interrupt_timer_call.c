// egisfp_interrupt_timer_call  entry=0010f7b0

void egisfp_interrupt_timer_call(long param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001186b5,"egisfp_interrupt_timer_call",100,*(undefined4 *)(param_1 + -8));
  if (*(int *)(param_1 + -8) < *(int *)(param_1 + 0x40)) {
    puVar1 = &DAT_001150a8;
    uVar2 = 0x6d;
  }
  else {
    *(undefined4 *)(param_1 + 0x38) = 1;
    puVar1 = &DAT_00116718;
    uVar2 = 0x69;
  }
  printk(puVar1,"egisfp_interrupt_timer_call",uVar2);
  *(undefined4 *)(param_1 + -8) = 0;
  __wake_up(param_1 + -0x250,1,1,0);
  return;
}

