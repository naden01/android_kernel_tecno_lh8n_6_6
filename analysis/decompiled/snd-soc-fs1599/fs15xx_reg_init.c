// fs15xx_reg_init  entry=0010548c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint fs15xx_reg_init(long param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  short local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (param_1 == 0) {
    uVar2 = 0xffffffea;
    goto LAB_00105734;
  }
  iVar1 = fsm_i2c_reg_write(param_1,0x10,2);
  if (iVar1 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,2,iVar1);
  }
  usleep_range(15000,0x3a99);
  uVar2 = fsm_i2c_reg_write(param_1,0x10,1);
  if (uVar2 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar2);
  }
  local_3c[0] = 0;
  uVar3 = fsm_i2c_reg_read(param_1,0xe,local_3c);
  if (uVar3 != 0) {
    local_3c[0] = 0;
    printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0xe,0,uVar3);
  }
  if ((local_3c[0] == 3) || (local_3c[0] == 0x300)) {
LAB_001056c0:
    uVar3 = uVar3 | uVar2;
  }
  else {
    iVar1 = fsm_i2c_reg_write(param_1,0x10,2);
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,2,iVar1);
    }
    usleep_range(15000,0x3a99);
    uVar2 = fsm_i2c_reg_write(param_1,0x10,1);
    if (uVar2 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar2);
    }
    local_3c[0] = 0;
    uVar3 = fsm_i2c_reg_read(param_1,0xe,local_3c);
    if (uVar3 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0xe,0,uVar3);
    }
    if ((local_3c[0] == 3) || (local_3c[0] == 0x300)) goto LAB_001056c0;
    iVar1 = fsm_i2c_reg_write(param_1,0x10,2);
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,2,iVar1);
    }
    usleep_range(15000,0x3a99);
    uVar2 = fsm_i2c_reg_write(param_1,0x10,1);
    if (uVar2 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar2);
    }
    local_3c[0] = 0;
    uVar3 = fsm_i2c_reg_read(param_1,0xe,local_3c);
    if (uVar3 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0xe,0,uVar3);
    }
    if ((local_3c[0] == 3) || (local_3c[0] == 0x300)) goto LAB_001056c0;
    iVar1 = fsm_i2c_reg_write(param_1,0x10,2);
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,2,iVar1);
    }
    usleep_range(15000,0x3a99);
    uVar2 = fsm_i2c_reg_write(param_1,0x10,1);
    if (uVar2 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar2);
    }
    local_3c[0] = 0;
    uVar3 = fsm_i2c_reg_read(param_1,0xe,local_3c);
    if (uVar3 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0xe,0,uVar3);
    }
    if ((local_3c[0] == 3) || (local_3c[0] == 0x300)) goto LAB_001056c0;
    iVar1 = fsm_i2c_reg_write(param_1,0x10,2);
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,2,iVar1);
    }
    usleep_range(15000,0x3a99);
    uVar2 = fsm_i2c_reg_write(param_1,0x10,1);
    if (uVar2 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x10,1,uVar2);
    }
    local_3c[0] = 0;
    uVar3 = fsm_i2c_reg_read(param_1,0xe,local_3c);
    if (uVar3 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0xe,0,uVar3);
    }
    if ((local_3c[0] == 3) || (local_3c[0] == 0x300)) goto LAB_001056c0;
    printk(&DAT_00109f69,"fs15xx_i2c_reset",*(undefined1 *)(param_1 + 0x2c9));
    uVar3 = 0xffffff92;
  }
  uVar4 = fsm_i2c_reg_write(param_1,0x1f,0x91);
  if (uVar4 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x1f,0x91,uVar4);
  }
  uVar5 = fsm_write_reg_tbl(param_1,0xffff);
  uVar2 = fsm_write_reg_tbl(param_1,DAT_00108bbe);
  uVar2 = uVar4 | uVar3 | uVar5 | uVar2;
  uVar3 = fsm_i2c_reg_write(param_1,0x1f,0);
  if (uVar3 != 0) {
    printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),0x1f,0,uVar3);
    uVar2 = uVar2 | uVar3;
  }
  if (uVar2 == 0) {
    *(undefined2 *)(param_1 + 0x2d4) = DAT_00108bbe;
  }
  else {
    printk(&DAT_00109941,"fs15xx_reg_init",*(undefined1 *)(param_1 + 0x2c9),uVar2);
    *(byte *)(param_1 + 0x2a8) = *(byte *)(param_1 + 0x2a8) & 0xfe;
  }
LAB_00105734:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2;
}

