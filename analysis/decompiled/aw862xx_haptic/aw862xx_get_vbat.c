// aw862xx_get_vbat  entry=00108c38

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_vbat(long param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 uVar5;
  long lVar6;
  uint uVar7;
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
  printk(&DAT_00117f6f,"haptic_nv",0x19b,"aw862xx_get_vbat");
  aw862xx_play_stop(param_1);
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,8);
  haptic_nv_i2c_write_bits(param_1,0x52,0xfffffffd,2);
  usleep_range(2000,0x9c4);
  local_4c[0] = 0x55;
  lVar6 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar6 + 2));
  local_30 = local_50;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_48,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
LAB_00108d64:
    printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar3 != 2) {
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
    goto LAB_00108d64;
  }
  local_4c[0] = 0x57;
  lVar6 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar6 + 2));
  uVar7 = (uint)local_50[0];
  local_30 = local_50;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_48,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto LAB_00108e18;
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00108e18:
  uVar2 = uVar7 << 2 | local_50[0] >> 4 & 3;
  uVar1 = uVar2 * 0x17d4;
  uVar7 = uVar1 >> 10;
  *(uint *)(param_1 + 0x58) = uVar7;
  if (0x4653ff < uVar1) {
    *(undefined4 *)(param_1 + 0x58) = 0x1194;
    printk(&DAT_0011a47f,"haptic_nv",0x1ab,"aw862xx_get_vbat",0x1194);
    uVar7 = *(uint *)(param_1 + 0x58);
  }
  if (uVar7 < 3000) {
    *(undefined4 *)(param_1 + 0x58) = 3000;
    printk(&DAT_0011909d,"haptic_nv",0x1af,"aw862xx_get_vbat",3000);
    uVar7 = *(uint *)(param_1 + 0x58);
  }
  printk(&DAT_00117435,"haptic_nv",0x1b1,"aw862xx_get_vbat",uVar7,uVar2);
  haptic_nv_i2c_write_bits(param_1,0x43,0xfffffff7,0);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

