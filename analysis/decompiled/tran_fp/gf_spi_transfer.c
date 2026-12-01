// gf_spi_transfer  entry=00109e84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 gf_spi_transfer(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  ulong uVar4;
  undefined8 *in_x18;
  code *pcVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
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
  undefined4 *puStack_100;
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
  pcVar5 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar5 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar5);
  }
  (*pcVar5)(g_tran_fp_datap,10000,10000);
  puVar6 = *(undefined4 **)(g_tran_fp_datap + 0x140);
  *puVar6 = 0xf0;
  puVar7 = puVar6 + 1;
  *(undefined1 *)puVar7 = 0xf1;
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
  local_120 = &local_120;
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
  uStack_c0 = 0x50800;
  local_f8 = 3;
  local_178 = &local_178;
  local_170 = &local_178;
  local_118 = local_120;
  local_108 = puVar6;
  puStack_100 = puVar6;
  uVar4 = __list_add_valid(&local_90,&local_178,&local_178);
  if ((uVar4 & 1) != 0) {
    local_178 = &local_90;
    local_170 = &local_90;
    local_90 = &local_178;
    local_88 = &local_178;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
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
  local_120 = &local_120;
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
  uStack_c0 = 0x50800;
  local_b0 = (ulong)tran_spi_speed;
  local_f8 = 5;
  local_178 = &local_178;
  local_170 = &local_178;
  local_118 = local_120;
  local_108 = puVar7;
  puStack_100 = puVar7;
  uVar4 = __list_add_valid(&local_90,&local_178,&local_178);
  if ((uVar4 & 1) != 0) {
    local_178 = &local_90;
    local_170 = &local_90;
    local_90 = &local_178;
    local_88 = &local_178;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_178);
  uVar1 = *(uint *)((long)puVar6 + 5);
  uVar2 = uVar1 >> 8 & 0xff;
  uVar3 = uVar1 >> 0x10 & 0xff;
  printk(&DAT_00118dab,"gf_spi_transfer",0xb0,"gf_spi_transfer",uVar1 & 0xff,uVar2,uVar3,
         uVar1 >> 0x18);
  *param_1 = uVar1 & 0xff000000 | uVar3 << 0x10 | uVar1 & 0xff | uVar2 << 8;
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

