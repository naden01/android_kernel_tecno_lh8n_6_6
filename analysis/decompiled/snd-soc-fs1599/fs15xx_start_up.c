// fs15xx_start_up  entry=00105a80

uint fs15xx_start_up(long param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  if (param_1 == 0) {
    return 0xffffffea;
  }
  *in_x18 = unaff_x30;
  uVar1 = fsm_i2c_reg_write(param_1,0x1f,0xca91);
  if (uVar1 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x1f,0xca91,uVar1);
  }
  uVar2 = fsm_i2c_reg_write(param_1,0xc0,0x10);
  if (uVar2 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0xc0,0x10,uVar2);
  }
  uVar3 = fsm_i2c_reg_write(param_1,0x10,0);
  uVar6 = 0;
  if (uVar3 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,0,uVar3);
    uVar6 = uVar3;
  }
  uVar3 = fsm_i2c_reg_write(param_1,0x11,0xc0);
  if (uVar3 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x11,0xc0,uVar3);
  }
  usleep_range(10000,0x2711);
  uVar4 = fsm_i2c_reg_write(param_1,0xc0,0);
  uVar7 = 0;
  if (uVar4 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0xc0,0,uVar4);
    uVar7 = uVar4;
  }
  uVar5 = fsm_i2c_reg_write(param_1,0x1f,0);
  uVar4 = 0;
  if (uVar5 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x1f,0,uVar5);
    uVar4 = uVar5;
  }
  uVar4 = uVar2 | uVar1 | uVar6 | uVar3 | uVar7 | uVar4;
  *(uint *)(param_1 + 0x304) = uVar4;
  *(byte *)(param_1 + 0x2e6) = *(byte *)(param_1 + 0x2e6) | 4;
  return uVar4;
}

