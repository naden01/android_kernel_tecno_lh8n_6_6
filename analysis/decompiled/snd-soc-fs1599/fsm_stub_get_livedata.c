// fsm_stub_get_livedata  entry=001043d0

undefined8 fsm_stub_get_livedata(long param_1,long param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  code *pcVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = 0xffffffea;
  if ((param_1 != 0) && (param_2 != 0)) {
    pcVar2 = *(code **)(param_1 + 0x290);
    if (pcVar2 == (code *)0x0) {
      printk(&DAT_00109ab3,"fsm_stub_get_livedata",*(undefined1 *)(param_1 + 0x2c9));
      uVar1 = 0xffffffea;
    }
    else {
      __cfi_slowpath(0x4e580949bd903a8e,pcVar2);
      uVar1 = (*pcVar2)(param_1,param_2);
    }
  }
  return uVar1;
}

