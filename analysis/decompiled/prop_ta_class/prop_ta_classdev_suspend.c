// prop_ta_classdev_suspend  entry=0010130c

undefined8 prop_ta_classdev_suspend(long param_1)

{
  long lVar1;
  undefined8 uVar2;
  long lVar3;
  code *pcVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = *(long *)(param_1 + 0x98);
  lVar3 = *(long *)(lVar1 + 0x10);
  if ((lVar3 == 0) || (pcVar4 = *(code **)(lVar3 + 0x90), pcVar4 == (code *)0x0)) {
    uVar2 = 0;
  }
  else {
    if (pcVar4 != __typeid__ZTSFiP16prop_ta_classdevE_global_addr) {
      __cfi_slowpath(0x222ddd84b4fe2996,pcVar4);
    }
    uVar2 = (*pcVar4)(lVar1);
  }
  return uVar2;
}

