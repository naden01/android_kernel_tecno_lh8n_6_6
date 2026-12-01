// prop_ta_device_enable_wdt  entry=0010108c

undefined8 prop_ta_device_enable_wdt(long param_1,uint param_2)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((*(long *)(param_1 + 0x10) == 0) ||
     (pcVar2 = *(code **)(*(long *)(param_1 + 0x10) + 0xb8), pcVar2 == (code *)0x0)) {
    uVar1 = 0xfffffdf4;
  }
  else {
    if (pcVar2 != __typeid__ZTSFiP16prop_ta_classdevbE_global_addr) {
      __cfi_slowpath(0x3ec38f5d83898f51,pcVar2);
    }
    uVar1 = (*pcVar2)(param_1,param_2 & 1);
  }
  return uVar1;
}

