// proximity_init  entry=00105f10

void proximity_init(long param_1)

{
  *(code **)(*(long *)(param_1 + 0x278) + 0x20) = mtk_report_proximity_event_cfi_jt;
  g_ps_data = param_1 + 0x14;
  *(code **)(*(long *)(param_1 + 0x278) + 0x18) = __typeid__ZTSFiPjE_global_addr;
  *(undefined4 *)(param_1 + 0x14) = 2000;
  *(undefined4 *)(param_1 + 0x1c) = 0x7d4;
  return;
}

