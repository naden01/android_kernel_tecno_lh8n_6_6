// fsm_amp_select_put  entry=001061f0

undefined8 fsm_amp_select_put(undefined8 param_1,long param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(undefined4 *)(param_2 + 0x48);
  printk(&DAT_00109a78,"fsm_amp_select_put",uVar1);
  fsm_amp_select = uVar1;
  fsm_set_sel_mask(uVar1);
  return 0;
}

