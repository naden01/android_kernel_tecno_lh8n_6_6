// rfc_prop_ta_get_status  entry=00100eac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_status(long param_1,undefined4 *param_2)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  mutex_lock(lVar1);
  iVar2 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa8,4,&local_3c);
  if (iVar2 < 0) {
    mutex_unlock(lVar1);
  }
  else {
    *param_2 = local_3c;
    mutex_unlock(lVar1);
    _dev_info(*(undefined8 *)(param_1 + -0x10),"%s 0x%04X\n","rfc_prop_ta_get_status",*param_2);
    iVar2 = 0;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

