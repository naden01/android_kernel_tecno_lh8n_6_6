// cdf_spi_transfer  entry=0010bf08

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cdf_spi_transfer(undefined4 *param_1)

{
  ulong uVar1;
  undefined8 *in_x18;
  code *pcVar2;
  undefined8 unaff_x30;
  char local_17c [4];
  undefined1 local_178 [4];
  undefined4 local_174;
  undefined8 ***local_170;
  undefined8 ***local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 ***local_118;
  undefined8 ***local_110;
  undefined8 uStack_108;
  undefined4 *local_100;
  char *local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  ulong local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 ***local_88;
  undefined8 ***pppuStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_174 = 0x66666674;
  local_178[0] = 0x18;
  local_17c[0] = '\0';
  pcVar2 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar2 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar2);
  }
  (*pcVar2)(g_tran_fp_datap,1000,2000);
  local_e8 = 0;
  uStack_e0 = 0;
  local_d8 = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0;
  uStack_b0 = 0;
  uStack_a0 = 0;
  local_98 = 0;
  uStack_90 = 0;
  local_88 = (undefined8 ***)0x0;
  pppuStack_80 = (undefined8 ***)0x0;
  local_78 = 0;
  uStack_70 = 0;
  *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
  local_118 = &local_118;
  uStack_108 = 0;
  local_120 = 0;
  local_130 = 0;
  uStack_128 = 0;
  local_140 = 0;
  uStack_138 = 0;
  local_150 = 0;
  uStack_148 = 0;
  local_160 = 0;
  uStack_158 = 0;
  local_100 = (undefined4 *)local_178;
  local_f8 = local_17c;
  local_a8 = (ulong)tran_spi_speed;
  local_b8 = 0x50800;
  local_f0 = 1;
  local_170 = &local_170;
  local_168 = &local_170;
  local_110 = local_118;
  uVar1 = __list_add_valid(&local_88,&local_170,&local_170);
  if ((uVar1 & 1) != 0) {
    local_170 = &local_88;
    local_168 = &local_88;
    local_88 = &local_170;
    pppuStack_80 = &local_170;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_170);
  __const_udelay(0x418958);
  printk(&DAT_00113307,"cdf_spi_transfer",0x3e,local_17c[0]);
  local_e8 = 0;
  uStack_e0 = 0;
  local_d8 = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0;
  uStack_b0 = 0;
  uStack_a0 = 0;
  local_98 = 0;
  uStack_90 = 0;
  local_88 = (undefined8 ***)0x0;
  pppuStack_80 = (undefined8 ***)0x0;
  local_78 = 0;
  uStack_70 = 0;
  local_118 = &local_118;
  *(undefined1 **)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = &tran_chip_config;
  uStack_108 = 0;
  local_120 = 0;
  local_130 = 0;
  uStack_128 = 0;
  local_140 = 0;
  uStack_138 = 0;
  local_150 = 0;
  uStack_148 = 0;
  local_160 = 0;
  uStack_158 = 0;
  local_100 = &local_174;
  local_b8 = 0x50800;
  local_a8 = (ulong)tran_spi_speed;
  local_f0 = 4;
  local_170 = &local_170;
  local_168 = &local_170;
  local_110 = local_118;
  local_f8 = (char *)local_100;
  uVar1 = __list_add_valid(&local_88,&local_170,&local_170);
  if ((uVar1 & 1) != 0) {
    local_170 = &local_88;
    local_168 = &local_88;
    local_88 = &local_170;
    pppuStack_80 = &local_170;
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_170);
  printk(&DAT_00116394,"cdf_spi_transfer",0x40,(undefined1)local_174,local_174._1_1_,local_174._2_1_
         ,local_174._3_1_);
  if (local_17c[0] == '\x01') {
    *param_1 = local_174;
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

