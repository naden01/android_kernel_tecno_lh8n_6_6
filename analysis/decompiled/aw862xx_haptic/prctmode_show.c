// prctmode_show  entry=00111c38

long prctmode_show(long param_1,undefined8 param_2,char *param_3)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar4 = *(long *)(param_1 + 0x98);
  mutex_lock(lVar4 + 0x210);
  pcVar3 = *(code **)(*(long *)(lVar4 + 0x2d8) + 0x138);
  if (10 < ((ulong)(pcVar3 + -0x114b20) >> 3 | (long)pcVar3 << 0x3d)) {
    __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar3);
  }
  uVar1 = (*pcVar3)(lVar4 + -0xb0);
  iVar2 = snprintf(param_3,0x1000,"prctmode = %d\n",uVar1 & 0xff);
  mutex_unlock(lVar4 + 0x210);
  return (long)iVar2;
}

