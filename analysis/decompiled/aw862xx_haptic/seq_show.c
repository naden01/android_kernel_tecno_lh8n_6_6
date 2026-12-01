// seq_show  entry=00112ef0

long seq_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  code *pcVar2;
  long lVar3;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0x98);
  mutex_lock(lVar3 + 0x210);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0xb0);
  if (1 < ((ulong)(pcVar2 + -0x1148f0) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x43d24bb971e2ee3d,pcVar2);
  }
  (*pcVar2)(lVar3 + -0xb0,8);
  iVar1 = snprintf(param_3,0x1000,"seq%d = %d\n",1,(uint)*(byte *)(lVar3 + -0xa2));
  lVar4 = (long)iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",2,(uint)*(byte *)(lVar3 + -0xa1));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",3,(uint)*(byte *)(lVar3 + -0xa0));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",4,(uint)*(byte *)(lVar3 + -0x9f));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",5,(uint)*(byte *)(lVar3 + -0x9e));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",6,(uint)*(byte *)(lVar3 + -0x9d));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",7,(uint)*(byte *)(lVar3 + -0x9c));
  lVar4 = lVar4 + iVar1;
  iVar1 = snprintf(param_3 + lVar4,0x1000 - lVar4,"seq%d = %d\n",8,(uint)*(byte *)(lVar3 + -0x9b));
  mutex_unlock(lVar3 + 0x210);
  return lVar4 + iVar1;
}

