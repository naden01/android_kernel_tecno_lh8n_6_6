// aw862xx_misc_para_init  entry=001074d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_misc_para_init(long param_1)

{
  uint uVar1;
  ulong uVar2;
  int iVar3;
  undefined *puVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined8 uVar7;
  long lVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_68;
  byte local_60 [4];
  undefined1 local_5c [4];
  undefined8 local_58;
  undefined1 *local_50;
  undefined8 local_48;
  byte *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_60[0] = 0;
  local_68 = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x207,"aw862xx_misc_para_init");
  local_5c[0] = 10;
  lVar8 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar8 + 2));
  local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar8 + 2));
  local_40 = local_60;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar8 + 0x18),&local_58,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar7 = 0x6b;
LAB_001075c8:
    printk(puVar4,"haptic_nv",uVar7,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar3 != 2) {
    puVar4 = &DAT_0011a298;
    uVar7 = 0x6f;
    goto LAB_001075c8;
  }
  *(uint *)(param_1 + 0x34) = local_60[0] & 0x7f;
  local_5c[0] = 7;
  lVar8 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar8 + 2));
  local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar8 + 2));
  local_40 = local_60;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar8 + 0x18),&local_58,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar7 = 0x6b;
LAB_0010767c:
    printk(puVar4,"haptic_nv",uVar7,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar3 != 2) {
    puVar4 = &DAT_0011a298;
    uVar7 = 0x6f;
    goto LAB_0010767c;
  }
  *(uint *)(param_1 + 0x2c) = (uint)local_60[0];
  printk(&DAT_0011abb0,"haptic_nv",0x20f,"aw862xx_misc_para_init",local_60[0],
         *(undefined4 *)(param_1 + 0x34));
  local_5c[0] = 10;
  lVar8 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar8 + 2));
  local_48 = CONCAT62(0x80001,*(undefined2 *)(lVar8 + 2));
  local_40 = (byte *)&local_68;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar8 + 0x18),&local_58,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar7 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto LAB_00107758;
    puVar4 = &DAT_0011a298;
    uVar7 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar7,"haptic_nv_i2c_reads",local_5c[0]);
LAB_00107758:
  *(undefined8 *)(param_1 + 0xe) = local_68;
  haptic_nv_i2c_write_bits(param_1,0x58,0xffffffbf,0x40);
  haptic_nv_i2c_write_bits(param_1,0x49,0xffffffbf,0x40);
  uVar7 = local_68;
  local_68._0_2_ =
       CONCAT11((char)*(undefined4 *)(param_1 + 0x70c),(char)*(undefined4 *)(param_1 + 0x708));
  local_68._4_4_ = SUB84(uVar7,4);
  local_68._0_4_ =
       CONCAT13((char)*(undefined4 *)(param_1 + 0x714),
                CONCAT12((char)*(undefined4 *)(param_1 + 0x710),(undefined2)local_68));
  puVar5 = (undefined1 *)__kmalloc(5,0xcc0);
  *puVar5 = 0x45;
  *(undefined4 *)(puVar5 + 1) = (undefined4)local_68;
  iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,5,0);
  if (iVar3 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x45);
  }
  kfree(puVar5);
  if (*(int *)(param_1 + 0x6f8) == 0) {
    printk(&DAT_0011a82d,"haptic_nv",0x226,"aw862xx_misc_para_init");
    iVar3 = *(int *)(param_1 + 0x564);
  }
  else {
    haptic_nv_i2c_write_bits(param_1,0x49,0xfffffff8);
    iVar3 = *(int *)(param_1 + 0x564);
  }
  if ((iVar3 == 0) || (uVar1 = *(uint *)(param_1 + 0x6f0), uVar1 == 0)) {
    printk(&DAT_0011a213,"haptic_nv",0x235,"aw862xx_misc_para_init");
    printk(&DAT_00118089,"haptic_nv",0x237,"aw862xx_misc_para_init",*(undefined4 *)(param_1 + 0x6f0)
          );
  }
  else {
    uVar2 = (ulong)local_68 >> 0x10;
    local_68._2_6_ = (undefined6)uVar2;
    local_68._0_2_ = CONCAT11((char)uVar1,(char)iVar3);
    haptic_nv_i2c_write_bits(param_1,0x24,0xffffff00,uVar1 | iVar3 << 4);
  }
  *(uint *)(param_1 + 0x56c) = (uint)(*(int *)(param_1 + 0x55c) * 0x7c6) / 61000;
  printk(&DAT_00118467,"haptic_nv",0x23b,"aw862xx_misc_para_init");
  if (0x7f < *(uint *)(param_1 + 0x56c)) {
    printk(&DAT_0011abdb,"haptic_nv",0x23e,"aw862xx_misc_para_init",*(uint *)(param_1 + 0x56c),0x7f)
    ;
    *(undefined4 *)(param_1 + 0x56c) = 0x7f;
  }
  if (*(int *)(param_1 + 0x28) - 1U < 3) {
    printk(&DAT_00117f6f,"haptic_nv",0xf2,"aw8622x_config");
    haptic_nv_i2c_write_bits(param_1,0x2d,0xffffffef,0x10);
    haptic_nv_i2c_write_bits(param_1,0x2d,0xffffffdf,0x20);
    haptic_nv_i2c_write_bits(param_1,8,0xfffffffb,(ulong)*(byte *)(param_1 + 0x54c) << 2);
    haptic_nv_i2c_write_bits(param_1,0x3a,0xffffffe7,0x10);
    haptic_nv_i2c_write_bits(param_1,0x77,0xffffff3f,0xc0);
    iVar3 = *(int *)(param_1 + 0x6e8);
    if (iVar3 == 0) {
      printk(&DAT_0011a240,"haptic_nv",0x100,"aw8622x_config");
      iVar3 = *(int *)(param_1 + 0x6f4);
    }
    else {
      puVar5 = (undefined1 *)__kmalloc(2,0xcc0);
      *puVar5 = 0x21;
      puVar5[1] = (char)iVar3;
      iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar5,2,0);
      if (iVar3 < 0) {
        printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x21);
      }
      kfree(puVar5);
      iVar3 = *(int *)(param_1 + 0x6f4);
    }
    if (iVar3 == 0) {
      printk(&DAT_00117240,"haptic_nv",0x107,"aw8622x_config");
    }
    else {
      haptic_nv_i2c_write_bits(param_1,0x1c,0xfffffff0);
    }
  }
  else if (*(int *)(param_1 + 0x28) == 4) {
    printk(&DAT_00117f6f,"haptic_nv",0xe5,"aw86214_config");
    haptic_nv_i2c_write_bits(param_1,0x2d,0xffffffdf,0);
    haptic_nv_i2c_write_bits(param_1,0x2d,0xffffffef,0x10);
    haptic_nv_i2c_write_bits(param_1,8,0xfffffffb,4);
    puVar6 = (undefined2 *)__kmalloc(2,0xcc0);
    *puVar6 = 0x21;
    iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar6,2,0);
    if (iVar3 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x21);
    }
    kfree(puVar6);
  }
  haptic_nv_i2c_write_bits(param_1,0x44,0xfffffffc,2);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

