// gain_show  entry=00113200

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long gain_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  byte local_3c [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_3c[0] = 0;
  mutex_lock(lVar3 + 0x210);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0xa0);
  if (3 < ((ulong)(pcVar2 + -0x114930) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x8cb65a47dcc68781,pcVar2);
  }
  (*pcVar2)(lVar3 + -0xb0,local_3c);
  mutex_unlock(lVar3 + 0x210);
  iVar1 = snprintf(param_3,0x1000,"gain = 0x%02X\n",(uint)local_3c[0]);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (long)iVar1;
}

