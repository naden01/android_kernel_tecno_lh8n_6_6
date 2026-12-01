// rfc_prop_ta_get_mfinfo  entry=00100814

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_mfinfo(long param_1,void *param_2,uint param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_50 = 0;
  mutex_lock(param_1 + 0x20);
  iVar1 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa2,8,&local_50);
  mutex_unlock(param_1 + 0x20);
  if (-1 < iVar1) {
    if (7 < param_3) {
      param_3 = 8;
    }
    memcpy(param_2,&local_50,(ulong)param_3);
    iVar1 = 0;
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

