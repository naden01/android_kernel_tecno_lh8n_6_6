// aw8624_judge_rtp_going  entry=00104944

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_judge_rtp_going(long param_1)

{
  char cVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_54 [4];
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
  local_54[0] = '\0';
  local_4c[0] = 4;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_50;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_00104ae0:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar2 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_00104ae0;
  }
  local_4c[0] = 0x47;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = (byte *)local_54;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar2 == 2) goto LAB_00104a34;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00104a34:
  cVar1 = '\0';
  if ((local_54[0] == '\b' & local_50[0] >> 2) == 0) {
    cVar1 = local_54[0];
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(cVar1);
  }
  return;
}

