// fsm_firmware_deinit  entry=00107d4c

void fsm_firmware_deinit(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00108c30 != 0) {
    kfree();
  }
  DAT_00108c30 = 0;
  g_fsm_fw_init = 0;
  return;
}

