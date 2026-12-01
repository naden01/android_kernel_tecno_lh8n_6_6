// fsm_set_bf  entry=00102994

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_set_bf(long param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_4c [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  if (param_1 == 0) {
    iVar3 = -0x16;
  }
  else {
    uVar1 = param_2 >> 0xc & 0xf;
    if (uVar1 == 0xf) {
      iVar3 = fsm_i2c_reg_write(param_1,param_2,param_3);
      if (iVar3 != 0) {
        printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),param_2 & 0xff,
               param_3 & 0xffff,iVar3);
      }
    }
    else {
      local_4c[0] = 0;
      iVar3 = fsm_i2c_reg_read(param_1,param_2,local_4c);
      if (iVar3 == 0) {
        uVar2 = param_2 >> 8 & 0xf;
        uVar1 = (uint)local_4c[0] & (~(-1 << (ulong)(uVar1 + 1)) << (ulong)uVar2 ^ 0xffffffffU);
        param_3 = param_3 << (ulong)uVar2;
        if ((uint)local_4c[0] == (uVar1 | param_3 & 0xffff)) {
          iVar3 = 0;
          goto LAB_00102a90;
        }
        iVar3 = fsm_i2c_reg_write(param_1,param_2,uVar1 | param_3);
        if (iVar3 == 0) goto LAB_00102a90;
        printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),param_2 & 0xff,
               uVar1 | param_3 & 0xffff,iVar3);
        puVar4 = &DAT_00109693;
      }
      else {
        local_4c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),param_2 & 0xff,0,iVar3)
        ;
        puVar4 = &DAT_00109980;
      }
      printk(puVar4,"fsm_set_bf",param_2 & 0xffff);
    }
  }
LAB_00102a90:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}

