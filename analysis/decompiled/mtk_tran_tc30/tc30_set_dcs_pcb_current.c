// tc30_set_dcs_pcb_current  entry=00100908

undefined8 tc30_set_dcs_pcb_current(long param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  long lVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0xe0);
  if (tc30_set_dcs_pcb_current_is_first != '\x01') {
    tc30_set_dcs_pcb_current_dcs_chg1_curr_max = *(int *)(lVar3 + 0xf8);
    tc30_set_dcs_pcb_current_dcs_chg2_curr_max = *(int *)(lVar3 + 0xfc);
    tc30_set_dcs_pcb_current_is_first = '\x01';
  }
  iVar1 = tc30_set_dcs_pcb_current_dcs_chg1_curr_max;
  if (param_2 <= tc30_set_dcs_pcb_current_dcs_chg1_curr_max) {
    iVar1 = param_2;
  }
  iVar2 = tc30_set_dcs_pcb_current_dcs_chg2_curr_max;
  if (param_3 <= tc30_set_dcs_pcb_current_dcs_chg2_curr_max) {
    iVar2 = param_3;
  }
  *(int *)(lVar3 + 0xf8) = iVar1;
  *(int *)(lVar3 + 0xfc) = iVar2;
  printk(&DAT_00105903,"tc30_set_dcs_pcb_current");
  return 0;
}

