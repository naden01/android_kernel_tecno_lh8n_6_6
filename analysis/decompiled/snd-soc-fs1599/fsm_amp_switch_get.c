// fsm_amp_switch_get  entry=001060b4

undefined8 fsm_amp_switch_get(undefined8 param_1,long param_2)

{
  undefined *puVar1;
  bool bVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  bVar2 = fsm_amp_switch != 0;
  *(long *)(param_2 + 0x48) = (long)fsm_amp_switch;
  puVar1 = &DAT_0010999a;
  if (bVar2) {
    puVar1 = &DAT_00109380;
  }
  printk(&DAT_0010a126,"fsm_amp_switch_get",puVar1);
  return 0;
}

