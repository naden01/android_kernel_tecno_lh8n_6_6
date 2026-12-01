// rfc_prop_ta_get_output_control_support  entry=00101280

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_output_control_support(long param_1,byte *param_2)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  mutex_lock(lVar1);
  iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa8,4,&local_4c);
  uVar2 = local_4c;
  if (iVar3 < 0) {
    mutex_unlock(lVar1);
    _dev_err(*(undefined8 *)(param_1 + -0x10),"get output control support failed:%d\n",iVar3);
  }
  else {
    mutex_unlock(lVar1);
    _dev_info(*(undefined8 *)(param_1 + -0x10),"get chg stat:0x%x\n",uVar2);
    iVar3 = 0;
    *param_2 = (byte)((uint)uVar2 >> 0x1d) & 1;
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

