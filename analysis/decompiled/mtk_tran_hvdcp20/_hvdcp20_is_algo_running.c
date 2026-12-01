// _hvdcp20_is_algo_running  entry=001027f4

bool _hvdcp20_is_algo_running(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (-1 < hvdcp20_dbg_level) {
    printk(&DAT_001064e7,"_hvdcp20_is_algo_running");
  }
  return *(int *)(*(long *)(param_1 + 0xe0) + 0x144) - 4U < 3;
}

