// tran_sysfs_store  entry=00100bd4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tran_sysfs_store(long param_1,long param_2,undefined8 param_3,long param_4)

{
  int iVar1;
  long lVar2;
  code *pcVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined4 local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  iVar1 = kstrtoint(param_3,0,&local_3c);
  if (iVar1 < 0) {
    param_4 = (long)iVar1;
  }
  else {
    lVar2 = power_supply_get_drvdata(*(undefined8 *)(param_1 + 0x98));
    if (*(long *)(param_2 + 0x28) != 0) {
      mutex_lock(lVar2 + 0xa8);
      pcVar3 = *(code **)(param_2 + 0x28);
      if (pcVar3 != __typeid__ZTSFiP14tran_auto_testP26tran_test_sysfs_field_infoiE_global_addr) {
        __cfi_slowpath(0x2a58dd6084607b6e,pcVar3);
      }
      (*pcVar3)(lVar2,param_2,local_3c);
      mutex_unlock(lVar2 + 0xa8);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

