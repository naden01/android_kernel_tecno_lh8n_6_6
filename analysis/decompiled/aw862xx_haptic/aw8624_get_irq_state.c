// aw8624_get_irq_state  entry=00100718

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_get_irq_state(long param_1)

{
  bool bVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_54 [4];
  byte local_50 [4];
  undefined1 local_4c [4];
  undefined8 local_48;
  undefined1 *local_40;
  undefined8 local_38;
  byte *local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_50[0] = 0;
  local_54[0] = 0;
  local_4c[0] = 2;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_50;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_001007ec:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar2 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_001007ec;
  }
  printk(&DAT_001175e0,"haptic_nv",0x29,"aw8624_get_irq_state",local_50[0]);
  if ((local_50[0] >> 2 & 1) != 0) {
    printk(&DAT_00117f42,"haptic_nv",0x2b,"aw8624_get_irq_state");
  }
  if ((local_50[0] >> 1 & 1) != 0) {
    printk(&DAT_001188f5,"haptic_nv",0x2d,"aw8624_get_irq_state");
  }
  if ((local_50[0] & 1) != 0) {
    printk(&DAT_0011849f,"haptic_nv",0x2f,"aw8624_get_irq_state");
  }
  if ((local_50[0] >> 5 & 1) == 0) goto LAB_00100828;
  printk(&DAT_00117488,"haptic_nv",0x31,"aw8624_get_irq_state");
  local_4c[0] = 0x47;
  lVar5 = *(long *)(param_1 + 0x370);
  local_40 = local_4c;
  local_48 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  local_38 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_30 = local_54;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_48,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
LAB_00100a10:
    printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_4c[0]);
  }
  else if (iVar2 != 2) {
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
    goto LAB_00100a10;
  }
  if (local_54[0] == 0) {
    haptic_nv_i2c_write_bits(param_1,3,0xffffffdf,0x20);
  }
LAB_00100828:
  if ((local_50[0] >> 3 & 1) != 0) {
    printk(&DAT_0011ab8c,"haptic_nv",0x3b,"aw8624_get_irq_state");
  }
  bVar1 = (local_50[0] >> 4 & 1) != 0;
  if (bVar1) {
    printk(&DAT_001198e2,"haptic_nv",0x3d,"aw8624_get_irq_state");
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(bVar1);
  }
  return;
}

