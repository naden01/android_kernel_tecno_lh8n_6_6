// fsm_speaker_controls  entry=00105e24

undefined8 fsm_speaker_controls(int param_1,uint param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_2 < 0x11) && (param_1 - 1U < 4)) {
    if (param_2 == 0) {
      fsm_speaker_off();
    }
    else {
      fsm_set_scene(param_2 - 1);
      fsm_speaker_onn();
    }
    uVar1 = 0;
  }
  else {
    printk(&DAT_00109ae5,"fsm_speaker_controls");
    uVar1 = 0xffffffea;
  }
  return uVar1;
}

