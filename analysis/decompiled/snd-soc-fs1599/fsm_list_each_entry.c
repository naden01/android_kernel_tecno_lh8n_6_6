// fsm_list_each_entry  entry=001026ec

undefined8 fsm_list_each_entry(code *param_1)

{
  bool bVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined **ppuVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((undefined **)fsm_dev_list == &fsm_dev_list) {
    uVar2 = 0xffffffea;
  }
  else {
    uVar2 = 0xffffffea;
    ppuVar3 = (undefined **)fsm_dev_list;
    do {
      if ((ppuVar3 + -1 != (undefined **)0x0) && (((ulong)ppuVar3[0x54] & 1) != 0)) {
        if ((((*(ushort *)((long)ppuVar3 + 0x2da) & 0xff) == 0) ||
            (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar3 + 0x2da)) != 0)) &&
           ((DAT_00108bbe & *(ushort *)((long)ppuVar3 + 0x2ca)) != 0)) {
          bVar1 = false;
        }
        else {
          bVar1 = (*(byte *)((long)ppuVar3 + 0x2de) & 4) == 0;
        }
        if ((param_1 != (code *)0x0) && (!bVar1)) {
          if (2 < ((ulong)(param_1 + -0x108800) >> 3 | (long)param_1 << 0x3d)) {
            __cfi_slowpath(0x18f5bb1f4c60bc2,param_1);
          }
          uVar2 = (*param_1)(ppuVar3 + -1);
        }
      }
      ppuVar3 = (undefined **)*ppuVar3;
    } while (ppuVar3 != &fsm_dev_list);
  }
  return uVar2;
}

