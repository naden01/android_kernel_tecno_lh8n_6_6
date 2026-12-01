// fsm_amp_select_get  entry=00106190

undefined8 fsm_amp_select_get(undefined8 param_1,long param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = fsm_amp_select;
  printk(&DAT_00109a78,"fsm_amp_select_get",fsm_amp_select);
  *(long *)(param_2 + 0x48) = (long)iVar1;
  return 0;
}

