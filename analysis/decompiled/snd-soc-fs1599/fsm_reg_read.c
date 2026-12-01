// fsm_reg_read  entry=00102bc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_reg_read(long param_1,undefined8 param_2,undefined2 *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined2 local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c[0] = 0;
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = fsm_i2c_reg_read(param_1,param_2,local_3c);
    if (iVar1 != 0) {
      local_3c[0] = 0;
      printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),(uint)param_2 & 0xff,0,
             iVar1);
    }
    if (param_3 != (undefined2 *)0x0) {
      *param_3 = local_3c[0];
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

