// aw862xx_get_f0  entry=00105b50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw862xx_get_f0(long param_1)

{
  uint uVar1;
  byte bVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined1 *puVar7;
  undefined2 *puVar8;
  undefined8 uVar9;
  uint uVar10;
  long lVar11;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_94 [2];
  ushort local_90 [2];
  undefined2 local_8c;
  undefined1 local_8a;
  undefined2 local_88;
  undefined6 uStack_86;
  ushort *local_80;
  undefined2 local_78;
  undefined6 uStack_76;
  ushort *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_8a = 0;
  local_8c = 0;
  printk(&DAT_00117f6f,"haptic_nv",0x2f7,"aw862xx_get_f0");
  *(undefined4 *)(param_1 + 0x50) = *(undefined4 *)(param_1 + 0x558);
  aw862xx_play_stop(param_1);
  aw862xx_play_mode(param_1,3);
  haptic_nv_i2c_write_bits(param_1,0x18,0xfffffff7,8);
  haptic_nv_i2c_write_bits(param_1,0x1d,0xffffff7f,0);
  local_94[0] = CONCAT11(local_94[0]._1_1_,8);
  lVar11 = *(long *)(param_1 + 0x370);
  local_80 = local_94;
  _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar11 + 2));
  _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar11 + 2));
  local_70 = &local_8c;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar11 + 0x18),&local_88,2);
  if (iVar4 < 0) {
    puVar6 = &DAT_0011a4f1;
    uVar9 = 0x6b;
LAB_00105c98:
    printk(puVar6,"haptic_nv",uVar9,"haptic_nv_i2c_reads",(undefined1)local_94[0]);
  }
  else if (iVar4 != 2) {
    puVar6 = &DAT_0011a298;
    uVar9 = 0x6f;
    goto LAB_00105c98;
  }
  bVar2 = (byte)local_8c;
  haptic_nv_i2c_write_bits(param_1,8,0xfffffffb,4);
  haptic_nv_i2c_write_bits(param_1,0x1d,0xffffff80,*(undefined4 *)(param_1 + 0x568));
  local_8c = CONCAT11(local_8c._1_1_,(char)*(undefined4 *)(param_1 + 0x56c));
  puVar7 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar7 = 0x1e;
  puVar7[1] = (byte)local_8c;
  iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar7,2,0);
  if (iVar4 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1e);
  }
  kfree(puVar7);
  local_8c = CONCAT11((char)*(undefined4 *)(param_1 + 0x6e0),(char)*(undefined4 *)(param_1 + 0x6dc))
  ;
  puVar7 = (undefined1 *)__kmalloc(3,0xcc0);
  *puVar7 = 0x1f;
  *(ushort *)(puVar7 + 1) = local_8c;
  iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar7,3,0);
  if (iVar4 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1f);
  }
  kfree(puVar7);
  if (*(int *)(param_1 + 0x6ec) == 0) {
    printk(&DAT_001196b9,"haptic_nv",0x319,"aw862xx_get_f0");
    uVar10 = *(uint *)(param_1 + 0x558);
    if (uVar10 != 0) goto LAB_00105dd8;
LAB_00105e6c:
    uVar10 = 0x6a;
  }
  else {
    local_8c = CONCAT11(local_8c._1_1_,(char)*(int *)(param_1 + 0x6ec));
    puVar7 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar7 = 0x22;
    puVar7[1] = (byte)local_8c;
    iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar7,2,0);
    if (iVar4 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x22);
    }
    kfree(puVar7);
    uVar10 = *(uint *)(param_1 + 0x558);
    if (uVar10 == 0) goto LAB_00105e6c;
