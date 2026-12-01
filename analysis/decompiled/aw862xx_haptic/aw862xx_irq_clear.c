// aw862xx_irq_clear  entry=001067c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_irq_clear(long param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_40 [4];
  undefined1 local_3c [4];
  undefined2 local_38;
  undefined6 uStack_36;
  undefined1 *local_30;
  undefined2 local_28;
  undefined6 uStack_26;
  undefined1 *local_20;
  long local_18;
  
  local_20 = local_40;
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_40[0] = 0;
  local_3c[0] = 2;
  lVar4 = *(long *)(param_1 + 0x370);
  local_30 = local_3c;
  _local_38 = CONCAT62(0x10000,*(undefined2 *)(lVar4 + 2));
  _local_28 = CONCAT62(0x10001,*(undefined2 *)(lVar4 + 2));
  iVar1 = i2c_transfer(*(undefined8 *)(lVar4 + 0x18),&local_38,2);
  if (iVar1 < 0) {
    puVar2 = &DAT_0011a4f1;
    uVar3 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_00106894;
    puVar2 = &DAT_0011a298;
    uVar3 = 0x6f;
  }
  printk(puVar2,"haptic_nv",uVar3,"haptic_nv_i2c_reads",local_3c[0]);
LAB_00106894:
  printk(&DAT_001190d6,"haptic_nv",0x16d,"aw862xx_irq_clear",local_40[0]);
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

