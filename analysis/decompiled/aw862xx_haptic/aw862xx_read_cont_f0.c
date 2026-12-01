// aw862xx_read_cont_f0  entry=00106448

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_read_cont_f0(long param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 uVar5;
  long lVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_50 [2];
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
  printk(&DAT_00117f6f,"haptic_nv",0x2c9,"aw862xx_read_cont_f0");
  local_4c[0] = 0x27;
  lVar6 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  _local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_38 = CONCAT62(0x20001,*(undefined2 *)(lVar6 + 2));
  local_30 = (undefined1 *)local_50;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_48,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto LAB_00106540;
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_4c[0]);
LAB_00106540:
  uVar1 = ((local_50[0] & 0xff00) << 8 | (uint)local_50[0] << 0x18) >> 0x10;
  if (uVar1 == 0) {
    printk(&DAT_00119edb,"haptic_nv",0x2cf,"aw862xx_read_cont_f0");
    *(undefined4 *)(param_1 + 100) = 0;
  }
  else {
    uVar2 = 0;
    if (uVar1 != 0) {
      uVar2 = 0x3a9800 / uVar1;
    }
    *(uint *)(param_1 + 100) = uVar2;
    printk(&DAT_001180ba,"haptic_nv",0x2d5,"aw862xx_read_cont_f0");
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

