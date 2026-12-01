// fsm_get_data_list  entry=001037a4

long fsm_get_data_list(long param_1,uint param_2)

{
  ulong uVar1;
  long lVar2;
  ushort *puVar3;
  
  if (param_1 == 0) {
    return 0;
  }
  lVar2 = *(long *)(param_1 + 0x2a0);
  if (((lVar2 != 0) && (lVar2 + 0x28 != 0)) &&
     (uVar1 = (ulong)*(ushort *)(lVar2 + 0x1a), uVar1 != 0)) {
    puVar3 = (ushort *)(lVar2 + 0x2a);
    do {
      if (*puVar3 == param_2) {
        return lVar2 + 0x28 + (ulong)puVar3[-1];
      }
      uVar1 = uVar1 - 1;
      puVar3 = puVar3 + 2;
    } while (uVar1 != 0);
  }
  return 0;
}

