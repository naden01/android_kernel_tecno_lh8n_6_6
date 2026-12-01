// prop_ta_device_set_voltage_current  entry=00100400

undefined8 prop_ta_device_set_voltage_current(long param_1,ulong param_2,ulong param_3)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x10) == 0) ||
     (pcVar2 = *(code **)(*(long *)(param_1 + 0x10) + 0xa0), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (pcVar2 != __typeid__ZTSFiP16prop_ta_classdevjjE_global_addr) {
      __cfi_slowpath(0x526049136dd4bcc1,pcVar2);
      param_2 = param_2 & 0xffffffff;
      param_3 = param_3 & 0xffffffff;
    }
    uVar1 = (*pcVar2)(param_1,param_2,param_3);
  }
  return uVar1;
}

