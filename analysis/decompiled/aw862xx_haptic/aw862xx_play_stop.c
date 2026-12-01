// aw862xx_play_stop  entry=00106ac0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw862xx_play_stop(long param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined *puVar5;
  undefined8 uVar6;
  long lVar7;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_90 [4];
  undefined1 local_8c [4];
  undefined2 local_88;
  undefined6 uStack_86;
  undefined1 *local_80;
  undefined2 local_78;
  undefined6 uStack_76;
  undefined1 *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_90[0] = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x113,"aw862xx_play_stop");
  *(undefined1 *)(param_1 + 7) = 0;
  local_90[0] = 2;
  puVar4 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar4 = 0x209;
  iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar4,2,0);
  if (iVar2 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",9);
  }
  kfree(puVar4);
  iVar2 = -0x28;
  do {
    local_8c[0] = 0x3f;
    lVar7 = *(long *)(param_1 + 0x370);
    _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar7 + 2));
    _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar7 + 2));
    local_80 = local_8c;
    local_70 = local_90;
    iVar3 = i2c_transfer(*(undefined8 *)(lVar7 + 0x18),&local_88,2);
    if (iVar3 < 0) {
      uVar6 = 0x6b;
      puVar5 = &DAT_0011a4f1;
LAB_00106c24:
      printk(puVar5,"haptic_nv",uVar6,"haptic_nv_i2c_reads",local_8c[0]);
    }
    else if (iVar3 != 2) {
      uVar6 = 0x6f;
      puVar5 = &DAT_0011a298;
      goto LAB_00106c24;
    }
    if ((local_90[0] & 0xf) == 0) {
      printk(&DAT_001198af,"haptic_nv",0x11d,"aw862xx_play_stop");
      goto LAB_00106cd4;
    }
    printk(&DAT_00119c47,"haptic_nv",0x121,"aw862xx_play_stop");
    usleep_range(2000,0x9c4);
    bVar1 = iVar2 == -1;
    iVar2 = iVar2 + 1;
    if (bVar1) {
      printk(&DAT_00118af3,"haptic_nv",0x125,"aw862xx_play_stop");
      haptic_nv_i2c_write_bits(param_1,0x44,0xffffffbf,0x40);
      haptic_nv_i2c_write_bits(param_1,0x44,0xffffffbf,0);
LAB_00106cd4:
      if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}

