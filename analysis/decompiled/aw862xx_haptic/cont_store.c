// cont_store  entry=00112044

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long cont_store(long param_1,undefined8 param_2,undefined8 param_3,long param_4)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  int local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_4c = 0;
  iVar1 = kstrtouint(param_3,0,&local_4c);
  if (iVar1 < 0) {
    param_4 = (long)iVar1;
  }
  else {
    mutex_lock(lVar3 + 0x210);
    pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0x48);
    if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
    }
    (*pcVar2)(lVar3 + -0xb0);
    if (local_4c != 0) {
      pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0x58);
      if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
        __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
      }
      (*pcVar2)(lVar3 + -0xb0);
    }
    mutex_unlock(lVar3 + 0x210);
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

