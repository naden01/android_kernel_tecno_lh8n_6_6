// fsm_reg_multiread  entry=001012b4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fsm_reg_multiread(long param_1,uint param_2,short *param_3)

{
  bool bVar1;
  int iVar2;
  short sVar3;
  undefined8 *in_x18;
  int iVar4;
  int iVar5;
  undefined8 unaff_x30;
  short local_6c [2];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  if (param_1 == 0) {
    iVar2 = -0x16;
  }
  else {
    iVar5 = 1;
    sVar3 = 0;
    do {
      iVar4 = iVar5;
      if (iVar5 < 6) {
        iVar4 = 5;
      }
      while( true ) {
        local_6c[0] = 0;
        iVar2 = fsm_i2c_reg_read(param_1,param_2,local_6c);
        if (iVar2 == 0) break;
        local_6c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),param_2 & 0xff,0,iVar2)
        ;
        iVar5 = iVar5 + 1;
        if (iVar4 + 1 == iVar5) {
          printk(&DAT_0010a0d9,"fsm_reg_multiread",*(undefined1 *)(param_1 + 0x2c9),param_2 & 0xff,0
                 ,iVar2);
          sVar3 = 0;
          goto joined_r0x001013bc;
        }
      }
      if ((1 < iVar5) && (local_6c[0] == sVar3)) {
        iVar2 = 0;
        goto joined_r0x001013bc;
      }
      bVar1 = iVar5 < 5;
      iVar5 = iVar5 + 1;
      sVar3 = local_6c[0];
    } while (bVar1);
    iVar2 = 0;
joined_r0x001013bc:
    if (param_3 != (short *)0x0) {
      *param_3 = sVar3;
    }
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