LAB_00105dd8:
    uVar1 = 0;
    if (uVar10 != 0) {
      uVar1 = 240000 / uVar10;
    }
    uVar10 = ((uVar1 - *(int *)(param_1 + 0x6ec)) - *(int *)(param_1 + 0x6f4)) - 8;
  }
  local_8c._0_1_ = (byte)uVar10;
  printk(&DAT_00119cb2,"haptic_nv",0x326,"aw862xx_get_f0",uVar10 & 0xff);
  if ((byte)local_8c < 0x28) {
    printk(&DAT_0011b0aa,"haptic_nv",0x329,"aw862xx_get_f0",(byte)local_8c,0x6a);
    local_8c._0_1_ = 0x6a;
  }
  puVar7 = (undefined1 *)__kmalloc(2,0xcc0);
  *puVar7 = 0x1a;
  puVar7[1] = (byte)local_8c;
  iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar7,2,0);
  if (iVar4 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1a);
  }
  kfree(puVar7);
  printk(&DAT_00117f6f,"haptic_nv",0x174,"aw862xx_play_go");
  puVar8 = (undefined2 *)__kmalloc(2,0xcc0);
  *puVar8 = 0x109;
  iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(param_1 + 0x370),puVar8,2,0);
  if (iVar4 < 0) {
    printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",9);
  }
  kfree(puVar8);
  usleep_range(2000,0x9c4);
  local_90[0]._0_1_ = 0;
  local_94[0] = CONCAT11(local_94[0]._1_1_,0x3f);
  lVar11 = *(long *)(param_1 + 0x370);
  local_80 = local_94;
  _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar11 + 2));
  _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar11 + 2));
  local_70 = local_90;
  iVar4 = i2c_transfer(*(undefined8 *)(lVar11 + 0x18),&local_88,2);
  if (iVar4 < 0) {
    puVar6 = &DAT_0011a4f1;
    uVar9 = 0x6b;
  }
  else {
    if (iVar4 == 2) goto LAB_0010606c;
    puVar6 = &DAT_0011a298;
    uVar9 = 0x6f;
  }
  printk(puVar6,"haptic_nv",uVar9,"haptic_nv_i2c_reads",(undefined1)local_94[0]);
LAB_0010606c:
  printk(&DAT_0011b064,"haptic_nv",0x180,"aw862xx_play_go",0x3f,(undefined1)local_90[0]);
  usleep_range(20000,0x5014);
  iVar4 = -200;
  do {
    local_94[0] = CONCAT11(local_94[0]._1_1_,0x3f);
    lVar11 = *(long *)(param_1 + 0x370);
    _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar11 + 2));
    _local_78 = CONCAT62(0x10001,*(undefined2 *)(lVar11 + 2));
    local_80 = local_94;
    local_70 = &local_8c;
    iVar5 = i2c_transfer(*(undefined8 *)(lVar11 + 0x18),&local_88,2);
    if (iVar5 < 0) {
      uVar9 = 0x6b;
      puVar6 = &DAT_0011a4f1;
LAB_0010615c:
      printk(puVar6,"haptic_nv",uVar9,"haptic_nv_i2c_reads",(undefined1)local_94[0]);
    }
    else if (iVar5 != 2) {
      uVar9 = 0x6f;
      puVar6 = &DAT_0011a298;
      goto LAB_0010615c;
    }
    if (((byte)local_8c & 0xf) == 0) {
      printk(&DAT_001198af,"haptic_nv",0x337,"aw862xx_get_f0");
      local_94[0] = 0;
      printk(&DAT_00117f6f,"haptic_nv",0x2de,"aw862xx_read_lra_f0");
      local_90[0]._0_1_ = 0x25;
      lVar11 = *(long *)(param_1 + 0x370);
      local_80 = local_90;
      _local_88 = CONCAT62(0x10000,*(undefined2 *)(lVar11 + 2));
      _local_78 = CONCAT62(0x20001,*(undefined2 *)(lVar11 + 2));
      local_70 = local_94;
      iVar4 = i2c_transfer(*(undefined8 *)(lVar11 + 0x18),&local_88,2);
      if (iVar4 < 0) {
        printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",(undefined1)local_90[0]);
      }
      else if (iVar4 != 2) {
        printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",(undefined1)local_90[0]);
      }
      uVar10 = ((local_94[0] & 0xff00) << 8 | (uint)local_94[0] << 0x18) >> 0x10;
      if (uVar10 == 0) {
        *(undefined4 *)(param_1 + 0x50) = 0;
        printk(&DAT_0011a855,"haptic_nv",0x2e6,"aw862xx_read_lra_f0");
        printk(&DAT_001194f4,"haptic_nv",0x341,"aw862xx_get_f0");
        uVar9 = 0xffffffde;
      }
      else {
        uVar1 = 0;
        if (uVar10 != 0) {
          uVar1 = 0x3a9800 / uVar10;
        }
        *(uint *)(param_1 + 0x50) = uVar1;
        printk(&DAT_0011ae61,"haptic_nv",0x2eb,"aw862xx_read_lra_f0");
        uVar9 = 0;
      }
      aw862xx_read_cont_f0(param_1);
      goto LAB_0010632c;
    }
    usleep_range(10000,0x2904);
    bVar3 = iVar4 == -1;
    iVar4 = iVar4 + 1;
    if (bVar3) {
      printk(&DAT_0011ac39,"haptic_nv",0x345,"aw862xx_get_f0");
      uVar9 = 0xffffffde;
LAB_0010632c:
      haptic_nv_i2c_write_bits(param_1,0x18,0xfffffff7,0);
      haptic_nv_i2c_write_bits(param_1,8,0xfffffffb,bVar2 & 4);
      if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return uVar9;
    }
  } while( true );
}

