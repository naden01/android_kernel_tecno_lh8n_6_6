// fsm_reg_write  entry=00102b44

int fsm_reg_write(long param_1,undefined1 param_2,undefined2 param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = fsm_i2c_reg_write();
    if (iVar1 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),param_2,param_3,iVar1);
    }
  }
  return iVar1;
}

