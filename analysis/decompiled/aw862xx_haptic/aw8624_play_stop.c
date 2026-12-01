// aw8624_play_stop  entry=00101958

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw8624_play_stop(long param_1)

{
  uint uVar1;
  undefined1 auVar2 [16];
  bool bVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  undefined *puVar7;
  undefined8 uVar8;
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
  printk(&DAT_00117f6f,"haptic_nv",0x117,"aw8624_play_stop");
  printk(&DAT_0011b031,"haptic_nv",0xe9,"aw8624_play_go",0);
  lVar6 = ktime_get();
  auVar2 = SEXT816(lVar6 - *(long *)(param_1 + 0x270)) * SEXT816(0x20c49ba5e353f7cf);
  uVar1 = (int)(auVar2._8_8_ >> 7) - (auVar2._12_4_ >> 0x1f);
  *(long *)(param_1 + 0x268) = lVar6;
  *(uint *)(param_1 + 0x80) = uVar1;
  if (uVar1 < 2000) {
    printk(&DAT_00119873,"haptic_nv",0xef,"aw8624_play_go");
    usleep_range(2000,0x9c4);
  }
  haptic_nv_i2c_write_bits(param_1,5,0xfffffffe,0);
  local_90[0] = 0;
  local_8c[0] = 0x47;
  lVar6 = *(long *)(param_1 + 0x370);
  local_80 = local_8c;
  _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
  _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar6 + 2));
  local_70 = local_90;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_88,2);
  if (iVar4 < 0) {
    puVar7 = &DAT_0011a4f1;
    uVar8 = 0x6b;
  }
  else {
    if (iVar4 == 2) goto LAB_00101afc;
    puVar7 = &DAT_0011a298;
    uVar8 = 0x6f;
  }
  printk(puVar7,"haptic_nv",uVar8,"haptic_nv_i2c_reads",local_8c[0]);
LAB_00101afc:
  printk(&DAT_0011b064,"haptic_nv",0xfe,"aw8624_play_go",0x47,local_90[0]);
  iVar4 = -100;
  local_90[0] = 0;
  do {
    local_8c[0] = 0x47;
    lVar6 = *(long *)(param_1 + 0x370);
    _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar6 + 2));
    _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar6 + 2));
    local_80 = local_8c;
    local_70 = local_90;
    iVar5 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_88,2);
    if (iVar5 < 0) {
      uVar8 = 0x6b;
      puVar7 = &DAT_0011a4f1;
LAB_00101bc4:
      printk(puVar7,"haptic_nv",uVar8,"haptic_nv_i2c_reads",local_8c[0]);
    }
    else if (iVar5 != 2) {
      uVar8 = 0x6f;
      puVar7 = &DAT_0011a298;
      goto LAB_00101bc4;
    }
    if ((local_90[0] & 0xf) == 0) {
      printk(&DAT_0011a431,"haptic_nv",0x10b,"aw8624_stop_delay");
      goto LAB_00101c50;
    }
    usleep_range(2000,0x9c4);
    printk(&DAT_0011983c,"haptic_nv",0x10f,"aw8624_stop_delay",local_90[0]);
    bVar3 = iVar4 == -1;
    iVar4 = iVar4 + 1;
    if (bVar3) {
      printk(&DAT_001182ef,"haptic_nv",0x111,"aw8624_stop_delay");
LAB_00101c50:
      printk(&DAT_0011a0af,"haptic_nv",0xae,"aw8624_play_mode");
      *(undefined1 *)(param_1 + 7) = 0;
      haptic_nv_i2c_write_bits(param_1,3,0xffffffdf,0x20);
      haptic_nv_i2c_write_bits(param_1,4,0xfffffffe,1);
      if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}

