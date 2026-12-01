// aw862xx_get_theory_time  entry=00109bec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aw862xx_get_theory_time(long param_1)

{
  uint uVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  uint uVar6;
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
  local_4c[0] = 0x44;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar2 == 2) goto LAB_00109cc0;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00109cc0:
  uVar6 = 24000;
  if ((local_50[0] & 3) != 0) {
    uVar6 = 12000;
  }
  uVar1 = 48000;
  if ((local_50[0] & 3) != 1) {
    uVar1 = uVar6;
  }
  uVar6 = 0;
  if (uVar1 != 0) {
    uVar6 = *(uint *)(param_1 + 0x6c) / uVar1;
  }
  printk(&DAT_00119663,"haptic_nv",0x4f8,"aw862xx_get_theory_time",*(undefined8 *)(param_1 + 0xa0),
         uVar6 * 1000000);
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar6 * 1000000;
}

