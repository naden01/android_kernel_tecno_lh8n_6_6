// fsm_set_presets  entry=0010386c

void fsm_set_presets(undefined8 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00108c30 != 0) {
    kfree(DAT_00108c30);
  }
  DAT_00108c30 = param_1;
  return;
}

