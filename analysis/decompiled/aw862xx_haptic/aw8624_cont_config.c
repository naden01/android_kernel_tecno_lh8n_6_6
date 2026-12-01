// aw8624_cont_config  entry=00102098

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_cont_config(long param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  byte bVar9;
  undefined1 uVar10;
  ushort uVar11;
  undefined2 uVar12;
  uint uVar13;
  int iVar14;
  undefined1 *puVar15;
  undefined *puVar16;
  undefined2 *puVar17;
  undefined8 uVar18;
  char *pcVar19;
  uint uVar20;
  long lVar21;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_90 [4];
  undefined1 local_8c [4];
  undefined2 local_88;
  undefined6 uStack_86;
  undefined1 *local_80;
  undefined2 local_78;
  undefined6 uStack_76;
  undefined1 *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  printk(&DAT_00117f6f,"haptic_nv",0x173,"aw8624_cont_config");
  puVar1 = (undefined4 *)(param_1 + 0x650);
  if (*(char *)(param_1 + 7) != '\x03') {
    puVar1 = (undefined4 *)(param_1 + 0x654);
  }
  uVar2 = *puVar1;
  puVar15 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar15 = 0x39;
  puVar15[1] = (char)uVar2;
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar15,2,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x39);
  }
  kfree(puVar15);
  haptic_nv_i2c_write_bits(param_1,4,0xfffffffe,0);
  local_90[0] = 0;
  local_8c[0] = 2;
  lVar21 = *(long *)(param_1 + 0x370);
  local_80 = local_8c;
  _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar21 + 2));
  _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar21 + 2));
  local_70 = local_90;
  iVar14 = i2c_transfer(*(undefined8 *)(lVar21 + 0x18),&local_88,2);
  if (iVar14 < 0) {
    puVar16 = &DAT_0011a4f1;
    uVar18 = 0x6b;
LAB_00102224:
    printk(puVar16,"haptic_nv",uVar18,"haptic_nv_i2c_reads",local_8c[0]);
  }
  else if (iVar14 != 2) {
    puVar16 = &DAT_0011a298;
    uVar18 = 0x6f;
    goto LAB_00102224;
  }
  printk(&DAT_0011a77d,"haptic_nv",0x9b,"aw8624_interrupt_clear",local_90[0]);
  haptic_nv_i2c_write_bits(param_1,3,0xffffffdf,0);
  aw8624_play_mode(param_1,3);
  iVar14 = *(int *)(param_1 + 0x50);
  if (iVar14 == 0) {
    iVar14 = *(int *)(param_1 + 0x558);
    uVar20 = *(uint *)(param_1 + 0x5dc);
    if ((iVar14 == 0) || (uVar20 == 0)) {
      puVar16 = &DAT_00117a33;
      pcVar19 = "aw8624_set_f0_preset";
      uVar18 = 0x15a;
      goto LAB_001026c8;
    }
    uVar20 = uVar20 * iVar14;
  }
  else {
    if (*(int *)(param_1 + 0x5dc) == 0) {
      puVar16 = &DAT_00117a33;
      pcVar19 = "aw8624_set_f0_preset";
      uVar18 = 0x15a;
      uVar20 = 0;
      goto LAB_001026c8;
    }
    uVar20 = *(int *)(param_1 + 0x5dc) * iVar14;
  }
  uVar13 = 0;
  if (uVar20 != 0) {
    uVar13 = 1000000000 / uVar20;
  }
  puVar15 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar15 = 0x49;
  *(ushort *)(puVar15 + 1) = (ushort)(uVar13 >> 8) & 0xff | (ushort)(uVar13 << 8);
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar15,3,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x49);
  }
  kfree(puVar15);
  haptic_nv_i2c_write_bits(param_1,0x2b,0xffffff1f,0xe0);
  iVar14 = *(int *)(param_1 + 0x5e0);
  iVar3 = *(int *)(param_1 + 0x5e4);
  bVar9 = *(byte *)(param_1 + 0x5e8);
  iVar4 = *(int *)(param_1 + 0x5ec);
  iVar5 = *(int *)(param_1 + 0x5f0);
  iVar6 = *(int *)(param_1 + 0x5f4);
  iVar7 = *(int *)(param_1 + 0x5f8);
  iVar8 = *(int *)(param_1 + 0x5fc);
  puVar15 = (undefined1 *)__kmalloc(5,0xcc0);
  *puVar15 = 0x32;
  *(uint *)(puVar15 + 1) =
       iVar7 << 0x1b | iVar6 << 0x18 | iVar8 << 0x1e | (iVar3 << 0x17 | iVar5 << 0x10) & 0xff0000U |
       (iVar14 << 0xf | iVar4 << 8) & 0xff00U | (uint)bVar9;
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar15,5,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x32);
  }
  kfree(puVar15);
  puVar17 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar17 = 0x8848;
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar17,2,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x48);
  }
  kfree(puVar17);
  uVar11 = *(ushort *)(param_1 + 0x5d0);
  puVar15 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar15 = 0x4b;
  *(ushort *)(puVar15 + 1) = uVar11 >> 8 | uVar11 << 8;
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar15,3,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x4b);
  }
  kfree(puVar15);
  haptic_nv_i2c_write_bits(param_1,0x78,0xfffffff0,*(undefined4 *)(param_1 + 0x5d8));
  puVar17 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar17 = 0x1f7a;
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar17,2,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x7a);
  }
  kfree(puVar17);
  uVar10 = *(undefined1 *)(param_1 + 0x568);
  uVar12 = *(undefined2 *)(param_1 + 0x56c);
  puVar15 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar15 = 0x7b;
  *(short *)(puVar15 + 1) = (short)CONCAT21(uVar12,uVar10);
  iVar14 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar15,3,0);
  if (iVar14 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x7b);
  }
  kfree(puVar15);
  printk(&DAT_0011b031,"haptic_nv",0xe9,"aw8624_play_go",1);
  haptic_nv_i2c_write_bits(param_1,5,0xfffffffe,1);
  uVar18 = ktime_get();
  *(undefined8 *)(param_1 + 0x270) = uVar18;
  local_90[0] = 0;
  local_8c[0] = 0x47;
  lVar21 = *(long *)(param_1 + 0x370);
  local_80 = local_8c;
  _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar21 + 2));
  _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar21 + 2));
  local_70 = local_90;
  iVar14 = i2c_transfer(*(undefined8 *)(lVar21 + 0x18),&local_88,2);
  if (iVar14 < 0) {
    puVar16 = &DAT_0011a4f1;
    uVar18 = 0x6b;
LAB_001026a0:
    printk(puVar16,"haptic_nv",uVar18,"haptic_nv_i2c_reads",local_8c[0]);
  }
  else if (iVar14 != 2) {
    puVar16 = &DAT_0011a298;
    uVar18 = 0x6f;
    goto LAB_001026a0;
  }
  uVar20 = (uint)local_90[0];
  puVar16 = &DAT_0011b064;
  pcVar19 = "aw8624_play_go";
  uVar18 = 0xfe;
  iVar14 = 0x47;
LAB_001026c8:
  printk(puVar16,"haptic_nv",uVar18,pcVar19,iVar14,uVar20);
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

