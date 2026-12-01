// loop_show  entry=00112b9c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long loop_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  code *pcVar2;
  long lVar3;
  long lVar4;
  undefined8 unaff_x30;
  undefined4 local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar3 = *(long *)(param_1 + 0x98);
  local_4c = 0;
  mutex_lock(lVar3 + 0x210);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0xc0);
  if (3 < ((ulong)(pcVar2 + -0x114930) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x8cb65a47dcc68781,pcVar2);
  }
  (*pcVar2)(lVar3 + -0xb0,&local_4c);
  *(byte *)(lVar3 + -0x9a) = (byte)local_4c >> 4;
  *(byte *)(lVar3 + -0x99) = (byte)local_4c & 0xf;
  iVar1 = snprintf(param_3,0x1000,"seq%d loop: 0x%02X\n",1,(uint)((byte)local_4c >> 4));
  lVar4 = (long)iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",2,
                   (uint)*(byte *)(lVar3 + -0x99));
  lVar4 = lVar4 + iVar1;
  *(byte *)(lVar3 + -0x98) = local_4c._1_1_ >> 4;
  *(byte *)(lVar3 + -0x97) = local_4c._1_1_ & 0xf;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",3,
                   (uint)(local_4c._1_1_ >> 4));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",4,
                   (uint)*(byte *)(lVar3 + -0x97));
  lVar4 = lVar4 + iVar1;
  *(byte *)(lVar3 + -0x96) = local_4c._2_1_ >> 4;
  *(byte *)(lVar3 + -0x95) = local_4c._2_1_ & 0xf;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",5,
                   (uint)(local_4c._2_1_ >> 4));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",6,
                   (uint)*(byte *)(lVar3 + -0x95));
  lVar4 = lVar4 + iVar1;
  *(byte *)(lVar3 + -0x94) = local_4c._3_1_ >> 4;
  *(byte *)(lVar3 + -0x93) = local_4c._3_1_ & 0xf;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",7,
                   (uint)(local_4c._3_1_ >> 4));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d loop: 0x%02X\n",8,
                   (uint)*(byte *)(lVar3 + -0x93));
  mutex_unlock(lVar3 + 0x210);
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar4 + iVar1;
}

