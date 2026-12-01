// prop_ta_device_get_output_control_support  entry=00100b20

undefined8 prop_ta_device_get_output_control_support(long param_1,undefined8 param_2)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x10) == 0) ||
     (pcVar2 = *(code **)(*(long *)(param_1 + 0x10) + 0x70), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (pcVar2 != __typeid__ZTSFiP16prop_ta_classdevPbE_global_addr) {
      __cfi_slowpath(0x84a019cd494262d8,pcVar2);
    }
    uVar1 = (*pcVar2)(param_1,param_2);
  }
  return uVar1;
}

