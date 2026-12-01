// _tc30_is_algo_running  entry=001027b8

bool _tc30_is_algo_running(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (-1 < tc30_dbg_level) {
    printk(&DAT_0010611d,"_tc30_is_algo_running");
  }
  return *(int *)(*(long *)(param_1 + 0xe0) + 0x144) - 4U < 3;
}

