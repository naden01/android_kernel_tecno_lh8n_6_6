// fsm_skip_device  entry=00102680

bool fsm_skip_device(long param_1)

{
  if ((param_1 == 0) || ((*(byte *)(param_1 + 0x2a8) & 1) == 0)) {
    return true;
  }
  if ((((*(ushort *)(param_1 + 0x2e2) & 0xff) == 0) ||
      (((ushort)DAT_00108bd4 & *(ushort *)(param_1 + 0x2e2)) != 0)) &&
     ((DAT_00108bbe & *(ushort *)(param_1 + 0x2d2)) != 0)) {
    return false;
  }
  return (*(byte *)(param_1 + 0x2e6) & 4) == 0;
}

