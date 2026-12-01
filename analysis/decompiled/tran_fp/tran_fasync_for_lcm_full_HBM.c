// tran_fasync_for_lcm_full_HBM  entry=00100538

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_fasync_for_lcm_full_HBM(void)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined *local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  local_28 = ___stack_chk_guard;
  local_38 = PTR_s_TRAN_FULL_HBM_EVENT_FULL_HBM_SET_00119968;
  uStack_30 = DAT_00119970;
  if (*(long *)(g_tran_fp_datap + 8) == 0) {
    printk(&DAT_00117da1,"tran_fasync_for_lcm_full_HBM",0x6fe);
  }
  else {
    printk(&DAT_00116102,"tran_fasync_for_lcm_full_HBM",0x6fb);
    kobject_uevent_env(*(undefined8 *)(lVar1 + 8),2,&local_38);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

