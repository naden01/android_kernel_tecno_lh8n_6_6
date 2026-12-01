// fsm_check_spkcoef  entry=00101670

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_check_spkcoef(long param_1)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  short local_30 [2];
  short local_2c [2];
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  if (param_1 != 0) {
    if ((char)*(byte *)(param_1 + 0x2e6) < '\0') {
      iVar1 = 0;
      goto LAB_00101708;
    }
    if ((*(byte *)(param_1 + 0x2e6) & 0x60) == 0) {
      local_2c[0] = 0;
      iVar1 = fsm_i2c_reg_read(param_1,8,local_2c);
      if (iVar1 != 0) {
        local_2c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),8,0,iVar1);
      }
      if (local_2c[0] != 0x10) goto LAB_00101708;
    }
    else {
      local_30[0] = 0;
      iVar1 = fsm_i2c_reg_read(param_1,0x14,local_30);
      if (iVar1 != 0) {
        local_30[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),0x14,0,iVar1);
      }
      if (local_30[0] != 0) goto LAB_00101708;
    }
  }
  iVar1 = -0x16;
LAB_00101708:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

