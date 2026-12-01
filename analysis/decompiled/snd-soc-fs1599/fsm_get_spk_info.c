// fsm_get_spk_info  entry=001037fc

ulong fsm_get_spk_info(long param_1,ushort param_2)

{
  ushort *puVar1;
  ulong uVar2;
  long lVar3;
  short *psVar4;
  
  if (((param_1 != 0) && (lVar3 = *(long *)(param_1 + 0x2a0), lVar3 != 0)) &&
     (uVar2 = (ulong)*(ushort *)(lVar3 + 0x1a), uVar2 != 0)) {
    psVar4 = (short *)(lVar3 + 0x2a);
    do {
      if (*psVar4 == 1) {
        puVar1 = (ushort *)(lVar3 + 0x28 + (ulong)(ushort)psVar4[-1]);
        if (puVar1 == (ushort *)0x0) {
          return 0xffffffea;
        }
        if (*puVar1 < param_2) {
          return 0xffffffea;
        }
        return (ulong)puVar1[(ulong)param_2 + 1];
      }
      uVar2 = uVar2 - 1;
      psVar4 = psVar4 + 2;
    } while (uVar2 != 0);
  }
  return 0xffffffea;
}

