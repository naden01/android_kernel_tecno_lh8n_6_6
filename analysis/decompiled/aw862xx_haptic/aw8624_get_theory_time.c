// aw8624_get_theory_time  entry=00104c18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw8624_get_theory_time(long param_1)

{
  uint uVar1;
  byte bVar2;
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
  
  local_30 = local_50;
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_50[0] = 0;
  local_4c[0] = 0x2e;
  lVar6 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar6 + 2));
  iVar3 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_48,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto LAB_00104cec;
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00104cec:
  bVar2 = local_50[0] >> 5 & 3;
  uVar7 = 24000;
  if (bVar2 != 2) {
    uVar7 = 48000;
  }
  uVar1 = 12000;
  if (bVar2 != 3) {
    uVar1 = uVar7;
  }
  uVar7 = 0;
  if (uVar1 != 0) {
    uVar7 = *(uint *)(param_1 + 0x6c) / uVar1;
  }
  printk(&DAT_00119663,"haptic_nv",0x3ba,"aw8624_get_theory_time",*(undefined8 *)(param_1 + 0xa0),
         uVar7 * 1000000);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar7 * 1000000;
}

