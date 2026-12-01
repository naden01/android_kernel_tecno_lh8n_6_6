// fsm_swap_channel  entry=00103ab8

undefined8 fsm_swap_channel(long param_1,int param_2)

{
  undefined8 uVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    return 0xffffffea;
  }
  if (0x1f < *(byte *)(param_1 + 0x2e6)) {
    return 0;
  }
  if (param_2 == 0x5a) {
    uVar2 = 5;
  }
  else if (param_2 == 0x10e) {
    uVar2 = 10;
  }
  else if (param_2 == 0xb4) {
    uVar2 = 3;
  }
  else {
    uVar2 = 0xc;
  }
  if (g_fsm_config != '\x01') {
    uVar3 = 1;
    if ((*(ushort *)(param_1 + 0x2e2) & uVar2) == 0) {
      uVar3 = 2;
    }
    if ((*(ushort *)(param_1 + 0x2e2) & 0xff) != 0) goto LAB_00103b48;
  }
  uVar3 = 3;
LAB_00103b48:
  uVar1 = fsm_set_bf(param_1,0x1304,uVar3);
  return uVar1;
}

