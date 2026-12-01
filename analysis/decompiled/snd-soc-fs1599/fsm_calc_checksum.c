// fsm_calc_checksum  entry=00102fa4

uint fsm_calc_checksum(ushort *param_1,uint param_2)

{
  uint uVar1;
  ulong uVar2;
  
  if ((int)param_2 < 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0;
    uVar2 = (ulong)param_2;
    do {
      uVar2 = uVar2 - 1;
      uVar1 = (uint)(ushort)(*(ushort *)
                              (&g_crc16table +
                              (ulong)(*(ushort *)
                                       (&g_crc16table + (ulong)((*param_1 ^ uVar1) & 0xff) * 2) &
                                      0xff ^ (*param_1 ^ uVar1) >> 8) * 2) ^
                            *(ushort *)(&g_crc16table + (ulong)((*param_1 ^ uVar1) & 0xff) * 2) >> 8
                            );
      param_1 = param_1 + 1;
    } while (uVar2 != 0);
  }
  return uVar1;
}

