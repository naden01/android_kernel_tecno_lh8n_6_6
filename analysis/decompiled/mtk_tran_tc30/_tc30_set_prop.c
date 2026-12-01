// _tc30_set_prop  entry=001007f8

undefined8 _tc30_set_prop(long param_1,int param_2,int param_3)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00105903,"_tc30_set_prop",param_2,param_3);
  if (param_2 == 3) {
    *(bool *)(*(long *)(param_1 + 0xe0) + 0x140) = param_3 != 0;
  }
  else if (param_2 == 2) {
    *(int *)(*(long *)(param_1 + 0xe0) + 0xcc) = param_3;
  }
  else if (param_2 == 1) {
    tc30_dbg_level = param_3;
  }
  return 0;
}

