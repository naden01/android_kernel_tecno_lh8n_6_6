// aw8624_get_vbat  entry=00103e98

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_get_vbat(long param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_50 [4];
  undefined1 local_4c [4];
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  undefined2 local_38;
  undefined6 uStack_36;
  undefined1 *local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_50[0] = 0;
  aw8624_play_stop();
  haptic_nv_i2c_write_bits(param_1,4,0xffffffdf,0x20);
  haptic_nv_i2c_write_bits(param_1,0x5f,0xfffffffd,2);
  usleep_range(2000,0x9c4);
  local_4c[0] = 0x62;
  lVar4 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar4 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar4 + 2));
  local_30 = local_50;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar4 + 0x18),&local_48,2);
  if (iVar1 < 0) {
    puVar2 = &DAT_0011a4f1;
    uVar3 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_00103fa4;
    puVar2 = &DAT_0011a298;
    uVar3 = 0x6f;
  }
  printk(puVar2,"haptic_nv",uVar3,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00103fa4:
  *(uint *)(param_1 + 0x58) = (uint)local_50[0] * 0x17d4 >> 8;
  printk(&DAT_00117a02,"haptic_nv",0x13f,"aw8624_get_vbat");
  haptic_nv_i2c_write_bits(param_1,4,0xffffffdf,0);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

