// fsm_get_scene  entry=001046f8

int fsm_get_scene(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)DAT_00108bbe;
  if (DAT_00108bbe == 0) {
    return 0;
  }
  iVar1 = -1;
  do {
    uVar2 = (int)uVar2 >> 1;
    iVar1 = iVar1 + 1;
  } while (uVar2 != 0);
  return iVar1;
}

