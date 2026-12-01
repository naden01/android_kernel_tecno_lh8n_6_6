// fs15xx_shut_down  entry=00105ce0

uint fs15xx_shut_down(long param_1)

{
  uint uVar1;
  undefined8 *in_x18;
  uint uVar2;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  uVar1 = fsm_i2c_reg_write(param_1,0x11,0);
  uVar2 = 0;
  if (uVar1 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x11,0,uVar1);
    uVar2 = uVar1;
  }
  usleep_range(20000,0x4e21);
  uVar1 = fsm_i2c_reg_write(param_1,0x10,1);
  if (uVar1 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar1);
  }
  *(byte *)(param_1 + 0x2e6) = *(byte *)(param_1 + 0x2e6) & 0xfb;
  return uVar1 | uVar2;
}

