// fsm_get_rstrim  entry=00101d00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_get_rstrim(long param_1)

{
  short sVar1;
  byte bVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  short local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  if (param_1 == 0) {
    uVar6 = 0xffffffea;
  }
  else {
    bVar2 = *(byte *)(param_1 + 0x2e6);
    if (bVar2 < 0x40) {
      uVar8 = 0xffffffe6;
      if ((bVar2 & 0x20) != 0) {
        uVar8 = 7;
      }
      if (*(short *)(param_1 + 0x2e0) == 0) {
        uVar7 = 0xb;
        if ((bVar2 & 0xa0) != 0) {
          uVar7 = 0x1f;
        }
        iVar4 = fsm_i2c_reg_write(param_1,uVar7,0xca91);
        if (iVar4 != 0) {
          printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar7,0xca91,iVar4);
        }
        local_3c[0] = 0;
        iVar4 = fsm_i2c_reg_read(param_1,uVar8,local_3c);
        if (iVar4 != 0) {
          local_3c[0] = 0;
          printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar8 & 0xff,0,iVar4)
          ;
        }
        sVar3 = local_3c[0];
        uVar7 = 0xb;
        if ((*(byte *)(param_1 + 0x2e6) & 0xa0) != 0) {
          uVar7 = 0x1f;
        }
        iVar5 = fsm_i2c_reg_write(param_1,uVar7,0);
        if (iVar5 != 0) {
          printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar7,0,iVar5);
        }
        uVar6 = 0;
        sVar1 = 0x8f;
        if (sVar3 != 0 && iVar4 == 0) {
          sVar1 = sVar3;
        }
        *(short *)(param_1 + 0x2e0) = sVar1;
      }
      else {
        uVar6 = 0;
      }
    }
    else {
      uVar6 = 0;
      *(undefined2 *)(param_1 + 0x2e0) = 0;
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}

