// fsm_config_vol  entry=00103dc0

int fsm_config_vol(long param_1)

{
  uint uVar1;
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
    uVar3 = (uint)DAT_00108bcc;
    if (0xff < DAT_00108bcc) {
      uVar3 = 0xff;
      DAT_00108bcc = 0xff;
    }
    if ((*(byte *)(param_1 + 0x2e6) & 0xa0) == 0) {
      uVar4 = 6;
      uVar1 = uVar3 << 8;
      if ((*(byte *)(param_1 + 0x2e6) & 0x40) != 0) {
        uVar4 = 0x16;
        uVar1 = uVar3 << 8 | 0x80;
      }
      iVar2 = fsm_i2c_reg_write(param_1,uVar4,uVar1);
      if (iVar2 != 0) {
        printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar4,uVar1 & 0xffff,
               iVar2);
      }
    }
    else {
      iVar2 = 0;
    }
  }
  return iVar2;
}

