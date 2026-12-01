// ram_update_show  entry=001125ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 ram_update_show(long param_1,undefined8 param_2,char *param_3)

{
  undefined8 uVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  undefined8 *in_x18;
  long lVar5;
  code *pcVar6;
  ulong uVar7;
  long lVar8;
  uint uVar9;
  undefined8 unaff_x30;
  char local_4e0 [8];
  char local_4d8 [104];
  byte local_470 [1024];
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  lVar8 = *(long *)(param_1 + 0x98);
  lVar5 = lVar8 + -0xb0;
  memset(local_470,0,0x400);
  local_4d8[0x60] = '\0';
  local_4d8[0x61] = '\0';
  local_4d8[0x62] = '\0';
  local_4d8[99] = '\0';
  local_4d8[0x50] = '\0';
  local_4d8[0x51] = '\0';
  local_4d8[0x52] = '\0';
  local_4d8[0x53] = '\0';
  local_4d8[0x54] = '\0';
  local_4d8[0x55] = '\0';
  local_4d8[0x56] = '\0';
  local_4d8[0x57] = '\0';
  local_4d8[0x58] = '\0';
  local_4d8[0x59] = '\0';
  local_4d8[0x5a] = '\0';
  local_4d8[0x5b] = '\0';
  local_4d8[0x5c] = '\0';
  local_4d8[0x5d] = '\0';
  local_4d8[0x5e] = '\0';
  local_4d8[0x5f] = '\0';
  local_4d8[0x40] = '\0';
  local_4d8[0x41] = '\0';
  local_4d8[0x42] = '\0';
  local_4d8[0x43] = '\0';
  local_4d8[0x44] = '\0';
  local_4d8[0x45] = '\0';
  local_4d8[0x46] = '\0';
  local_4d8[0x47] = '\0';
  local_4d8[0x48] = '\0';
  local_4d8[0x49] = '\0';
  local_4d8[0x4a] = '\0';
  local_4d8[0x4b] = '\0';
  local_4d8[0x4c] = '\0';
  local_4d8[0x4d] = '\0';
  local_4d8[0x4e] = '\0';
  local_4d8[0x4f] = '\0';
  local_4d8[0x30] = '\0';
  local_4d8[0x31] = '\0';
  local_4d8[0x32] = '\0';
  local_4d8[0x33] = '\0';
  local_4d8[0x34] = '\0';
  local_4d8[0x35] = '\0';
  local_4d8[0x36] = '\0';
  local_4d8[0x37] = '\0';
  local_4d8[0x38] = '\0';
  local_4d8[0x39] = '\0';
  local_4d8[0x3a] = '\0';
  local_4d8[0x3b] = '\0';
  local_4d8[0x3c] = '\0';
  local_4d8[0x3d] = '\0';
  local_4d8[0x3e] = '\0';
  local_4d8[0x3f] = '\0';
  local_4d8[0x20] = '\0';
  local_4d8[0x21] = '\0';
  local_4d8[0x22] = '\0';
  local_4d8[0x23] = '\0';
  local_4d8[0x24] = '\0';
  local_4d8[0x25] = '\0';
  local_4d8[0x26] = '\0';
  local_4d8[0x27] = '\0';
  local_4d8[0x28] = '\0';
  local_4d8[0x29] = '\0';
  local_4d8[0x2a] = '\0';
  local_4d8[0x2b] = '\0';
  local_4d8[0x2c] = '\0';
  local_4d8[0x2d] = '\0';
  local_4d8[0x2e] = '\0';
  local_4d8[0x2f] = '\0';
  local_4d8[0x10] = '\0';
  local_4d8[0x11] = '\0';
  local_4d8[0x12] = '\0';
  local_4d8[0x13] = '\0';
  local_4d8[0x14] = '\0';
  local_4d8[0x15] = '\0';
  local_4d8[0x16] = '\0';
  local_4d8[0x17] = '\0';
  local_4d8[0x18] = '\0';
  local_4d8[0x19] = '\0';
  local_4d8[0x1a] = '\0';
  local_4d8[0x1b] = '\0';
  local_4d8[0x1c] = '\0';
  local_4d8[0x1d] = '\0';
  local_4d8[0x1e] = '\0';
  local_4d8[0x1f] = '\0';
  local_4d8[0] = '\0';
  local_4d8[1] = '\0';
  local_4d8[2] = '\0';
  local_4d8[3] = '\0';
  local_4d8[4] = '\0';
  local_4d8[5] = '\0';
  local_4d8[6] = '\0';
  local_4d8[7] = '\0';
  local_4d8[8] = '\0';
  local_4d8[9] = '\0';
  local_4d8[10] = '\0';
  local_4d8[0xb] = '\0';
  local_4d8[0xc] = '\0';
  local_4d8[0xd] = '\0';
  local_4d8[0xe] = '\0';
  local_4d8[0xf] = '\0';
  local_4e0[4] = '\0';
  local_4e0[5] = '\0';
  local_4e0[0] = '\0';
  local_4e0[1] = '\0';
  local_4e0[2] = '\0';
  local_4e0[3] = '\0';
  mutex_lock();
  uVar1 = s_Please_cat_log_00119946._8_8_;
  *(undefined8 *)param_3 = s_Please_cat_log_00119946._0_8_;
  *(undefined8 *)(param_3 + 8) = uVar1;
  pcVar6 = *(code **)(*(long *)(lVar8 + 0x2d8) + 0x68);
  if (3 < ((ulong)(pcVar6 + -0x1149d0) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x79d8ee8be3446dc5,pcVar6);
  }
  (*pcVar6)(lVar5,1);
  pcVar6 = *(code **)(*(long *)(lVar8 + 0x2d8) + 0x48);
  if (0x21 < ((ulong)(pcVar6 + -0x1149f0) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar6);
  }
  (*pcVar6)(lVar5);
  pcVar6 = *(code **)(*(long *)(lVar8 + 0x2d8) + 0xf0);
  if (0x21 < ((ulong)(pcVar6 + -0x1149f0) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar6);
  }
  (*pcVar6)(lVar5);
  uVar3 = *(uint *)(lVar8 + 0x2cc);
  if (uVar3 != 0) {
    uVar9 = 0;
    do {
      uVar4 = uVar3 - uVar9;
      pcVar6 = *(code **)(*(long *)(lVar8 + 0x2d8) + 0xe8);
      if (0x3ff < uVar4) {
        uVar4 = 0x400;
      }
      if (3 < ((ulong)(pcVar6 + -0x114960) >> 3 | (long)pcVar6 << 0x3d)) {
        __cfi_slowpath(0xe61d4ccac280c9db,pcVar6);
      }
      (*pcVar6)(lVar5,local_470,uVar4);
      if (0 < (int)uVar4) {
        uVar7 = 0;
        do {
          while( true ) {
            sprintf(local_4e0,"0x%02X ",(uint)local_470[uVar7]);
            strcat(local_4d8,local_4e0);
            bVar2 = uVar4 - 1 == uVar7;
            uVar7 = uVar7 + 1;
            if ((bVar2) || ((uVar7 & 0xf) == 0)) break;
            if (uVar4 == uVar7) goto LAB_00112714;
          }
          printk(&DAT_0011ab25,"haptic_nv",0x731,"ram_update_show",local_4d8);
          local_4d8[0] = '\0';
          local_4d8[1] = '\0';
          local_4d8[2] = '\0';
          local_4d8[3] = '\0';
          local_4d8[4] = '\0';
          local_4d8[5] = '\0';
          local_4d8[6] = '\0';
          local_4d8[7] = '\0';
          local_4d8[8] = '\0';
          local_4d8[9] = '\0';
          local_4d8[10] = '\0';
          local_4d8[0xb] = '\0';
          local_4d8[0xc] = '\0';
          local_4d8[0xd] = '\0';
          local_4d8[0xe] = '\0';
          local_4d8[0xf] = '\0';
          local_4d8[0x10] = '\0';
          local_4d8[0x11] = '\0';
          local_4d8[0x12] = '\0';
          local_4d8[0x13] = '\0';
          local_4d8[0x14] = '\0';
          local_4d8[0x15] = '\0';
          local_4d8[0x16] = '\0';
          local_4d8[0x17] = '\0';
          local_4d8[0x18] = '\0';
          local_4d8[0x19] = '\0';
          local_4d8[0x1a] = '\0';
          local_4d8[0x1b] = '\0';
          local_4d8[0x1c] = '\0';
          local_4d8[0x1d] = '\0';
          local_4d8[0x1e] = '\0';
          local_4d8[0x1f] = '\0';
          local_4d8[0x20] = '\0';
          local_4d8[0x21] = '\0';
          local_4d8[0x22] = '\0';
          local_4d8[0x23] = '\0';
          local_4d8[0x24] = '\0';
          local_4d8[0x25] = '\0';
          local_4d8[0x26] = '\0';
          local_4d8[0x27] = '\0';
          local_4d8[0x28] = '\0';
          local_4d8[0x29] = '\0';
          local_4d8[0x2a] = '\0';
          local_4d8[0x2b] = '\0';
          local_4d8[0x2c] = '\0';
          local_4d8[0x2d] = '\0';
          local_4d8[0x2e] = '\0';
          local_4d8[0x2f] = '\0';
          local_4d8[0x30] = '\0';
          local_4d8[0x31] = '\0';
          local_4d8[0x32] = '\0';
          local_4d8[0x33] = '\0';
          local_4d8[0x34] = '\0';
          local_4d8[0x35] = '\0';
          local_4d8[0x36] = '\0';
          local_4d8[0x37] = '\0';
          local_4d8[0x38] = '\0';
          local_4d8[0x39] = '\0';
          local_4d8[0x3a] = '\0';
          local_4d8[0x3b] = '\0';
          local_4d8[0x3c] = '\0';
          local_4d8[0x3d] = '\0';
          local_4d8[0x3e] = '\0';
          local_4d8[0x3f] = '\0';
          local_4d8[0x40] = '\0';
          local_4d8[0x41] = '\0';
          local_4d8[0x42] = '\0';
          local_4d8[0x43] = '\0';
          local_4d8[0x44] = '\0';
          local_4d8[0x45] = '\0';
          local_4d8[0x46] = '\0';
          local_4d8[0x47] = '\0';
          local_4d8[0x48] = '\0';
          local_4d8[0x49] = '\0';
          local_4d8[0x4a] = '\0';
          local_4d8[0x4b] = '\0';
          local_4d8[0x4c] = '\0';
          local_4d8[0x4d] = '\0';
          local_4d8[0x4e] = '\0';
          local_4d8[0x4f] = '\0';
          local_4d8[0x50] = '\0';
          local_4d8[0x51] = '\0';
          local_4d8[0x52] = '\0';
          local_4d8[0x53] = '\0';
          local_4d8[0x54] = '\0';
          local_4d8[0x55] = '\0';
          local_4d8[0x56] = '\0';
          local_4d8[0x57] = '\0';
          local_4d8[0x58] = '\0';
          local_4d8[0x59] = '\0';
          local_4d8[0x5a] = '\0';
          local_4d8[0x5b] = '\0';
          local_4d8[0x5c] = '\0';
          local_4d8[0x5d] = '\0';
          local_4d8[0x5e] = '\0';
          local_4d8[0x5f] = '\0';
          local_4d8[0x60] = '\0';
          local_4d8[0x61] = '\0';
          local_4d8[0x62] = '\0';
          local_4d8[99] = '\0';
        } while (uVar4 != uVar7);
      }
LAB_00112714:
      uVar3 = *(uint *)(lVar8 + 0x2cc);
      uVar9 = uVar4 + uVar9;
    } while (uVar9 < uVar3);
  }
  pcVar6 = *(code **)(*(long *)(lVar8 + 0x2d8) + 0x68);
  if (3 < ((ulong)(pcVar6 + -0x1149d0) >> 3 | (long)pcVar6 << 0x3d)) {
    __cfi_slowpath(0x79d8ee8be3446dc5,pcVar6);
  }
  (*pcVar6)(lVar5,0);
  mutex_unlock(lVar8 + 0x210);
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0xf;
}

