// aw8624_misc_para_init  entry=001028f8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_misc_para_init(long param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_60;
  byte local_54 [4];
  byte local_50 [4];
  undefined1 local_4c [4];
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  undefined2 local_38;
  undefined6 uStack_36;
  byte *local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_50[0] = 0;
  local_54[0] = 0;
  local_60 = 0;
  local_4c[0] = 0x55;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_54;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00102e38:
    printk(&DAT_0011a3f6,"haptic_nv",0x1e4,"aw8624_misc_para_init",iVar1);
  }
  else {
    if (iVar1 != 2) {
      printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",local_4c[0]);
      iVar1 = -6;
      goto LAB_00102e38;
    }
    if ((local_54[0] & 1) == 0) {
      iVar1 = 2;
      goto LAB_00102e38;
    }
    *(undefined1 *)(param_1 + 8) = 1;
  }
  local_4c[0] = 0x3b;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_50;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_00102e04:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar1 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_00102e04;
  }
  *(uint *)(param_1 + 0x2c) = (uint)local_50[0];
  local_4c[0] = 7;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x80001,*(undefined2 *)(lVar5 + 2));
  local_30 = (byte *)&local_60;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_00102a6c;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00102a6c:
  *(uint *)(param_1 + 0x34) = (byte)local_60 & 0x7f;
  *(undefined8 *)(param_1 + 0xe) = local_60;
  haptic_nv_i2c_write_bits(param_1,0x5d,0xffffff7f,0x80);
  haptic_nv_i2c_write_bits(param_1,0x38,0xffffffdf,0x20);
  local_50[0] = (byte)*(undefined4 *)(param_1 + 0x650);
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x39;
  puVar2[1] = local_50[0];
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x39);
  }
  kfree(puVar2);
  local_50[0] = 0;
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x4f;
  puVar2[1] = local_50[0];
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x4f);
  }
  kfree(puVar2);
  haptic_nv_i2c_write_bits(param_1,0x31,0xffffff0f,0);
  local_60 = CONCAT62(local_60._2_6_,
                      *(ushort *)(param_1 + 0x5d4) >> 8 | *(ushort *)(param_1 + 0x5d4) << 8);
  puVar2 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar2 = 0x72;
  *(undefined2 *)(puVar2 + 1) = (undefined2)local_60;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,3,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x72);
  }
  kfree(puVar2);
  local_50[0] = (byte)*(undefined4 *)(param_1 + 0x564);
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x4d;
  puVar2[1] = local_50[0];
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x4d);
  }
  kfree(puVar2);
  uVar4 = local_60;
  local_60._0_2_ =
       CONCAT11((char)*(undefined4 *)(param_1 + 0x644),(char)*(undefined4 *)(param_1 + 0x640));
  local_60._4_4_ = SUB84(uVar4,4);
  local_60._0_4_ =
       CONCAT13((char)*(undefined4 *)(param_1 + 0x64c),
                CONCAT12((char)*(undefined4 *)(param_1 + 0x648),(undefined2)local_60));
  puVar2 = (undefined1 *)__kmalloc(5,0xcc0);
  *puVar2 = 0x74;
  *(undefined4 *)(puVar2 + 1) = (undefined4)local_60;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,5,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x74);
  }
  kfree(puVar2);
  haptic_nv_i2c_write_bits(param_1,0x2e,0xffffff9f,0x40);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

