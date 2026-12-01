// sf_ctl_device_event  entry=0010b1a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sf_ctl_device_event(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined *local_28;
  undefined8 uStack_20;
  long local_18;
  
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_28 = PTR_s_SPI_STATE_finger_00119990;
  uStack_20 = DAT_00119998;
  kobject_uevent_env(*(undefined8 *)(g_tran_fp_datap + 0x2a0),2,&local_28);
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

