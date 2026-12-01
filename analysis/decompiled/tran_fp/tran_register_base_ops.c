// tran_register_base_ops  entry=00109340

undefined8 tran_register_base_ops(long param_1)

{
  *(code **)(param_1 + 0x340) = __typeid__ZTSFiP12tran_fp_datajjE_global_addr;
  *(code **)(param_1 + 0x310) = __typeid__ZTSFiP12tran_fp_databE_global_addr;
  *(code **)(param_1 + 0x318) = tran_fp_power_onoff_cfi_jt;
  *(code **)(param_1 + 0x330) = tran_fp_open_clock_cfi_jt;
  *(code **)(param_1 + 0x338) = tran_fp_close_clock_cfi_jt;
  *(code **)(param_1 + 0x308) = __typeid__ZTSFiP12tran_fp_dataE_global_addr;
  *(code **)(param_1 + 0x350) = __typeid__ZTSFvP12tran_fp_dataE_global_addr;
  *(code **)(param_1 + 0x348) = tran_fp_shutdown_sensor_cfi_jt;
  *(code **)(param_1 + 0x358) = tran_fp_disable_irq_cfi_jt;
  return 0;
}

