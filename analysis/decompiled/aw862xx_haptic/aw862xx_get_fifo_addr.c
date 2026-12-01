// aw862xx_get_fifo_addr  entry=00108644

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_fifo_addr(long param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_40 [4];
  undefined2 local_3c;
  byte local_3a;
  undefined2 local_38;
  undefined6 uStack_36;
  undefined1 *local_30;
  undefined2 local_28;
  undefined6 uStack_26;
  undefined2 *local_20;
  long local_18;
  
  local_30 = local_40;
  *in_x18 = unaff_x30;
  local_18 = ___stack_chk_guard;
  local_3a = 0;
  local_3c = 0;
  local_40[0] = 0x2f;
  lVar4 = *(long *)(param_1 + 0x370);
  _local_38 = CONCAT62(0x10000,*(undefined2 *)(lVar4 + 2));
  _local_28 = CONCAT62(0x30001,*(undefined2 *)(lVar4 + 2));
  local_20 = &local_3c;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar4 + 0x18),&local_38,2);
  if (iVar1 < 0) {
    puVar2 = &DAT_0011a4f1;
    uVar3 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_00108718;
    puVar2 = &DAT_0011a298;
    uVar3 = 0x6f;
  }
  printk(puVar2,"haptic_nv",uVar3,"haptic_nv_i2c_reads",local_40[0]);
LAB_00108718:
  printk(&DAT_001194ac,"haptic_nv",0x380,"aw862xx_get_fifo_addr",
         CONCAT11((byte)local_3c >> 4,local_3c._1_1_),(uint)local_3a | ((byte)local_3c & 0xf) << 8);
  if (___stack_chk_guard != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

