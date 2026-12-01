// fsm_irq_hander  entry=001079a0

undefined8 fsm_irq_hander(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  queue_delayed_work_on(0x20,*(undefined8 *)(param_2 + 0x18),param_2 + 0x130,0);
  return 1;
}

