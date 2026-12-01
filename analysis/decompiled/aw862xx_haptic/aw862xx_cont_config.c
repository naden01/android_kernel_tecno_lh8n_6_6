// aw862xx_cont_config  entry=00107028

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_cont_config(long param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined *puVar5;
  undefined8 uVar6;
  long lVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined2 local_58;
  undefined6 uStack_56;
  undefined1 *local_50;
  undefined2 local_48;
  undefined6 uStack_46;
  undefined1 *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  printk(&DAT_00117f6f,"haptic_nv",0x1c5,"aw862xx_cont_config");
  aw862xx_play_mode(param_1,3);
  haptic_nv_i2c_write_bits(param_1,0x1d,0xffffff00,*(undefined4 *)(param_1 + 0x568));
  uVar1 = *(undefined4 *)(param_1 + 0x56c);
  puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar3 = 0x1e;
  puVar3[1] = (char)uVar1;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar3,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1e);
  }
  kfree(puVar3);
  puVar4 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar4 = 0xff20;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x20);
  }
  kfree(puVar4);
  printk(&DAT_00117f6f,"haptic_nv",0x174,"aw862xx_play_go");
  puVar4 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar4 = 0x109;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",9);
  }
  kfree(puVar4);
  usleep_range(2000,0x9c4);
  local_60[0] = 0;
  local_5c[0] = 0x3f;
  lVar7 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
  local_40 = local_60;
  iVar2 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_58,2);
  if (iVar2 < 0) {
    puVar5 = &DAT_0011a4f1;
    uVar6 = 0x6b;
  }
  else {
    if (iVar2 == 2) goto LAB_00107288;
    puVar5 = &DAT_0011a298;
    uVar6 = 0x6f;
  }
  printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_5c[0]);
LAB_00107288:
  printk(&DAT_0011b064,"haptic_nv",0x180,"aw862xx_play_go",0x3f,local_60[0]);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

