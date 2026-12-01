// hvdcp20_set_sc_pcb_current  entry=001008b4

undefined8 hvdcp20_set_sc_pcb_current(long param_1,undefined4 param_2)

{
  undefined8 *in_x18;
  long lVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0xe0);
  printk(&DAT_001064db,"hvdcp20_set_sc_pcb_current",*(undefined4 *)(lVar1 + 0xf0),param_2);
  *(undefined4 *)(lVar1 + 0xf0) = param_2;
  printk(&DAT_001064db,"hvdcp20_set_sc_pcb_current",param_2,param_2);
  return 0;
}

