// fsm_amp_switch_put  entry=0010611c

undefined8 fsm_amp_switch_put(undefined8 param_1,long param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar2 = *(int *)(param_2 + 0x48);
  puVar1 = &DAT_0010999a;
  if (iVar2 != 0) {
    puVar1 = &DAT_00109380;
  }
  printk(&DAT_0010a126,"fsm_amp_switch_put",puVar1);
  fsm_amp_switch = iVar2;
  if (iVar2 == 0) {
    fsm_speaker_off();
  }
  else {
    fsm_speaker_onn();
  }
  return 0;
}

