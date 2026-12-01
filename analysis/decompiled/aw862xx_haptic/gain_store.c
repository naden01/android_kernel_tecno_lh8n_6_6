// gain_store  entry=001132e8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long gain_store(long param_1,undefined8 param_2,undefined8 param_3,long param_4)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  int local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_3c = 0;
  iVar1 = kstrtouint(param_3,0,&local_3c);
  if (iVar1 < 0) {
    param_4 = (long)iVar1;
    goto LAB_00113338;
  }
  printk(&DAT_001197ac,"haptic_nv",0x677,"gain_store",local_3c);
  if (local_3c < 100) {
    if (local_3c == 0x30) {
      local_3c = 0x20;
    }
    else if (local_3c == 0x49) {
      local_3c = 0x38;
    }
    else {
LAB_001133f0:
      printk(&DAT_00119078,"haptic_nv",0x688,"gain_store");
    }
  }
  else if (local_3c == 100) {
    local_3c = 0x50;
  }
  else {
    if (local_3c != 0x72) goto LAB_001133f0;
    local_3c = 0x68;
  }
  printk(&DAT_00117813,"haptic_nv",0x68a,"gain_store",local_3c);
  mutex_lock(lVar3 + 0x210);
  *(int *)(lVar3 + -0x84) = local_3c;
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0x98);
  iVar1 = local_3c;
  if (9 < ((ulong)(pcVar2 + -0x114980) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x288d426c28175a36,pcVar2);
    iVar1 = *(int *)(lVar3 + -0x84);
  }
  (*pcVar2)(lVar3 + -0xb0,iVar1);
  mutex_unlock(lVar3 + 0x210);
LAB_00113338:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

