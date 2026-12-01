// egf_spi_transfer  entry=0010f480

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 egf_spi_transfer(undefined2 *param_1)

{
  long lVar1;
  ulong uVar2;
  undefined8 *in_x18;
  code *pcVar3;
  undefined8 unaff_x30;
  undefined4 local_154;
  undefined8 ***local_150;
  undefined8 ***local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 ***local_f8;
  undefined8 ***local_f0;
  undefined8 uStack_e8;
  undefined4 *local_e0;
  undefined4 *puStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  ulong local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 ***local_68;
  undefined8 ***local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_154 = 0x20;
  pcVar3 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar3 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar3);
  }
  (*pcVar3)(g_tran_fp_datap,3000,12000);
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  local_b0 = 0;
  uStack_a8 = 0;
  local_a0 = 0;
  local_90 = 0;
  local_80 = 0;
  uStack_78 = 0;
  local_70 = 0;
  local_68 = (undefined8 ***)0x0;
  local_60 = (undefined8 ***)0x0;
  uStack_58 = 0;
  local_50 = 0;
  local_e0 = &local_154;
  *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
  local_f8 = &local_f8;
  uStack_e8 = 0;
  local_100 = 0;
  local_110 = 0;
  uStack_108 = 0;
  local_120 = 0;
  uStack_118 = 0;
  local_130 = 0;
  uStack_128 = 0;
  local_140 = 0;
  uStack_138 = 0;
  uStack_98 = 0x50800;
  local_88 = (ulong)tran_spi_speed;
  local_d0 = 4;
  local_150 = &local_150;
  local_148 = &local_150;
  local_f0 = local_f8;
  puStack_d8 = local_e0;
  uVar2 = __list_add_valid(&local_68,&local_150,&local_150);
  if ((uVar2 & 1) != 0) {
    local_150 = &local_68;
    local_148 = &local_68;
    local_68 = &local_150;
    local_60 = &local_150;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_150);
  printk(&DAT_00116394,"egf_spi_transfer",0x3b,(undefined1)local_154,local_154._1_1_,local_154._2_1_
         ,local_154._3_1_);
  lVar1 = ___stack_chk_guard;
  *param_1 = local_154._2_2_;
  if (lVar1 != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

