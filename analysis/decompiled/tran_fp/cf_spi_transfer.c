// cf_spi_transfer  entry=0010b7c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cf_spi_transfer(undefined8 *param_1)

{
  int iVar1;
  ulong uVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  code *pcVar4;
  int iVar5;
  undefined8 unaff_x30;
  undefined8 ***local_180;
  undefined8 ***local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 ***local_128;
  undefined8 ***local_120;
  undefined8 uStack_118;
  undefined2 *local_110;
  undefined8 *puStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  ulong local_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 ***local_98;
  undefined8 ***local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined2 local_78;
  undefined1 local_76;
  undefined4 local_75;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  pcVar4 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar4 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar4);
  }
  (*pcVar4)(g_tran_fp_datap,2000,5000);
  local_78 = 0;
  local_76 = 0;
  local_75 = 0;
  printk(&DAT_001132d6,"chipone_read_sensor_id",0x74);
  iVar5 = 4;
  do {
    DAT_00110bea = 0;
    _DAT_00110beb = 0;
    DAT_00110bf0._0_3_ = 0;
    DAT_00110bf0._3_5_ = 0;
    writebuf_406 = 0x5508;
    readbuf_405 = 0;
    DAT_00110be0 = 0;
    uStack_f8 = 0;
    local_f0 = 0;
    uStack_e8 = 0;
    local_e0 = 0;
    uStack_d8 = 0;
    local_d0 = 0;
    local_c0 = 0;
    local_b0 = 0;
    uStack_a8 = 0;
    local_a0 = 0;
    local_98 = (undefined8 ***)0x0;
    local_90 = (undefined8 ***)0x0;
    uStack_88 = 0;
    local_80 = 0;
    *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
    uStack_118 = 0;
    local_130 = 0;
    local_140 = 0;
    uStack_138 = 0;
    local_150 = 0;
    uStack_148 = 0;
    local_160 = 0;
    uStack_158 = 0;
    local_170 = 0;
    uStack_168 = 0;
    local_b8 = (ulong)tran_spi_speed;
    local_110 = &writebuf_406;
    puStack_108 = &readbuf_405;
    uStack_c8 = 0x50800;
    local_100 = 6;
    local_180 = &local_180;
    local_178 = &local_180;
    local_128 = &local_128;
    local_120 = &local_128;
    uVar2 = __list_add_valid(&local_98,&local_180,&local_180);
    if ((uVar2 & 1) != 0) {
      local_180 = &local_98;
      local_178 = &local_98;
      local_98 = &local_180;
      local_90 = &local_180;
    }
    iVar1 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_180);
    if (iVar1 == 0) {
      readbuf_405 = 0;
      DAT_00110be0 = 0;
      _DAT_00110beb = 0;
      DAT_00110bf0._0_3_ = 0;
      DAT_00110bf0._3_5_ = 0;
      writebuf_406 = local_78;
      DAT_00110bea = local_76;
      uStack_f8 = 0;
      local_f0 = 0;
      uStack_e8 = 0;
      local_e0 = 0;
      uStack_d8 = 0;
      local_d0 = 0;
      local_c0 = 0;
      local_b0 = 0;
      uStack_a8 = 0;
      local_a0 = 0;
      local_98 = (undefined8 ***)0x0;
      local_90 = (undefined8 ***)0x0;
      uStack_88 = 0;
      local_80 = 0;
      *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
      uStack_118 = 0;
      local_130 = 0;
      local_140 = 0;
      uStack_138 = 0;
      local_150 = 0;
      uStack_148 = 0;
      local_160 = 0;
      uStack_158 = 0;
      local_170 = 0;
      uStack_168 = 0;
      local_b8 = (ulong)tran_spi_speed;
      local_110 = &writebuf_406;
      puStack_108 = &readbuf_405;
      uStack_c8 = 0x50800;
      local_100 = 7;
      local_180 = &local_180;
      local_178 = &local_180;
      local_128 = &local_128;
      local_120 = &local_128;
      uVar2 = __list_add_valid(&local_98,&local_180,&local_180);
      if ((uVar2 & 1) != 0) {
        local_180 = &local_98;
        local_178 = &local_98;
        local_98 = &local_180;
        local_90 = &local_180;
      }
      iVar1 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_180);
      if (iVar1 != 0) {
        uVar3 = 0x85;
        goto LAB_0010baa0;
      }
      printk(&DAT_00118924,"chipone_read_sensor_id",0x88,readbuf_405._1_1_,readbuf_405._2_1_,iVar5);
      if (readbuf_405._1_1_ - 0x71 < 3) {
        printk(&DAT_00116317,"chipone_read_sensor_id",0x8a);
        goto LAB_0010bac0;
      }
    }
    else {
      uVar3 = 0x7c;
LAB_0010baa0:
      printk(&DAT_00119219,"chipone_read_sensor_id",uVar3);
    }
    iVar5 = iVar5 + -1;
    if (iVar5 == -1) {
LAB_0010bac0:
      uVar3 = DAT_00110be0;
      *param_1 = readbuf_405;
      param_1[1] = uVar3;
      if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return 0;
    }
  } while( true );
}

