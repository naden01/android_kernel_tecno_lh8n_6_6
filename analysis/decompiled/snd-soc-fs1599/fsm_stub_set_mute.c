// fsm_stub_set_mute  entry=00103ea4

undefined8 fsm_stub_set_mute(long param_1,ulong param_2)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 != 0) {
    pcVar2 = *(code **)(param_1 + 0x238);
    if (pcVar2 != (code *)0x0) {
      if (pcVar2 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
        __cfi_slowpath(0xc7c9098b249cdb70,pcVar2);
        param_2 = param_2 & 0xffffffff;
      }
      uVar1 = (*pcVar2)(param_1,param_2);
      return uVar1;
    }
    printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)(param_1 + 0x2c9));
  }
  return 0xffffffea;
}

