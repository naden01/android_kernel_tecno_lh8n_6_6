// index_store  entry=00113550

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 index_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  lVar4 = *(long *)(param_1 + 0x98);
  iVar2 = kstrtouint(param_3,0,&local_3c);
  if (-1 < iVar2) {
    if (*(byte *)(lVar4 + 0x2c8) < local_3c) {
      printk(&DAT_00117b77,"haptic_nv",0x64d,"index_store");
    }
    else {
      printk(&DAT_00118a20,"haptic_nv",0x651,"index_store");
      mutex_lock(lVar4 + 0x210);
      *(uint *)(lVar4 + -0x7c) = local_3c;
      pcVar3 = *(code **)(*(long *)(lVar4 + 0x2d8) + 0xf8);
      uVar1 = local_3c;
      if (9 < ((ulong)(pcVar3 + -0x114980) >> 3 | (long)pcVar3 << 0x3d)) {
        __cfi_slowpath(0x288d426c28175a36,pcVar3);
        uVar1 = *(uint *)(lVar4 + -0x7c);
      }
      (*pcVar3)(lVar4 + -0xb0,uVar1);
      mutex_unlock(lVar4 + 0x210);
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

