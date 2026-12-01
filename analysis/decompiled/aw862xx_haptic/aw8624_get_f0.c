// aw8624_get_f0  entry=00100a24

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw8624_get_f0(long param_1)

{
  uint uVar1;
  undefined1 uVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  undefined1 *puVar10;
  undefined *puVar11;
  undefined8 uVar12;
  long lVar13;
  undefined8 *in_x18;
  undefined8 uVar14;
  undefined8 unaff_x30;
  undefined2 local_94;
  undefined2 local_90 [2];
  undefined2 local_8c;
  undefined1 local_8a;
  undefined8 local_88;
  undefined2 *local_80;
  undefined8 local_78;
  undefined2 *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_8a = 0;
  local_8c = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x2ba,"aw8624_get_f0");
  aw8624_play_stop(param_1);
  aw8624_play_mode(param_1,3);
  haptic_nv_i2c_write_bits(param_1,0x48,0xfffffff3,4);
  haptic_nv_i2c_write_bits(param_1,0x2b,0xffffff1f,0xe0);
  if ((*(int *)(param_1 + 0x60) == 0) || (*(int *)(param_1 + 0x5dc) == 0)) {
    printk(&DAT_00117a33,"haptic_nv",0x15a,"aw8624_set_f0_preset");
    uVar14 = 0xffffffde;
    goto LAB_00100af4;
  }
  uVar4 = *(int *)(param_1 + 0x5dc) * *(int *)(param_1 + 0x60);
  uVar5 = 0;
  if (uVar4 != 0) {
    uVar5 = 1000000000 / uVar4;
  }
  puVar10 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar10 = 0x49;
  *(ushort *)(puVar10 + 1) = (ushort)(uVar5 >> 8) & 0xff | (ushort)(uVar5 << 8);
  iVar8 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar10,3,0);
  if (iVar8 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x49);
  }
  kfree(puVar10);
  uVar2 = *(undefined1 *)(param_1 + 0x568);
  local_8c = CONCAT11(local_8c._1_1_,uVar2);
  puVar10 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar10 = 0x7b;
  puVar10[1] = uVar2;
  iVar8 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar10,2,0);
  if (iVar8 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x7b);
  }
  kfree(puVar10);
  if (*(int *)(param_1 + 0x60) == 0) {
    printk(&DAT_00117e67,"haptic_nv",0x2d3,"aw8624_get_f0");
    uVar14 = 0;
    goto LAB_00100af4;
  }
  bVar3 = *(byte *)(param_1 + 0x6cc);
  uVar4 = *(uint *)(param_1 + 0x6d0);
  uVar5 = *(uint *)(param_1 + 0x6d4);
  uVar1 = *(uint *)(param_1 + 0x6d8);
  local_8c = CONCAT11((char)uVar5,(byte)uVar4 | bVar3 << 4);
  local_8a = (undefined1)uVar1;
  puVar10 = (undefined1 *)__kmalloc(4,0xcc0);
  *puVar10 = 0x7d;
  puVar10[3] = local_8a;
  *(undefined2 *)(puVar10 + 1) = local_8c;
  iVar8 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar10,4,0);
  if (iVar8 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x7d);
  }
  kfree(puVar10);
  local_94 = CONCAT11(local_94._1_1_,2);
  lVar13 = *(long *)(param_1 + 0x370);
  local_80 = &local_94;
  local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar13 + 2));
  local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar13 + 2));
  local_70 = &local_8c;
  iVar8 = i2c_transfer(*(undefined8 *)(lVar13 + 0x18),&local_88,2);
  if (iVar8 < 0) {
    puVar11 = &DAT_0011a4f1;
    uVar14 = 0x6b;
LAB_00100d74:
    printk(puVar11,"haptic_nv",uVar14,"haptic_nv_i2c_reads",(undefined1)local_94);
  }
  else if (iVar8 != 2) {
    puVar11 = &DAT_0011a298;
    uVar14 = 0x6f;
    goto LAB_00100d74;
  }
  uVar4 = uVar4 & 0xff;
  printk(&DAT_0011b031,"haptic_nv",0xe9,"aw8624_play_go",1);
  haptic_nv_i2c_write_bits(param_1,5,0xfffffffe,1);
  uVar14 = ktime_get();
  *(undefined8 *)(param_1 + 0x270) = uVar14;
  local_90[0]._0_1_ = 0;
  local_94 = CONCAT11(local_94._1_1_,0x47);
  lVar13 = *(long *)(param_1 + 0x370);
  local_80 = &local_94;
  local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar13 + 2));
  local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar13 + 2));
  local_70 = local_90;
  iVar8 = i2c_transfer(*(undefined8 *)(lVar13 + 0x18),&local_88,2);
  if (iVar8 < 0) {
    puVar11 = &DAT_0011a4f1;
    uVar14 = 0x6b;
LAB_00100e6c:
    printk(puVar11,"haptic_nv",uVar14,"haptic_nv_i2c_reads",(undefined1)local_94);
  }
  else if (iVar8 != 2) {
    puVar11 = &DAT_0011a298;
    uVar14 = 0x6f;
    goto LAB_00100e6c;
  }
  printk(&DAT_0011b064,"haptic_nv",0xfe,"aw8624_play_go",0x47,(undefined1)local_90[0]);
  uVar6 = 0;
  if (*(uint *)(param_1 + 0x60) != 0) {
    uVar6 = 10000 / *(uint *)(param_1 + 0x60);
  }
  iVar8 = uVar6 * (uVar4 + bVar3 + ((uVar1 & 0xff) + uVar4) * ((uVar5 & 0xff) - 1));
  printk(&DAT_0011963d,"haptic_nv",0x2e8,"aw8624_get_f0",iVar8);
  iVar8 = iVar8 * 1000;
  usleep_range(iVar8,iVar8 + 500);
  iVar8 = -0x32;
  do {
    local_94 = CONCAT11(local_94._1_1_,0x47);
    lVar13 = *(long *)(param_1 + 0x370);
    local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar13 + 2));
    local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar13 + 2));
    local_80 = &local_94;
    local_70 = &local_8c;
    iVar9 = i2c_transfer(*(undefined8 *)(lVar13 + 0x18),&local_88,2);
    if (iVar9 < 0) {
      uVar14 = 0x6b;
      puVar11 = &DAT_0011a4f1;
LAB_00100fa0:
      printk(puVar11,"haptic_nv",uVar14,"haptic_nv_i2c_reads",(undefined1)local_94);
    }
    else {
      if (iVar9 != 2) {
        uVar14 = 0x6f;
        puVar11 = &DAT_0011a298;
        goto LAB_00100fa0;
      }
    }
    if ((char)local_8c == '\0') {
      printk(&DAT_001198af,"haptic_nv",0x2ef,"aw8624_get_f0",0);
      local_94 = 0;
      local_90[0]._0_1_ = 0x68;
      lVar13 = *(long *)(param_1 + 0x370);
      local_80 = local_90;
      local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar13 + 2));
      local_78 = CONCAT62(0x20001,*(undefined2 *)(lVar13 + 2));
      local_70 = &local_94;
      iVar8 = i2c_transfer(*(undefined8 *)(lVar13 + 0x18),&local_88,2);
      if (iVar8 < 0) {
        printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",(undefined1)local_90[0]);
      }
      else if (iVar8 != 2) {
        printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",(undefined1)local_90[0]);
      }
      uVar4 = ((local_94 & 0xff00) << 8 | (uint)local_94 << 0x18) >> 0x10;
      if ((uVar4 == 0) || (*(int *)(param_1 + 0x5dc) == 0)) {
        *(undefined4 *)(param_1 + 0x50) = 0;
        printk(&DAT_001186d2,"haptic_nv",0x298,"aw8624_read_f0");
        printk(&DAT_001194f4,"haptic_nv",0x2f9,"aw8624_get_f0");
        uVar14 = 0xffffffde;
      }
      else {
        uVar4 = *(int *)(param_1 + 0x5dc) * uVar4;
        uVar5 = 0;
        if (uVar4 != 0) {
          uVar5 = 1000000000 / uVar4;
        }
        *(uint *)(param_1 + 0x50) = uVar5;
        printk(&DAT_00117229,"haptic_nv",0x29d,"aw8624_read_f0");
        uVar14 = 0;
      }
      local_94 = 0;
      local_90[0]._0_1_ = 0x6e;
      lVar13 = *(long *)(param_1 + 0x370);
      local_80 = local_90;
      local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar13 + 2));
      local_78 = CONCAT62(0x20001,*(undefined2 *)(lVar13 + 2));
      local_70 = &local_94;
      iVar8 = i2c_transfer(*(undefined8 *)(lVar13 + 0x18),&local_88,2);
      if (iVar8 < 0) {
        puVar11 = &DAT_0011a4f1;
        uVar12 = 0x6b;
LAB_00101204:
        printk(puVar11,"haptic_nv",uVar12,"haptic_nv_i2c_reads",(undefined1)local_90[0]);
      }
      else if (iVar8 != 2) {
        puVar11 = &DAT_0011a298;
        uVar12 = 0x6f;
        goto LAB_00101204;
      }
      *(undefined1 *)(param_1 + 10) = (undefined1)local_94;
      *(undefined1 *)(param_1 + 0xb) = local_94._1_1_;
      printk(&DAT_0011ab6b,"haptic_nv",0x2a9,"aw8624_read_beme");
      printk(&DAT_00118f45,"haptic_nv",0x2aa,"aw8624_read_beme",*(undefined1 *)(param_1 + 0xb));
      goto LAB_0010125c;
    }
    usleep_range(10000,0x2904);
    bVar7 = iVar8 != -1;
    iVar8 = iVar8 + 1;
  } while (bVar7);
  printk(&DAT_0011ac39,"haptic_nv",0x2fd,"aw8624_get_f0");
  uVar14 = 0xffffffde;
LAB_0010125c:
  haptic_nv_i2c_write_bits(param_1,0x48,0xfffffff3,8);
LAB_00100af4:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar14;
}

