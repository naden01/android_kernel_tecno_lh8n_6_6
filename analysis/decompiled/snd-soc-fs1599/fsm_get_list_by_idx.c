// fsm_get_list_by_idx  entry=00103770

long fsm_get_list_by_idx(long param_1,ulong param_2)

{
  long lVar1;
  
  lVar1 = 0;
  if (param_1 != 0) {
    if (*(long *)(param_1 + 0x2a0) == 0) {
      return 0;
    }
    lVar1 = *(long *)(param_1 + 0x2a0) + 0x28;
    lVar1 = lVar1 + (ulong)*(ushort *)
                            (lVar1 + (-(param_2 >> 0x1f & 1) & 0xfffffffc00000000 |
                                     (param_2 & 0xffffffff) << 2));
  }
  return lVar1;
}

