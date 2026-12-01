// fsm_misc_deinit  entry=00107e04

void fsm_misc_deinit(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00108c78 != 0) {
    misc_deregister(&g_fsm_misc);
  }
  return;
}

