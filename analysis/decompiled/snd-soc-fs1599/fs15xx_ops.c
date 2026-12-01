// fs15xx_ops  entry=00105dc4

void fs15xx_ops(long param_1)

{
  if (param_1 != 0) {
    PTR_s_fs15xx_fsm_00108c28 = s_fs1599_fsm_001097c2;
    *(code **)(param_1 + 0x1f0) = __typeid__ZTSFiP7fsm_devE_global_addr;
    *(code **)(param_1 + 0x238) = __typeid__ZTSFiP7fsm_deviE_global_addr;
    *(code **)(param_1 + 0x220) = fs15xx_start_up_cfi_jt;
    *(code **)(param_1 + 0x240) = fs15xx_shut_down_cfi_jt;
    DAT_00108be0 = DAT_00108be0 & 0xffffff7f | 0x10000;
  }
  return;
}

