// fsm_add_codec_controls  entry=00105e98

void fsm_add_codec_controls(undefined8 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  fsm_amp_switch = 0;
  fsm_amp_select = 0xf;
  snd_soc_add_component_controls(param_1,&fsm_snd_controls,5);
  return;
}

