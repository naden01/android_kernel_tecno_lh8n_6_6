// aw8624_get_lra_resistance  entry=0010401c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_get_lra_resistance(long param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_58 [4];
  undefined1 local_54 [4];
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
  local_58[0] = 0;
  local_4c[0] = 0x38;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_54;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_00104380:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar1 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_00104380;
  }
  local_4c[0] = 0x5e;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_58;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_001043a8:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar1 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_001043a8;
  }
  aw8624_play_stop(param_1);
  haptic_nv_i2c_write_bits(param_1,4,0xffffffdf,0x20);
  haptic_nv_i2c_write_bits(param_1,0x38,0xfffffffe,1);
  haptic_nv_i2c_write_bits(param_1,0x5e,0xffffff1f,0x60);
  haptic_nv_i2c_write_bits(param_1,0x5f,0xffffffbe,0x41);
  usleep_range(3000,0xdac);
  local_4c[0] = 0x60;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_50;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_001041d4;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
LAB_001041d4:
  *(uint *)(param_1 + 0x54) = (uint)local_50[0] * 0x12a;
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x5e;
  puVar2[1] = local_58[0];
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x5e);
  }
  kfree(puVar2);
  puVar2 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x38;
  puVar2[1] = local_54[0];
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x38);
  }
  kfree(puVar2);
  haptic_nv_i2c_write_bits(param_1,4,0xffffffdf,0);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

