// sif_spi_transfer  entry=0010e8c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 sif_spi_transfer(uint *param_1)

{
  uint uVar1;
  uint3 uVar2;
  uint3 uVar3;
  byte bVar4;
  ulong uVar5;
  code *pcVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 ***local_158;
  undefined8 ***local_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 ***local_100;
  undefined8 ***local_f8;
  undefined8 uStack_f0;
  undefined1 *local_e8;
  undefined1 *puStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  ulong local_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 ***local_70;
  undefined8 ***local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined1 local_50;
  undefined4 local_4f;
  byte local_4b;
  undefined1 uStack_4a;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  pcVar6 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar6 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar6);
  }
  (*pcVar6)(g_tran_fp_datap,5000,3000);
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0;
  local_b8 = 0;
  uStack_b0 = 0;
  local_a8 = 0;
  local_98 = 0;
  local_88 = 0;
  uStack_80 = 0;
  local_78 = 0;
  local_70 = (undefined8 ***)0x0;
  local_68 = (undefined8 ***)0x0;
  uStack_60 = 0;
  local_58 = 0;
  local_50 = 0xfc;
  local_4f = 0;
  local_4b = 0;
  uStack_4a = 0;
  *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
  local_100 = &local_100;
  uStack_f0 = 0;
  local_108 = 0;
  local_118 = 0;
  uStack_110 = 0;
  local_128 = 0;
  uStack_120 = 0;
  local_138 = 0;
  uStack_130 = 0;
  local_148 = 0;
  uStack_140 = 0;
  uStack_a0 = 0x50800;
  local_90 = (ulong)tran_spi_speed;
  local_d8 = 7;
  local_158 = &local_158;
  local_150 = &local_158;
  local_f8 = local_100;
  local_e8 = &local_50;
  puStack_e0 = &local_50;
  uVar5 = __list_add_valid(&local_70,&local_158,&local_158);
  if ((uVar5 & 1) != 0) {
    local_158 = &local_70;
    local_150 = &local_70;
    local_70 = &local_158;
    local_68 = &local_158;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_158);
  bVar4 = local_4b;
  uVar3 = local_4f._1_3_;
  uVar1 = (local_4f._1_3_ & 0xff00) >> 8;
  uVar2 = local_4f._1_3_ >> 0x10;
  printk(&DAT_00113691,"sif_spi_transfer",0xa1,"sif_spi_transfer",local_4f._1_3_ & 0xff,uVar1,
         (uint)uVar2,local_4b);
  *param_1 = (uint)bVar4 << 0x18 | (uint)uVar2 << 0x10 | uVar3 & 0xff | uVar1 << 8;
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

