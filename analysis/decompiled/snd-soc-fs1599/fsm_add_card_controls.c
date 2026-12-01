// fsm_add_card_controls  entry=00106248

void fsm_add_card_controls(undefined8 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  fsm_amp_switch = 0;
  fsm_amp_select = 0xf;
  snd_soc_add_card_controls(param_1,&fsm_snd_controls,5);
  return;
}

