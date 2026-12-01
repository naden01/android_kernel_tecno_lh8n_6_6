// ftf_spi_transfer  entry=0010d144

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 ftf_spi_transfer(undefined8 *param_1)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  ulong uVar5;
  undefined *puVar6;
  undefined8 uVar7;
  int iVar8;
  undefined8 *in_x18;
  code *pcVar9;
  undefined8 unaff_x30;
  undefined8 ***local_178;
  undefined8 ***local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 ***local_120;
  undefined8 ***local_118;
  undefined8 uStack_110;
  undefined4 *local_108;
  undefined8 *puStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulong local_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 ***local_90;
  undefined8 ***local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  pcVar9 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar9 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar9);
  }
  (*pcVar9)(g_tran_fp_datap,5000,3000);
  __const_udelay(0x8312b0);
  iVar8 = 3;
  do {
    pcVar9 = *(code **)(g_tran_fp_datap + 0x348);
    if (0xd < ((ulong)(pcVar9 + -0x10ff00) >> 3 | (long)pcVar9 << 0x3d)) {
      __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar9);
    }
    (*pcVar9)(g_tran_fp_datap);
    msleep(5);
    pcVar9 = *(code **)(g_tran_fp_datap + 0x318);
    if (1 < ((ulong)(pcVar9 + -0x10fe28) >> 3 | (long)pcVar9 << 0x3d)) {
      __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar9);
    }
    (*pcVar9)(g_tran_fp_datap,1);
    msleep(10);
    pcVar9 = *(code **)(g_tran_fp_datap + 0x340);
    if (pcVar9 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
      __cfi_slowpath(0xe4a4acbb66f7559b,pcVar9);
    }
    (*pcVar9)(g_tran_fp_datap,1000,10000);
    iVar4 = 0;
    do {
      _DAT_00110c4c = 0;
      DAT_00110c50._0_2_ = 0;
      DAT_00110c50._2_2_ = 0;
      DAT_00110c50._4_1_ = 0;
      DAT_00110c50._5_1_ = 0;
      DAT_00110c50._6_2_ = 0;
      writebuf_506 = 0xafdf609;
      readbuf_505 = 0;
      DAT_00110c40 = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_c8 = 0;
      local_b8 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_98 = 0;
      local_90 = (undefined8 ***)0x0;
      local_88 = (undefined8 ***)0x0;
      uStack_80 = 0;
      local_78 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_110 = 0;
      local_128 = 0;
      local_138 = 0;
      uStack_130 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_b0 = (ulong)tran_spi_speed;
      local_108 = &writebuf_506;
      puStack_100 = &readbuf_505;
      uStack_c0 = 0x50800;
      local_f8 = 4;
      local_178 = &local_178;
      local_170 = &local_178;
      local_120 = &local_120;
      local_118 = &local_120;
      uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
      if ((uVar5 & 1) != 0) {
        local_178 = &local_90;
        local_170 = &local_90;
        local_90 = &local_178;
        local_88 = &local_178;
      }
      iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
      if (iVar3 == 0) {
        _DAT_00110c4c = 0;
        DAT_00110c50._0_2_ = 0;
        DAT_00110c50._2_2_ = 0;
        DAT_00110c50._4_1_ = 0;
        DAT_00110c50._5_1_ = 0;
        DAT_00110c50._6_2_ = 0;
        writebuf_506 = 0x7ffef609;
        readbuf_505 = 0;
        DAT_00110c40 = 0;
        uStack_f0 = 0;
        local_e8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        uStack_d0 = 0;
        local_c8 = 0;
        local_b8 = 0;
        local_a8 = 0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = (undefined8 ***)0x0;
        local_88 = (undefined8 ***)0x0;
        uStack_80 = 0;
        local_78 = 0;
        *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
        uStack_110 = 0;
        local_128 = 0;
        local_138 = 0;
        uStack_130 = 0;
        local_148 = 0;
        uStack_140 = 0;
        local_158 = 0;
        uStack_150 = 0;
        local_168 = 0;
        uStack_160 = 0;
        local_b0 = (ulong)tran_spi_speed;
        local_108 = &writebuf_506;
        puStack_100 = &readbuf_505;
        uStack_c0 = 0x50800;
        local_f8 = 4;
        local_178 = &local_178;
        local_170 = &local_178;
        local_120 = &local_120;
        local_118 = &local_120;
        uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
        if ((uVar5 & 1) != 0) {
          local_178 = &local_90;
          local_170 = &local_90;
          local_90 = &local_178;
          local_88 = &local_178;
        }
        iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
        if (iVar3 != 0) {
          uVar7 = 0x6e;
          goto LAB_0010d274;
        }
        msleep(1);
        writebuf_506 = 0xfef708;
        readbuf_505 = 0;
        DAT_00110c40 = 0;
        DAT_00110c50._0_2_ = 0;
        DAT_00110c50._2_2_ = 0;
        DAT_00110c50._4_1_ = 0;
        DAT_00110c50._5_1_ = 0;
        DAT_00110c50._6_2_ = 0;
        _DAT_00110c4c = 0;
        uStack_f0 = 0;
        local_e8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        uStack_d0 = 0;
        local_c8 = 0;
        local_b8 = 0;
        local_a8 = 0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = (undefined8 ***)0x0;
        local_88 = (undefined8 ***)0x0;
        uStack_80 = 0;
        local_78 = 0;
        *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
        uStack_110 = 0;
        local_128 = 0;
        local_138 = 0;
        uStack_130 = 0;
        local_148 = 0;
        uStack_140 = 0;
        local_158 = 0;
        uStack_150 = 0;
        local_168 = 0;
        uStack_160 = 0;
        local_108 = &writebuf_506;
        puStack_100 = &readbuf_505;
        uStack_c0 = 0x50800;
        local_b0 = (ulong)tran_spi_speed;
        local_f8 = 5;
        local_178 = &local_178;
        local_170 = &local_178;
        local_120 = &local_120;
        local_118 = &local_120;
        uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
        if ((uVar5 & 1) != 0) {
          local_178 = &local_90;
          local_170 = &local_90;
          local_90 = &local_178;
          local_88 = &local_178;
        }
        iVar3 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
        if (iVar3 != 0) {
          uVar7 = 0x78;
          goto LAB_0010d274;
        }
        if (readbuf_505._4_1_ == '\x7f') {
          uVar7 = 0x7f;
          puVar6 = &DAT_00114558;
          goto LAB_0010d5ac;
        }
        printk(&DAT_00113dc9,"ftf_read_sensor_id",0x7c,readbuf_505._4_1_,iVar4);
      }
      else {
        uVar7 = 0x65;
LAB_0010d274:
        printk(&DAT_00119219,"ftf_read_sensor_id",uVar7);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 != 5);
    uVar7 = 0x83;
    puVar6 = &DAT_0011496f;
LAB_0010d5ac:
    printk(puVar6,"ftf_read_sensor_id",uVar7);
    readbuf_505 = 0;
    DAT_00110c40 = 0;
    _DAT_00110c4c = 0;
    DAT_00110c50._0_2_ = 0;
    DAT_00110c50._2_2_ = 0;
    DAT_00110c50._4_1_ = 0;
    DAT_00110c50._5_1_ = 0;
    DAT_00110c50._6_2_ = 0;
    writebuf_506 = 0x1c6f609;
    uStack_f0 = 0;
    local_e8 = 0;
    uStack_e0 = 0;
    local_d8 = 0;
    uStack_d0 = 0;
    local_c8 = 0;
    local_b8 = 0;
    local_a8 = 0;
    uStack_a0 = 0;
    local_98 = 0;
    local_90 = (undefined8 ***)0x0;
    local_88 = (undefined8 ***)0x0;
    uStack_80 = 0;
    local_78 = 0;
    *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
    uStack_110 = 0;
    local_128 = 0;
    local_138 = 0;
    uStack_130 = 0;
    local_148 = 0;
    uStack_140 = 0;
    local_158 = 0;
    uStack_150 = 0;
    local_168 = 0;
    uStack_160 = 0;
    local_b0 = (ulong)tran_spi_speed;
    local_108 = &writebuf_506;
    puStack_100 = &readbuf_505;
    uStack_c0 = 0x50800;
    local_f8 = 4;
    local_178 = &local_178;
    local_170 = &local_178;
    local_120 = &local_120;
    local_118 = &local_120;
    uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
    if ((uVar5 & 1) != 0) {
      local_178 = &local_90;
      local_170 = &local_90;
      local_90 = &local_178;
      local_88 = &local_178;
    }
    iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
    if (iVar4 == 0) {
      msleep(4);
      writebuf_506 = 0xc6f708;
      readbuf_505 = 0;
      DAT_00110c40 = 0;
      DAT_00110c50._0_2_ = 0;
      DAT_00110c50._2_2_ = 0;
      DAT_00110c50._4_1_ = 0;
      DAT_00110c50._5_1_ = 0;
      DAT_00110c50._6_2_ = 0;
      _DAT_00110c4c = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_c8 = 0;
      local_b8 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_98 = 0;
      local_90 = (undefined8 ***)0x0;
      local_88 = (undefined8 ***)0x0;
      uStack_80 = 0;
      local_78 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_110 = 0;
      local_128 = 0;
      local_138 = 0;
      uStack_130 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_108 = &writebuf_506;
      puStack_100 = &readbuf_505;
      uStack_c0 = 0x50800;
      local_b0 = (ulong)tran_spi_speed;
      local_f8 = 5;
      local_178 = &local_178;
      local_170 = &local_178;
      local_120 = &local_120;
      local_118 = &local_120;
      uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
      if ((uVar5 & 1) != 0) {
        local_178 = &local_90;
        local_170 = &local_90;
        local_90 = &local_178;
        local_88 = &local_178;
      }
      iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
      if (iVar4 != 0) {
        uVar7 = 0x95;
        goto LAB_0010d7d8;
      }
      if (readbuf_505._4_1_ != '\x01') {
        printk(&DAT_001166d6,"ftf_read_sensor_id",0x99,readbuf_505._4_1_,0);
        goto LAB_0010d7ec;
      }
LAB_0010dc0c:
      uVar7 = 0x9c;
      puVar6 = &DAT_00116b7e;
    }
    else {
      uVar7 = 0x8c;
LAB_0010d7d8:
      printk(&DAT_00119219,"ftf_read_sensor_id",uVar7);
LAB_0010d7ec:
      readbuf_505 = 0;
      DAT_00110c40 = 0;
      _DAT_00110c4c = 0;
      DAT_00110c50._0_2_ = 0;
      DAT_00110c50._2_2_ = 0;
      DAT_00110c50._4_1_ = 0;
      DAT_00110c50._5_1_ = 0;
      DAT_00110c50._6_2_ = 0;
      writebuf_506 = 0x1c6f609;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_c8 = 0;
      local_b8 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_98 = 0;
      local_90 = (undefined8 ***)0x0;
      local_88 = (undefined8 ***)0x0;
      uStack_80 = 0;
      local_78 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_110 = 0;
      local_128 = 0;
      local_138 = 0;
      uStack_130 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_b0 = (ulong)tran_spi_speed;
      local_108 = &writebuf_506;
      puStack_100 = &readbuf_505;
      uStack_c0 = 0x50800;
      local_f8 = 4;
      local_178 = &local_178;
      local_170 = &local_178;
      local_120 = &local_120;
      local_118 = &local_120;
      uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
      if ((uVar5 & 1) != 0) {
        local_178 = &local_90;
        local_170 = &local_90;
        local_90 = &local_178;
        local_88 = &local_178;
      }
      iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
      if (iVar4 == 0) {
        msleep(4);
        writebuf_506 = 0xc6f708;
        readbuf_505 = 0;
        DAT_00110c40 = 0;
        DAT_00110c50._0_2_ = 0;
        DAT_00110c50._2_2_ = 0;
        DAT_00110c50._4_1_ = 0;
        DAT_00110c50._5_1_ = 0;
        DAT_00110c50._6_2_ = 0;
        _DAT_00110c4c = 0;
        uStack_f0 = 0;
        local_e8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        uStack_d0 = 0;
        local_c8 = 0;
        local_b8 = 0;
        local_a8 = 0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = (undefined8 ***)0x0;
        local_88 = (undefined8 ***)0x0;
        uStack_80 = 0;
        local_78 = 0;
        *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
        uStack_110 = 0;
        local_128 = 0;
        local_138 = 0;
        uStack_130 = 0;
        local_148 = 0;
        uStack_140 = 0;
        local_158 = 0;
        uStack_150 = 0;
        local_168 = 0;
        uStack_160 = 0;
        local_108 = &writebuf_506;
        puStack_100 = &readbuf_505;
        uStack_c0 = 0x50800;
        local_b0 = (ulong)tran_spi_speed;
        local_f8 = 5;
        local_178 = &local_178;
        local_170 = &local_178;
        local_120 = &local_120;
        local_118 = &local_120;
        uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
        if ((uVar5 & 1) != 0) {
          local_178 = &local_90;
          local_170 = &local_90;
          local_90 = &local_178;
          local_88 = &local_178;
        }
        iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
        if (iVar4 != 0) {
          uVar7 = 0x95;
          goto LAB_0010da04;
        }
        if (readbuf_505._4_1_ == '\x01') goto LAB_0010dc0c;
        printk(&DAT_001166d6,"ftf_read_sensor_id",0x99,readbuf_505._4_1_,1);
      }
      else {
        uVar7 = 0x8c;
LAB_0010da04:
        printk(&DAT_00119219,"ftf_read_sensor_id",uVar7);
      }
      readbuf_505 = 0;
      DAT_00110c40 = 0;
      _DAT_00110c4c = 0;
      DAT_00110c50._0_2_ = 0;
      DAT_00110c50._2_2_ = 0;
      DAT_00110c50._4_1_ = 0;
      DAT_00110c50._5_1_ = 0;
      DAT_00110c50._6_2_ = 0;
      writebuf_506 = 0x1c6f609;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_c8 = 0;
      local_b8 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_98 = 0;
      local_90 = (undefined8 ***)0x0;
      local_88 = (undefined8 ***)0x0;
      uStack_80 = 0;
      local_78 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_110 = 0;
      local_128 = 0;
      local_138 = 0;
      uStack_130 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_b0 = (ulong)tran_spi_speed;
      local_108 = &writebuf_506;
      puStack_100 = &readbuf_505;
      uStack_c0 = 0x50800;
      local_f8 = 4;
      local_178 = &local_178;
      local_170 = &local_178;
      local_120 = &local_120;
      local_118 = &local_120;
      uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
      if ((uVar5 & 1) != 0) {
        local_178 = &local_90;
        local_170 = &local_90;
        local_90 = &local_178;
        local_88 = &local_178;
      }
      iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
      if (iVar4 == 0) {
        msleep(4);
        writebuf_506 = 0xc6f708;
        readbuf_505 = 0;
        DAT_00110c40 = 0;
        DAT_00110c50._0_2_ = 0;
        DAT_00110c50._2_2_ = 0;
        DAT_00110c50._4_1_ = 0;
        DAT_00110c50._5_1_ = 0;
        DAT_00110c50._6_2_ = 0;
        _DAT_00110c4c = 0;
        uStack_f0 = 0;
        local_e8 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        uStack_d0 = 0;
        local_c8 = 0;
        local_b8 = 0;
        local_a8 = 0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = (undefined8 ***)0x0;
        local_88 = (undefined8 ***)0x0;
        uStack_80 = 0;
        local_78 = 0;
        *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
        uStack_110 = 0;
        local_128 = 0;
        local_138 = 0;
        uStack_130 = 0;
        local_148 = 0;
        uStack_140 = 0;
        local_158 = 0;
        uStack_150 = 0;
        local_168 = 0;
        uStack_160 = 0;
        local_108 = &writebuf_506;
        puStack_100 = &readbuf_505;
        uStack_c0 = 0x50800;
        local_b0 = (ulong)tran_spi_speed;
        local_f8 = 5;
        local_178 = &local_178;
        local_170 = &local_178;
        local_120 = &local_120;
        local_118 = &local_120;
        uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
        if ((uVar5 & 1) != 0) {
          local_178 = &local_90;
          local_170 = &local_90;
          local_90 = &local_178;
          local_88 = &local_178;
        }
        iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
        if (iVar4 != 0) {
          uVar7 = 0x95;
          goto LAB_0010dc30;
        }
        if (readbuf_505._4_1_ == '\x01') goto LAB_0010dc0c;
        printk(&DAT_001166d6,"ftf_read_sensor_id",0x99,readbuf_505._4_1_,2);
      }
      else {
        uVar7 = 0x8c;
LAB_0010dc30:
        printk(&DAT_00119219,"ftf_read_sensor_id",uVar7);
      }
      uVar7 = 0xa1;
      puVar6 = &DAT_0011547f;
    }
    printk(puVar6,"ftf_read_sensor_id",uVar7);
    writebuf_506 = 0x849afa05;
    _DAT_00110c4c = 0xffff0000;
    DAT_00110c50._0_2_ = 0;
    DAT_00110c50._2_2_ = 0;
    DAT_00110c50._4_1_ = 0;
    DAT_00110c50._5_1_ = 0;
    DAT_00110c50._6_2_ = 0;
    readbuf_505 = 0;
    DAT_00110c40 = 0;
    uStack_f0 = 0;
    local_e8 = 0;
    uStack_e0 = 0;
    local_d8 = 0;
    uStack_d0 = 0;
    local_c8 = 0;
    local_b8 = 0;
    local_a8 = 0;
    uStack_a0 = 0;
    local_98 = 0;
    local_90 = (undefined8 ***)0x0;
    local_88 = (undefined8 ***)0x0;
    uStack_80 = 0;
    local_78 = 0;
    *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
    uStack_110 = 0;
    local_128 = 0;
    local_138 = 0;
    uStack_130 = 0;
    local_148 = 0;
    uStack_140 = 0;
    local_158 = 0;
    uStack_150 = 0;
    local_168 = 0;
    uStack_160 = 0;
    local_108 = &writebuf_506;
    puStack_100 = &readbuf_505;
    uStack_c0 = 0x50800;
    local_b0 = (ulong)tran_spi_speed;
    local_f8 = 8;
    local_178 = &local_178;
    local_170 = &local_178;
    local_120 = &local_120;
    local_118 = &local_120;
    uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
    if ((uVar5 & 1) != 0) {
      local_178 = &local_90;
      local_170 = &local_90;
      local_90 = &local_178;
      local_88 = &local_178;
    }
    iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
    if (iVar4 == 0) {
      writebuf_506 = 0x8b9afb04;
      _DAT_00110c4c = 0;
      readbuf_505 = 0;
      DAT_00110c40 = 0;
      DAT_00110c50._2_2_ = 0;
      DAT_00110c50._4_1_ = 0;
      DAT_00110c50._5_1_ = 0;
      DAT_00110c50._6_2_ = 0;
      DAT_00110c50._0_2_ = 0;
      uStack_f0 = 0;
      local_e8 = 0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_c8 = 0;
      local_b8 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_98 = 0;
      local_90 = (undefined8 ***)0x0;
      local_88 = (undefined8 ***)0x0;
      uStack_80 = 0;
      local_78 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_110 = 0;
      local_128 = 0;
      local_138 = 0;
      uStack_130 = 0;
      local_148 = 0;
      uStack_140 = 0;
      local_158 = 0;
      uStack_150 = 0;
      local_168 = 0;
      uStack_160 = 0;
      local_b0 = (ulong)tran_spi_speed;
      local_108 = &writebuf_506;
      puStack_100 = &readbuf_505;
      uStack_c0 = 0x50800;
      local_f8 = 10;
      local_178 = &local_178;
      local_170 = &local_178;
      local_120 = &local_120;
      local_118 = &local_120;
      uVar5 = __list_add_valid(&local_90,&local_178,&local_178);
      if ((uVar5 & 1) != 0) {
        local_178 = &local_90;
        local_170 = &local_90;
        local_90 = &local_178;
        local_88 = &local_178;
      }
      iVar4 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
      if (iVar4 != 0) {
        uVar7 = 0xb2;
        goto LAB_0010defc;
      }
      printk(&DAT_00114288,"ftf_read_sensor_id",0xb5,readbuf_505._6_1_,readbuf_505._7_1_);
      uVar1 = (((readbuf_505._6_2_ & 0xff00) << 8 | (uint)readbuf_505._6_2_ << 0x18) >> 0x10) -
              0x9362;
      if ((uVar1 < 0x38) && ((1L << ((ulong)uVar1 & 0x3f) & 0x98800000018001U) != 0)) {
        printk(&DAT_0011634e,"ftf_read_sensor_id",0xb8);
        goto LAB_0010e03c;
      }
      pcVar9 = *(code **)(g_tran_fp_datap + 0x348);
      if (0xd < ((ulong)(pcVar9 + -0x10ff00) >> 3 | (long)pcVar9 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar9);
      }
      (*pcVar9)(g_tran_fp_datap);
      msleep(5);
      pcVar9 = *(code **)(g_tran_fp_datap + 0x318);
      if (1 < ((ulong)(pcVar9 + -0x10fe28) >> 3 | (long)pcVar9 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar9);
      }
      (*pcVar9)(g_tran_fp_datap,0);
      msleep(100);
    }
    else {
      uVar7 = 0xaa;
LAB_0010defc:
      printk(&DAT_00119219,"ftf_read_sensor_id",uVar7);
    }
    bVar2 = iVar8 == 0;
    iVar8 = iVar8 + -1;
    if (bVar2) {
      pcVar9 = *(code **)(g_tran_fp_datap + 0x348);
      if (0xd < ((ulong)(pcVar9 + -0x10ff00) >> 3 | (long)pcVar9 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar9);
      }
      (*pcVar9)(g_tran_fp_datap);
      pcVar9 = *(code **)(g_tran_fp_datap + 0x318);
      if (1 < ((ulong)(pcVar9 + -0x10fe28) >> 3 | (long)pcVar9 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar9);
      }
      (*pcVar9)(g_tran_fp_datap,1);
LAB_0010e03c:
      uVar7 = DAT_00110c40;
      *param_1 = readbuf_505;
      param_1[1] = uVar7;
      if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return 0;
    }
  } while( true );
}

