// fsm_reg_update  entry=00102ea4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_reg_update(long param_1,ulong param_2,uint param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_3c[0] = 0;
  iVar1 = fsm_reg_multiread(param_1,param_2,local_3c);
  if (iVar1 == 0) {
    if ((uint)local_3c[0] == (param_3 & 0xffff)) {
      iVar1 = 0;
      goto LAB_00102f6c;
    }
    if (param_1 == 0) {
      iVar1 = -0x16;
    }
    else {
      iVar1 = fsm_i2c_reg_write(param_1,param_2 & 0xffffffff,param_3);
      if (iVar1 == 0) goto LAB_00102f6c;
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),(uint)param_2 & 0xff,
             param_3 & 0xffff,iVar1);
    }
  }
  printk(&DAT_00109092,"fsm_reg_update",*(undefined1 *)(param_1 + 0x2c9),(uint)param_2 & 0xff,iVar1)
  ;
LAB_00102f6c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

