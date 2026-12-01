// lra_resistance_show  entry=00111dfc

long lra_resistance_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0x98);
  mutex_lock(lVar3 + 0x210);
  pcVar2 = *(code **)(*(long *)(lVar3 + 0x2d8) + 0x120);
  if (0x21 < ((ulong)(pcVar2 + -0x1149f0) >> 3 | (long)pcVar2 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar2);
  }
  (*pcVar2)(lVar3 + -0xb0);
  iVar1 = snprintf(param_3,0x1000,"lra_resistance = %d\n",*(int *)(lVar3 + -0x5c));
  mutex_unlock(lVar3 + 0x210);
  return (long)iVar1;
}

