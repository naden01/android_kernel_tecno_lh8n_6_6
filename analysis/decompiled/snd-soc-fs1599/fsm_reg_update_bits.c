// fsm_reg_update_bits  entry=00100ff8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint fsm_reg_update_bits(long param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_4c [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  uVar4 = 0xffffffea;
  local_48 = ___stack_chk_guard;
  local_4c[0] = 0;
  if ((param_1 != 0) && (param_2 != (ushort *)0x0)) {
    uVar1 = *param_2;
    if ((uVar1 < 0x1000) || ((uVar1 & 0xf00) != 0xf00)) {
      if ((uVar1 < 0xf000) || ((uVar1 & 0xf00) != 0)) {
        uVar2 = param_2[1];
        uVar3 = uVar1 >> 8 & 0xf;
        uVar4 = ~(-1 << (ulong)((uVar1 >> 0xc) + 1)) << (ulong)uVar3;
        uVar5 = fsm_reg_multiread(param_1,uVar1,local_4c);
        uVar3 = (uint)local_4c[0] & (uVar4 ^ 0xffffffff) |
                (uint)uVar2 << (ulong)uVar3 & uVar4 & 0xffff;
        local_4c[0] = (ushort)uVar3;
        uVar4 = fsm_i2c_reg_write(param_1,uVar1,uVar3);
        if (uVar4 != 0) {
          printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar1 & 0xff,uVar3,
                 uVar4);
        }
        uVar4 = uVar4 | uVar5;
      }
      else {
        uVar2 = param_2[1];
        uVar4 = fsm_i2c_reg_write(param_1,uVar1,uVar2);
        if (uVar4 != 0) {
          printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar1 & 0xff,uVar2,
                 uVar4);
        }
      }
    }
    else {
      uVar4 = fsm_reg_case(param_1);
    }
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4;
}

