// fsm_access_key  entry=00103150

int fsm_access_key(long param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    iVar2 = -0x16;
  }
  else {
    uVar4 = 0xb;
    if ((*(byte *)(param_1 + 0x2e6) & 0xa0) != 0) {
      uVar4 = 0x1f;
    }
    uVar3 = 0;
    if (param_2 != 0) {
      uVar3 = 0xffffca91;
    }
    iVar1 = fsm_i2c_reg_write(param_1,uVar4,uVar3);
    iVar2 = 0;
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar4,uVar3 & 0xffff,
             iVar1);
      iVar2 = iVar1;
    }
  }
  return iVar2;
}

