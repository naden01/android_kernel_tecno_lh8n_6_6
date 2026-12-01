// rfc_prop_ta_get_datecode  entry=001008d8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_datecode(long param_1,void *param_2,uint param_3)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_50;
  undefined4 local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  mutex_lock(lVar1);
  iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa3,4,&local_4c);
  uVar2 = local_4c;
  if (iVar3 < 0) {
    mutex_unlock(lVar1);
  }
  else {
    local_50 = local_4c;
    mutex_unlock(lVar1);
    if (3 < param_3) {
      param_3 = 4;
    }
    memcpy(param_2,&local_50,(ulong)param_3);
    _dev_info(*(undefined8 *)(param_1 + -0x10),"%s 0x%04X\n","rfc_prop_ta_get_datecode",uVar2);
    iVar3 = 0;
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

