// sf_spi_transfer  entry=0010a964

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 sf_spi_transfer(undefined8 *param_1)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  ulong uVar4;
  undefined *puVar5;
  undefined8 uVar6;
  undefined8 *in_x18;
  code *pcVar7;
  uint uVar8;
  undefined8 unaff_x30;
  undefined8 ***local_188;
  undefined8 ***local_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 ***local_130;
  undefined8 ***local_128;
  undefined8 uStack_120;
  undefined4 *local_118;
  undefined8 *puStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulong local_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 ***local_a0;
  undefined8 ***local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  pcVar7 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar7 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar7);
  }
  (*pcVar7)(g_tran_fp_datap,2000,6000);
  local_80 = 0;
  uStack_78 = 0;
  printk(&DAT_001132d6,"sf_read_sensor_id",0x99);
  __const_udelay(0x1062560);
  bVar1 = false;
  uVar8 = 0xfffffffe;
  do {
    writebuf = 0x5fa0;
    readbuf = 0;
    DAT_001109f9 = 0;
    DAT_00110a0e._0_1_ = 0;
    DAT_00110a0e._1_1_ = 0;
    DAT_00110a0e._2_6_ = 0;
    DAT_00110a16._0_1_ = 0;
    DAT_00110a16._1_1_ = 0;
    DAT_00110a0c = 0;
    uStack_100 = 0;
    local_f8 = 0;
    uStack_f0 = 0;
    local_e8 = 0;
    uStack_e0 = 0;
    local_d8 = 0;
    local_c8 = 0;
    local_b8 = 0;
    uStack_b0 = 0;
    local_a8 = 0;
    local_a0 = (undefined8 ***)0x0;
    local_98 = (undefined8 ***)0x0;
    uStack_90 = 0;
    local_88 = 0;
    *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
    uStack_120 = 0;
    local_138 = 0;
    local_148 = 0;
    uStack_140 = 0;
    local_158 = 0;
    uStack_150 = 0;
    local_168 = 0;
    uStack_160 = 0;
    local_178 = 0;
    uStack_170 = 0;
    local_c0 = (ulong)tran_spi_speed;
    local_118 = &writebuf;
    puStack_110 = &readbuf;
    uStack_d0 = 0x50800;
    local_108 = 6;
    local_188 = &local_188;
    local_180 = &local_188;
    local_130 = &local_130;
    local_128 = &local_130;
    uVar4 = __list_add_valid(&local_a0,&local_188,&local_188);
    if ((uVar4 & 1) != 0) {
      local_188 = &local_a0;
      local_180 = &local_a0;
      local_a0 = &local_188;
      local_98 = &local_188;
    }
    iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_188);
    if (iVar3 == 0) {
      if ((((readbuf._2_1_ == 'S') && (readbuf._3_1_ == 'u')) && (readbuf._4_1_ == 'n')) &&
         (readbuf._5_1_ == 'W')) {
        printk(&DAT_0011327a,"sf_read_sensor_id",0xa8);
        bVar1 = true;
        local_80 = readbuf;
        uStack_78 = DAT_001109f9;
      }
      __const_udelay(0x418958);
      DAT_00110a0c = 0;
      DAT_00110a0e._0_1_ = 0;
      DAT_00110a0e._1_1_ = 0;
      DAT_00110a0e._2_6_ = 0;
      DAT_00110a16._0_1_ = 0;
      DAT_00110a16._1_1_ = 0;
      writebuf = 0xe400f708;
      readbuf = 0;
      DAT_001109f9 = 0;
      uStack_100 = 0;
      local_f8 = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      local_c8 = 0;
      local_b8 = 0;
      uStack_b0 = 0;
      local_a8 = 0;
      local_a0 = (undefined8 ***)0x0;
      local_98 = (undefined8 ***)0x0;
      uStack_90 = 0;
      local_88 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_120 = 0;
      local_138 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_178 = 0;
      uStack_170 = 0;
      local_c0 = (ulong)tran_spi_speed;
      local_118 = &writebuf;
      puStack_110 = &readbuf;
      uStack_d0 = 0x50800;
      local_108 = 4;
      local_188 = &local_188;
      local_180 = &local_188;
      local_130 = &local_130;
      local_128 = &local_130;
      uVar4 = __list_add_valid(&local_a0,&local_188,&local_188);
      if ((uVar4 & 1) != 0) {
        local_188 = &local_a0;
        local_180 = &local_a0;
        local_a0 = &local_188;
        local_98 = &local_188;
      }
      iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_188);
      if (iVar3 != 0) {
        uVar6 = 0xb8;
        puVar5 = &DAT_00116059;
        goto LAB_0010aa30;
      }
      writebuf = 0x29f60;
      readbuf = 0;
      DAT_001109f9 = 0;
      DAT_00110a0e._0_1_ = 0;
      DAT_00110a0e._1_1_ = 0;
      DAT_00110a0e._2_6_ = 0;
      DAT_00110a16._0_1_ = 0;
      DAT_00110a16._1_1_ = 0;
      DAT_00110a0c = 0;
      uStack_100 = 0;
      local_f8 = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      local_c8 = 0;
      local_b8 = 0;
      uStack_b0 = 0;
      local_a8 = 0;
      local_a0 = (undefined8 ***)0x0;
      local_98 = (undefined8 ***)0x0;
      uStack_90 = 0;
      local_88 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_120 = 0;
      local_138 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_178 = 0;
      uStack_170 = 0;
      local_c0 = (ulong)tran_spi_speed;
      local_118 = &writebuf;
      puStack_110 = &readbuf;
      uStack_d0 = 0x50800;
      local_108 = 6;
      local_188 = &local_188;
      local_180 = &local_188;
      local_130 = &local_130;
      local_128 = &local_130;
      uVar4 = __list_add_valid(&local_a0,&local_188,&local_188);
      if ((uVar4 & 1) != 0) {
        local_188 = &local_a0;
        local_180 = &local_a0;
        local_a0 = &local_188;
        local_98 = &local_188;
      }
      iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_188);
      if (iVar3 != 0) {
        uVar6 = 0xc1;
        puVar5 = &DAT_00115859;
        goto LAB_0010aa30;
      }
      if (((readbuf._4_2_ & 0xff00) << 8 | (uint)readbuf._4_2_ << 0x18) == 0x82330000) {
        puVar5 = &DAT_00117483;
        uVar6 = 0xc5;
LAB_0010b134:
        printk(puVar5,"sf_read_sensor_id",uVar6);
        goto LAB_0010b138;
      }
      if (bVar1) {
        puVar5 = &DAT_00117ca6;
        readbuf = local_80;
        DAT_001109f9 = uStack_78;
        uVar6 = 0xca;
        goto LAB_0010b134;
      }
      pcVar7 = *(code **)(g_tran_fp_datap + 0x340);
      if (pcVar7 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
        __cfi_slowpath(0xe4a4acbb66f7559b,pcVar7);
      }
      (*pcVar7)(g_tran_fp_datap,2000,10000);
      writebuf = 0x4009a65;
      DAT_00110a0c = 0x420;
      DAT_00110a0e._0_1_ = 0x86;
      readbuf = 0;
      DAT_001109f9 = 0;
      DAT_00110a0e._1_1_ = 0;
      DAT_00110a0e._2_6_ = 0;
      DAT_00110a16._0_1_ = 0;
      DAT_00110a16._1_1_ = 0;
      uStack_100 = 0;
      local_f8 = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      local_c8 = 0;
      local_b8 = 0;
      uStack_b0 = 0;
      local_a8 = 0;
      local_a0 = (undefined8 ***)0x0;
      local_98 = (undefined8 ***)0x0;
      uStack_90 = 0;
      local_88 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_120 = 0;
      local_138 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_178 = 0;
      uStack_170 = 0;
      local_c0 = (ulong)tran_spi_speed;
      local_118 = &writebuf;
      puStack_110 = &readbuf;
      uStack_d0 = 0x50800;
      local_108 = 0xb;
      local_188 = &local_188;
      local_180 = &local_188;
      local_130 = &local_130;
      local_128 = &local_130;
      uVar4 = __list_add_valid(&local_a0,&local_188,&local_188);
      if ((uVar4 & 1) != 0) {
        local_188 = &local_a0;
        local_180 = &local_a0;
        local_a0 = &local_188;
        local_98 = &local_188;
      }
      iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_188);
      if (iVar3 == 0) {
        if (((readbuf._7_1_ == 'S') && ((char)DAT_001109f9 == 'u')) &&
           ((DAT_001109f9._1_1_ == 'n' && (DAT_001109f9._2_1_ == 'W')))) {
          printk(&DAT_0011399f,"sf_read_sensor_id",0xda);
        }
        __const_udelay(0x418958);
        DAT_00110a0e._1_1_ = 0;
        DAT_00110a0e._2_6_ = 0;
        DAT_00110a16._0_1_ = 0;
        DAT_00110a16._1_1_ = 0;
        DAT_00110a0e._0_1_ = 0x41;
        DAT_00110a0c = 0x120;
        writebuf = 0x2009a65;
        readbuf = 0;
        DAT_001109f9 = 0;
        uStack_100 = 0;
        local_f8 = 0;
        uStack_f0 = 0;
        local_e8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        local_c8 = 0;
        local_b8 = 0;
        uStack_b0 = 0;
        local_a8 = 0;
        local_a0 = (undefined8 ***)0x0;
        local_98 = (undefined8 ***)0x0;
        uStack_90 = 0;
        local_88 = 0;
        *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
        uStack_120 = 0;
        local_138 = 0;
        local_148 = 0;
        uStack_140 = 0;
        local_158 = 0;
        uStack_150 = 0;
        local_168 = 0;
        uStack_160 = 0;
        local_178 = 0;
        uStack_170 = 0;
        local_c0 = (ulong)tran_spi_speed;
        local_118 = &writebuf;
        puStack_110 = &readbuf;
        uStack_d0 = 0x50800;
        local_108 = 0xc;
        local_188 = &local_188;
        local_180 = &local_188;
        local_130 = &local_130;
        local_128 = &local_130;
        uVar4 = __list_add_valid(&local_a0,&local_188,&local_188);
        if ((uVar4 & 1) != 0) {
          local_188 = &local_a0;
          local_180 = &local_a0;
          local_a0 = &local_188;
          local_98 = &local_188;
        }
        iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_188);
        if (iVar3 != 0) {
          uVar6 = 0xe5;
          puVar5 = &DAT_00119219;
          goto LAB_0010b088;
        }
        if (readbuf._7_1_ == -0x6d) {
          puVar5 = &DAT_00112141;
          uVar6 = 0xee;
          goto LAB_0010b134;
        }
        if (readbuf._7_1_ == -0x69) {
          puVar5 = &DAT_001132ac;
          uVar6 = 0xf2;
          goto LAB_0010b134;
        }
        if (readbuf._7_1_ == -0x6b) {
          puVar5 = &DAT_001132ac;
          uVar6 = 0xea;
          goto LAB_0010b134;
        }
      }
      else {
        uVar6 = 0xd5;
        puVar5 = &DAT_00113d1f;
LAB_0010b088:
        printk(puVar5,"sf_read_sensor_id",uVar6);
      }
      bVar1 = false;
    }
    else {
      uVar6 = 0xa4;
      puVar5 = &DAT_00114251;
LAB_0010aa30:
      printk(puVar5,"sf_read_sensor_id",uVar6);
    }
    bVar2 = 0xfffffffe < uVar8;
    uVar8 = uVar8 + 1;
    if (bVar2) {
LAB_0010b138:
      uVar6 = DAT_001109f9;
      *param_1 = readbuf;
      param_1[1] = uVar6;
      if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return 0;
    }
  } while( true );
}

