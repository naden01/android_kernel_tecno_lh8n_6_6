// haptic_nv_read_reg_array  entry=0010af14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long haptic_nv_read_reg_array(long param_1,long param_2,long param_3,byte param_4,uint param_5)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 uVar5;
  long lVar6;
  undefined8 *in_x18;
  ulong uVar7;
  undefined8 unaff_x30;
  byte local_18c [4];
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined7 uStack_98;
  undefined1 local_91;
  undefined7 uStack_90;
  undefined8 local_88;
  byte *local_80;
  undefined1 local_78 [8];
  undefined8 *local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_70 = &local_188;
  local_68 = ___stack_chk_guard;
  uStack_90 = 0;
  local_a0 = 0;
  uStack_98 = 0;
  local_91 = 0;
  local_b0 = 0;
  uStack_a8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  local_d0 = 0;
  uStack_c8 = 0;
  local_e0 = 0;
  uStack_d8 = 0;
  local_f0 = 0;
  uStack_e8 = 0;
  local_100 = 0;
  uStack_f8 = 0;
  local_108 = 0;
  local_118 = 0;
  uStack_110 = 0;
  local_128 = 0;
  uStack_120 = 0;
  local_138 = 0;
  uStack_130 = 0;
  local_148 = 0;
  uStack_140 = 0;
  local_158 = 0;
  uStack_150 = 0;
  local_168 = 0;
  uStack_160 = 0;
  local_178 = 0;
  uStack_170 = 0;
  local_188 = 0;
  uStack_180 = 0;
  lVar6 = *(long *)(param_1 + 0x370);
  iVar1 = (param_5 & 0xff) - (uint)param_4;
  local_80 = local_18c;
  local_88 = (ulong)CONCAT42(0x10000,*(undefined2 *)(lVar6 + 2));
  local_78._4_2_ = (short)iVar1 + 1;
  local_78._0_4_ = 0x10000;
  local_78 = (undefined1  [8])CONCAT62((uint6)local_78._0_6_ >> 0x10,*(undefined2 *)(lVar6 + 2));
  local_18c[0] = param_4;
  iVar3 = i2c_transfer(*(undefined8 *)(lVar6 + 0x18),&local_88,2);
  if (iVar3 < 0) {
    puVar4 = &DAT_0011a4f1;
    uVar5 = 0x6b;
  }
  else {
    if (iVar3 == 2) goto joined_r0x0010b0e4;
    puVar4 = &DAT_0011a298;
    uVar5 = 0x6f;
  }
  printk(puVar4,"haptic_nv",uVar5,"haptic_nv_i2c_reads",local_18c[0]);
joined_r0x0010b0e4:
  if (-1 < iVar1) {
    uVar7 = 0;
    do {
      if (uVar7 == 0xff) {
                    /* WARNING: Does not return */
        pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x10b0f0);
        (*pcVar2)();
      }
      iVar3 = snprintf((char *)(param_2 + param_3),0x1000 - param_3,"reg:0x%02X=0x%02X\n",
                       (uint)param_4 + (int)uVar7,(uint)*(byte *)((long)&local_188 + uVar7));
      uVar7 = uVar7 + 1;
      param_3 = param_3 + iVar3;
    } while (iVar1 + 1 != uVar7);
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

