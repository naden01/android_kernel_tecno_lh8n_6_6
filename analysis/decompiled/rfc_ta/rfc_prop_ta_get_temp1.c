// rfc_prop_ta_get_temp1  entry=00100f7c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rfc_prop_ta_get_temp1(long param_1,uint *param_2)

{
  long lVar1;
  byte bVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined2 local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar1 = param_1 + 0x20;
  local_38 = ___stack_chk_guard;
  local_3c[0] = 0;
  mutex_lock(lVar1);
  iVar3 = rfc_ta_read_device(*(undefined8 *)(param_1 + -8),0xa9,2,local_3c);
  if (iVar3 < 0) {
    mutex_unlock(lVar1);
  }
  else {
    bVar2 = (byte)local_3c[0];
    mutex_unlock(lVar1);
    *param_2 = (uint)bVar2;
    _dev_info(*(undefined8 *)(param_1 + -0x10),"%s %d\n","rfc_prop_ta_get_temp1",(uint)bVar2);
    iVar3 = 0;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

