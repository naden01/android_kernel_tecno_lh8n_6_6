// aw862xx_haptic_start  entry=001068e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_haptic_start(long param_1)

{
  int iVar1;
  undefined2 *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  long lVar5;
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
  printk(&DAT_00117f6f,"haptic_nv",0x185,"aw862xx_haptic_start");
  printk(&DAT_00117f6f,"haptic_nv",0x174,"aw862xx_play_go");
  puVar2 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar2 = 0x109;
  iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar2,2,0);
  if (iVar1 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",9);
  }
  kfree(puVar2);
  usleep_range(2000,0x9c4);
  local_60[0] = 0;
  local_5c[0] = 0x3f;
  lVar5 = *(long *)(param_1 + 0x370);
  local_50 = local_5c;
  _local_58 = CONCAT62(0x10000,*(undefined2 *)(lVar5 + 2));
  _local_48 = CONCAT62(0x10001,*(undefined2 *)(lVar5 + 2));
  local_40 = local_60;
  iVar1 = i2c_transfer(*(undefined8 *)(lVar5 + 0x18),&local_58,2);
  if (iVar1 < 0) {
    puVar3 = &DAT_0011a4f1;
    uVar4 = 0x6b;
  }
  else {
    if (iVar1 == 2) goto LAB_00106a64;
    puVar3 = &DAT_0011a298;
    uVar4 = 0x6f;
  }
  printk(puVar3,"haptic_nv",uVar4,"haptic_nv_i2c_reads",local_5c[0]);
LAB_00106a64:
  printk(&DAT_0011b064,"haptic_nv",0x180,"aw862xx_play_go",0x3f,local_60[0]);
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

