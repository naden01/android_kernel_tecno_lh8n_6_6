// fs15xx_set_mute  entry=00105c88

undefined8 fs15xx_set_mute(long param_1,int param_2)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  if (param_2 == 0) {
    return 0;
  }
  *in_x18 = unaff_x30;
  uVar1 = fsm_set_bf(param_1,0xf3f,0);
  *(undefined2 *)(param_1 + 0x2d4) = 0;
  return uVar1;
}

