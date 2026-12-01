// tran_fp_spi_transfer  entry=0010853c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_fp_spi_transfer
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               uint param_5,long param_6,long param_7,undefined4 param_8)

{
  long ***ppplVar1;
  undefined8 uVar2;
  ulong uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  long ***local_1f8;
  long ***local_1f0;
  undefined8 local_1e8;
  undefined8 uStack_1e0;
  undefined8 local_1d8;
  undefined8 uStack_1d0;
  undefined8 local_1c8;
  undefined8 uStack_1c0;
  undefined8 local_1b8;
  undefined8 uStack_1b0;
  undefined8 local_1a8;
  undefined8 ***local_1a0;
  undefined8 ***local_198;
  undefined8 local_190;
  long local_188;
  long local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  long ***local_110;
  long ***ppplStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  ulong local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulong local_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  long ***local_78;
  long ***local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  uStack_d8 = 0;
  local_d0 = 0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  local_b0 = 0;
  local_a0 = 0;
  local_90 = 0;
  uStack_88 = 0;
  local_80 = 0;
  local_78 = (long ***)0x0;
  local_70 = (long ***)0x0;
  uStack_68 = 0;
  local_60 = 0;
  local_100 = 0;
  uStack_f8 = 0;
  local_110 = (long ***)0x0;
  ppplStack_108 = (long ***)0x0;
  local_120 = 0;
  uStack_118 = 0;
  local_130 = 0;
  uStack_128 = 0;
  local_140 = 0;
  uStack_138 = 0;
  local_150 = 0;
  uStack_148 = 0;
  local_160 = 0;
  uStack_158 = 0;
  local_170 = 0;
  uStack_168 = 0;
  local_180 = 0;
  local_178 = 0;
  *(undefined8 *)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = param_1;
  local_1a0 = &local_1a0;
  local_190 = 0;
  local_188 = 0;
  local_1a8 = 0;
  local_1b8 = 0;
  uStack_1b0 = 0;
  local_1c8 = 0;
  uStack_1c0 = 0;
  local_1d8 = 0;
  uStack_1d0 = 0;
  local_1e8 = 0;
  uStack_1e0 = 0;
  uStack_a8 = 0x50800;
  local_98 = (ulong)tran_spi_speed;
  local_e0 = (ulong)param_5;
  local_1f8 = (long ***)&local_1f8;
  local_1f0 = (long ***)&local_1f8;
  local_198 = local_1a0;
  local_f0 = param_3;
  uStack_e8 = param_4;
  uVar3 = __list_add_valid(&local_78,&local_1f8,&local_1f8);
  uVar2 = local_140;
  if ((uVar3 & 1) != 0) {
    local_1f8 = (long ***)&local_78;
    local_1f0 = (long ***)&local_78;
    local_78 = (long ***)&local_1f8;
    local_70 = (long ***)&local_1f8;
  }
  ppplVar1 = local_1f0;
  if (param_6 != 0 || param_7 != 0) {
    local_178 = CONCAT44(local_178._4_4_,param_8);
    local_140._4_4_ = SUB84(uVar2,4);
    local_140._0_4_ = CONCAT22(5,CONCAT11(8,(undefined1)local_140));
    local_130 = CONCAT44(local_130._4_4_,tran_spi_speed);
    local_188 = param_6;
    local_180 = param_7;
    uVar3 = __list_add_valid(&local_110,local_1f0,&local_1f8);
    if ((uVar3 & 1) != 0) {
      ppplStack_108 = ppplVar1;
      local_1f0 = (long ***)&local_110;
      local_110 = (long ***)&local_1f8;
      *ppplVar1 = (long **)&local_110;
    }
  }
  spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_1f8);
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

