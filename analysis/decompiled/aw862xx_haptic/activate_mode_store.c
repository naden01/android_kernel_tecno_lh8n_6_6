// activate_mode_store  entry=001136d8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
activate_mode_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar2 = kstrtouint(param_3,0,&local_3c);
  if (-1 < iVar2) {
    lVar1 = lVar3 + 0x210;
    mutex_lock(lVar1);
    *(char *)(lVar3 + -0xa4) = (char)local_3c;
    mutex_unlock(lVar1);
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

