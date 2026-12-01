// prctmode_store  entry=00111cf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 prctmode_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  ulong uVar1;
  undefined4 uVar2;
  int iVar3;
  code *pcVar4;
  undefined8 *in_x18;
  long lVar5;
  undefined8 unaff_x30;
  undefined8 local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar5 = *(long *)(param_1 + 0x98);
  local_50 = 0;
  iVar3 = sscanf(param_3,"%x %x",(uint *)&local_50,(uint *)((ulong)&local_50 | 4));
  uVar1 = local_50;
  if (iVar3 == 2) {
    uVar2 = local_50._4_4_;
    mutex_lock(lVar5 + 0x210);
    pcVar4 = *(code **)(*(long *)(lVar5 + 0x2d8) + 0x88);
    if (5 < ((ulong)(pcVar4 + -0x114900) >> 3 | (long)pcVar4 << 0x3d)) {
      __cfi_slowpath(0x280e06efeabacbd6,pcVar4);
    }
    (*pcVar4)(lVar5 + -0xb0,uVar1 & 0xffffffff,uVar2);
    mutex_unlock(lVar5 + 0x210);
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

