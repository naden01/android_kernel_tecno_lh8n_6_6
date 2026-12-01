// aw862xx_get_first_wave_addr  entry=001092a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_get_first_wave_addr(long param_1,uint *param_2)

{
  ushort uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined *puVar4;
  undefined8 uVar5;
  long lVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined2 local_68;
  undefined6 uStack_66;
  undefined1 *local_60;
  undefined2 local_58;
  undefined6 uStack_56;
  undefined1 *local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_6c._0_3_ = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x39a,"aw862xx_get_first_wave_addr");
  uVar1 = *(ushort *)(param_1 + 900);
  printk(&DAT_00117f6f,"haptic_nv",0x388,"aw862xx_set_ram_addr");
  puVar3 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar3 = 0x40;
  *(ushort *)(puVar3 + 1) = uVar1 >> 8 | uVar1 << 8;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,3,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x40);
  }
  kfree(puVar3);
  local_70[0] = 0x42;
  lVar6 = *(long *)(param_1 + 0x370);
  _local_68 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_58 = CONCAT62(0x30001,*(undefined2 *)(lVar6 + 2));
  local_50 = local_6c;
  local_60 = local_70;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_68,2);
  if (iVar2 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
  }
  else {
    if (iVar2 == 2) goto LAB_001093d0;
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_70[0]);
LAB_001093d0:
  lVar6 = ___stack_chk_guard;
  *param_2 = (((ushort)local_6c._1_2_ & 0xff00) << 8 | (uint)(ushort)local_6c._1_2_ << 0x18) >> 0x10
  ;
  if (lVar6 != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

