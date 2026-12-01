// aw862xx_get_lra_resistance  entry=00108f14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_lra_resistance(long param_1)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  undefined *puVar5;
  undefined8 uVar6;
  long lVar7;
  uint uVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_60 [4];
  undefined1 local_5c [4];
  undefined2 local_58;
  undefined6 uStack_56;
  undefined1 *local_50;
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_60[0] = 0;
  aw862xx_play_stop();
  local_5c[0] = 0x49;
  lVar7 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  local_40 = local_60;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar4 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
LAB_00109204:
    printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar4 != 2) {
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
    goto LAB_00109204;
  }
  bVar3 = local_60[0];
  haptic_nv_i2c_write_bits(param_1,0x49,0xfffffff8,*(undefined4 *)(param_1 + 0x6f8));
  uVar1 = *(uint *)(param_1 + 0x6f8);
  if (7 < (uVar1 & 0xff)) {
    printk(&DAT_00117e8c,"haptic_nv",0x4ad,"aw862xx_get_lra_resistance");
    goto LAB_0010916c;
  }
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,8);
  aw862xx_play_stop(param_1);
  usleep_range(2000,0x9c4);
  haptic_nv_i2c_write_bits(param_1,0x44,0xffffffbf,0);
  haptic_nv_i2c_write_bits(param_1,0x51,0xffffffef,0x10);
  haptic_nv_i2c_write_bits(param_1,0x52,0xfffffffe,1);
  usleep_range(3000,0xdac);
  local_5c[0] = 0x53;
  lVar7 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  local_40 = local_60;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar4 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
LAB_00109274:
    printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar4 != 2) {
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
    goto LAB_00109274;
  }
  local_5c[0] = 0x57;
  lVar7 = *(long *)(param_1 + 0x370);
  uVar1 = *(uint *)(&DAT_0011b1e0 + (long)(char)uVar1 * 4);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  uVar8 = (uint)local_60[0];
  local_40 = local_60;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar4 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
LAB_0010929c:
    printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
  }
  else if (iVar4 != 2) {
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
    goto LAB_0010929c;
  }
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = ((uVar8 << 2 | local_60[0] & 3) * 0x108d8) / uVar1;
  }
  *(uint *)(param_1 + 0x54) = uVar2 * 10;
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,0);
  haptic_nv_i2c_write_bits(param_1,0x49,0xfffffff8,bVar3 & 7);
LAB_0010916c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

