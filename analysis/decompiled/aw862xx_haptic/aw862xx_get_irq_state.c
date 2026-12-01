// aw862xx_get_irq_state  entry=00105924

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_irq_state(long param_1)

{
  bool bVar1;
  int iVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_40 [4];
  undefined1 local_3c [4];
  undefined8 local_38;
  undefined1 *local_30;
  undefined8 local_28;
  undefined1 *local_20;
  long local_18;
  
  local_20 = local_40;
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_40[0] = 0;
  local_3c[0] = 2;
  lVar5 = *(long *)(param_1 + 0x370);
  local_30 = local_3c;
  local_38 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  local_28 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  iVar2 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_38,2);
  if (iVar2 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar2 == 2) goto LAB_001059f0;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_3c[0]);
LAB_001059f0:
  printk(&DAT_001175e0,"haptic_nv",0x55,"aw862xx_get_irq_state",local_40[0]);
  if ((local_40[0] >> 5 & 1) != 0) {
    printk(&DAT_00117488,"haptic_nv",0x57,"aw862xx_get_irq_state");
  }
  if ((local_40[0] >> 2 & 1) != 0) {
    printk(&DAT_00117f42,"haptic_nv",0x59,"aw862xx_get_irq_state");
  }
  if ((local_40[0] >> 1 & 1) != 0) {
    printk(&DAT_001188f5,"haptic_nv",0x5b,"aw862xx_get_irq_state");
  }
  if ((local_40[0] & 1) != 0) {
    printk(&DAT_0011849f,"haptic_nv",0x5d,"aw862xx_get_irq_state");
  }
  if ((local_40[0] >> 3 & 1) != 0) {
    printk(&DAT_0011a9f9,"haptic_nv",0x5f,"aw862xx_get_irq_state");
  }
  bVar1 = (local_40[0] >> 4 & 1) != 0;
  if (bVar1) {
    printk(&DAT_001198e2,"haptic_nv",0x61,"aw862xx_get_irq_state");
  }
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(bVar1);
  }
  return;
}

