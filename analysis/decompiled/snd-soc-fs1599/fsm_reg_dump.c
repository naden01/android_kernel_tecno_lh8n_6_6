// fsm_reg_dump  entry=001031f4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_reg_dump(long param_1)

{
  undefined2 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  undefined4 uVar16;
  undefined8 *in_x18;
  uint uVar17;
  undefined8 unaff_x30;
  undefined1 uStack0000000000000000;
  undefined2 local_7c [2];
  undefined8 local_78;
  undefined8 local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_78 = 0;
  local_70 = 0;
  if (param_1 == 0) {
    uVar15 = 0xffffffea;
  }
  else {
    uVar16 = 0xb;
    if ((*(byte *)(param_1 + 0x2e6) & 0xa0) != 0) {
      uVar16 = 0x1f;
    }
    uVar6 = fsm_i2c_reg_write(param_1,uVar16,0xca91);
    if (uVar6 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar16,0xca91,uVar6);
    }
    uVar17 = 0;
    uVar15 = 0xfffffff8;
    do {
      local_7c[0] = 0;
      uVar7 = fsm_i2c_reg_read(param_1,uVar17,local_7c);
      if (uVar7 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar15 + 8,0,uVar7);
      }
      local_78 = CONCAT62(local_78._2_6_,local_7c[0]);
      local_7c[0] = 0;
      uVar8 = fsm_i2c_reg_read(param_1,uVar17 | 1,local_7c);
      if (uVar8 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 1,0,
               uVar8);
      }
      local_78._0_4_ = CONCAT22(local_7c[0],(undefined2)local_78);
      local_7c[0] = 0;
      uVar9 = fsm_i2c_reg_read(param_1,uVar17 | 2,local_7c);
      if (uVar9 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 2,0,
               uVar9);
      }
      if (((ulong)&local_78 | 4) != 0) {
        local_78._0_6_ = CONCAT24(local_7c[0],(undefined4)local_78);
      }
      local_7c[0] = 0;
      uVar10 = fsm_i2c_reg_read(param_1,uVar17 | 3,local_7c);
      if (uVar10 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 3,0,
               uVar10);
      }
      local_78 = CONCAT26(local_7c[0],(undefined6)local_78);
      local_7c[0] = 0;
      uVar11 = fsm_i2c_reg_read(param_1,uVar17 | 4,local_7c);
      if (uVar11 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 4,0,
               uVar11);
      }
      if (&uStack0000000000000000 != (undefined1 *)0x70) {
        local_70 = CONCAT62(local_70._2_6_,local_7c[0]);
      }
      local_7c[0] = 0;
      uVar12 = fsm_i2c_reg_read(param_1,uVar17 | 5,local_7c);
      if (uVar12 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 5,0,
               uVar12);
      }
      local_70._0_4_ = CONCAT22(local_7c[0],(undefined2)local_70);
      local_7c[0] = 0;
      uVar13 = fsm_i2c_reg_read(param_1,uVar17 | 6,local_7c);
      if (uVar13 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 6,0,
               uVar13);
      }
      if (&uStack0000000000000000 != (undefined1 *)0x6c) {
        local_70._0_6_ = CONCAT24(local_7c[0],(undefined4)local_70);
      }
      local_7c[0] = 0;
      uVar14 = fsm_i2c_reg_read(param_1,uVar17 | 7,local_7c);
      if (uVar14 != 0) {
        local_7c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),uVar17 & 0xff | 7,0,
               uVar14);
      }
      uVar2 = local_70;
      local_70 = CONCAT26(local_7c[0],(undefined6)local_70);
      uVar3 = local_70;
      local_70._0_2_ = (undefined2)uVar2;
      uVar1 = (undefined2)local_70;
      local_70._2_2_ = SUB82(uVar2,2);
      uVar4 = local_70._2_2_;
      local_70._4_2_ = SUB82(uVar2,4);
      uVar5 = local_70._4_2_;
      uVar6 = uVar7 | uVar6 | uVar8 | uVar9 | uVar10 | uVar11 | uVar12 | uVar13 | uVar14;
      local_70 = uVar3;
      printk(&DAT_00109d03,"fsm_reg_dump",*(undefined1 *)(param_1 + 0x2c9),uVar15 + 8,
             local_78 & 0xffff,local_78._2_2_,local_78._4_2_,local_78._6_2_,uVar1,uVar4,uVar5,
             local_7c[0]);
      uVar15 = uVar15 + 8;
      uVar17 = uVar17 + 8;
    } while (uVar15 < 0xe8);
    uVar16 = 0xb;
    if ((*(byte *)(param_1 + 0x2e6) & 0xa0) != 0) {
      uVar16 = 0x1f;
    }
    uVar15 = fsm_i2c_reg_write(param_1,uVar16,0);
    if (uVar15 != 0) {
      printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)(param_1 + 0x2c9),uVar16,0,uVar15);
    }
    uVar15 = uVar15 | uVar6;
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar15);
  }
  return;
}

