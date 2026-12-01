// index_show  entry=001134a8

long index_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0x98);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0xb0);
  if (1 < ((ulong)(pcVar2 + -0x1148f0) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x43d24bb971e2ee3d,pcVar2);
  }
  (*pcVar2)(lVar3 + -0xb0,1);
  *(uint *)(lVar3 + -0x7c) = (uint)*(byte *)(lVar3 + -0xa2);
  iVar1 = snprintf(param_3,0x1000,"index = %d\n",(uint)*(byte *)(lVar3 + -0xa2));
  return (long)iVar1;
}

