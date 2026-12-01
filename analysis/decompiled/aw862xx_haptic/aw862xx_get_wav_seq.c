// aw862xx_get_wav_seq  entry=00108268

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_wav_seq(long param_1,uint param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_3c [4];
  undefined2 local_38;
  undefined6 uStack_36;
  undefined1 *local_30;
  undefined1 local_28 [8];
  long local_20;
  long local_18;
  
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_3c[0] = 10;
  lVar4 = *(long *)(param_1 + 0x370);
  if (7 < param_2) {
    param_2 = 8;
  }
  local_30 = local_3c;
  _local_38 = CONCAT62(0x10000,*(undefined2 *)(lVar4 + 2));
  local_20 = param_1 + 0xe;
  local_28._4_2_ = (short)param_2;
  local_28._0_4_ = 0x10000;
  local_28 = (undefined1  [8])CONCAT62((uint6)local_28._0_6_ >> 0x10,*(undefined2 *)(lVar4 + 2));
  iVar1 = i2c_transfer(*(undefined8 *)(lVar4 + 0x18),&local_38,2);
  if (iVar1 < 0) {
    puVar2 = &DAT_0011a4f1;
    uVar3 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_001082f8;
    puVar2 = &DAT_0011a298;
    uVar3 = 0x6f;
  }
  printk(puVar2,"haptic_nv",uVar3,"haptic_nv_i2c_reads",local_3c[0]);
LAB_001082f8:
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

