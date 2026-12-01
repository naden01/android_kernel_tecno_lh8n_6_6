// reg_show  entry=001129d4

undefined8 reg_show(long param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0x98);
  mutex_lock(lVar3 + 0x210);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0x130);
  if (1 < ((ulong)(pcVar2 + -0x114b10) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0xf0f9d5d4b50d0d19,pcVar2);
  }
  uVar1 = (*pcVar2)(lVar3 + -0xb0,0,param_3);
  mutex_unlock(lVar3 + 0x210);
  return uVar1;
}

