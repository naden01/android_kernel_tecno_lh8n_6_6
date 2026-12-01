// rfc_ta_read_device  entry=00101ff8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rfc_ta_read_device(long param_1,undefined1 param_2,uint param_3,void *param_4)

{
  code *pcVar1;
  undefined1 uVar2;
  byte bVar3;
  uint uVar4;
  ulong uVar5;
  undefined8 uVar6;
  char *pcVar7;
  undefined8 *in_x18;
  undefined8 *puVar8;
  ulong __n;
  int iVar9;
  undefined8 unaff_x30;
  byte local_170 [256];
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  local_170[0xf0] = 0;
  local_170[0xf1] = 0;
  local_170[0xf2] = 0;
  local_170[0xf3] = 0;
  local_170[0xf4] = 0;
  local_170[0xf5] = 0;
  local_170[0xf6] = 0;
  local_170[0xf7] = 0;
  local_170[0xf8] = 0;
  local_170[0xf9] = 0;
  local_170[0xfa] = 0;
  local_170[0xfb] = 0;
  local_170[0xfc] = 0;
  local_170[0xfd] = 0;
  local_170[0xfe] = 0;
  local_170[0xff] = 0;
  local_170[0xe0] = 0;
  local_170[0xe1] = 0;
  local_170[0xe2] = 0;
  local_170[0xe3] = 0;
  local_170[0xe4] = 0;
  local_170[0xe5] = 0;
  local_170[0xe6] = 0;
  local_170[0xe7] = 0;
  local_170[0xe8] = 0;
  local_170[0xe9] = 0;
  local_170[0xea] = 0;
  local_170[0xeb] = 0;
  local_170[0xec] = 0;
  local_170[0xed] = 0;
  local_170[0xee] = 0;
  local_170[0xef] = 0;
  local_170[0xd0] = 0;
  local_170[0xd1] = 0;
  local_170[0xd2] = 0;
  local_170[0xd3] = 0;
  local_170[0xd4] = 0;
  local_170[0xd5] = 0;
  local_170[0xd6] = 0;
  local_170[0xd7] = 0;
  local_170[0xd8] = 0;
  local_170[0xd9] = 0;
  local_170[0xda] = 0;
  local_170[0xdb] = 0;
  local_170[0xdc] = 0;
  local_170[0xdd] = 0;
  local_170[0xde] = 0;
  local_170[0xdf] = 0;
  local_170[0xc0] = 0;
  local_170[0xc1] = 0;
  local_170[0xc2] = 0;
  local_170[0xc3] = 0;
  local_170[0xc4] = 0;
  local_170[0xc5] = 0;
  local_170[0xc6] = 0;
  local_170[199] = 0;
  local_170[200] = 0;
  local_170[0xc9] = 0;
  local_170[0xca] = 0;
  local_170[0xcb] = 0;
  local_170[0xcc] = 0;
  local_170[0xcd] = 0;
  local_170[0xce] = 0;
  local_170[0xcf] = 0;
  local_170[0xb0] = 0;
  local_170[0xb1] = 0;
  local_170[0xb2] = 0;
  local_170[0xb3] = 0;
  local_170[0xb4] = 0;
  local_170[0xb5] = 0;
  local_170[0xb6] = 0;
  local_170[0xb7] = 0;
  local_170[0xb8] = 0;
  local_170[0xb9] = 0;
  local_170[0xba] = 0;
  local_170[0xbb] = 0;
  local_170[0xbc] = 0;
  local_170[0xbd] = 0;
  local_170[0xbe] = 0;
  local_170[0xbf] = 0;
  local_170[0xa0] = 0;
  local_170[0xa1] = 0;
  local_170[0xa2] = 0;
  local_170[0xa3] = 0;
  local_170[0xa4] = 0;
  local_170[0xa5] = 0;
  local_170[0xa6] = 0;
  local_170[0xa7] = 0;
  local_170[0xa8] = 0;
  local_170[0xa9] = 0;
  local_170[0xaa] = 0;
  local_170[0xab] = 0;
  local_170[0xac] = 0;
  local_170[0xad] = 0;
  local_170[0xae] = 0;
  local_170[0xaf] = 0;
  local_170[0x90] = 0;
  local_170[0x91] = 0;
  local_170[0x92] = 0;
  local_170[0x93] = 0;
  local_170[0x94] = 0;
  local_170[0x95] = 0;
  local_170[0x96] = 0;
  local_170[0x97] = 0;
  local_170[0x98] = 0;
  local_170[0x99] = 0;
  local_170[0x9a] = 0;
  local_170[0x9b] = 0;
  local_170[0x9c] = 0;
  local_170[0x9d] = 0;
  local_170[0x9e] = 0;
  local_170[0x9f] = 0;
  local_170[0x80] = 0;
  local_170[0x81] = 0;
  local_170[0x82] = 0;
  local_170[0x83] = 0;
  local_170[0x84] = 0;
  local_170[0x85] = 0;
  local_170[0x86] = 0;
  local_170[0x87] = 0;
  local_170[0x88] = 0;
  local_170[0x89] = 0;
  local_170[0x8a] = 0;
  local_170[0x8b] = 0;
  local_170[0x8c] = 0;
  local_170[0x8d] = 0;
  local_170[0x8e] = 0;
  local_170[0x8f] = 0;
  local_170[0x70] = 0;
  local_170[0x71] = 0;
  local_170[0x72] = 0;
  local_170[0x73] = 0;
  local_170[0x74] = 0;
  local_170[0x75] = 0;
  local_170[0x76] = 0;
  local_170[0x77] = 0;
  local_170[0x78] = 0;
  local_170[0x79] = 0;
  local_170[0x7a] = 0;
  local_170[0x7b] = 0;
  local_170[0x7c] = 0;
  local_170[0x7d] = 0;
  local_170[0x7e] = 0;
  local_170[0x7f] = 0;
  local_170[0x60] = 0;
  local_170[0x61] = 0;
  local_170[0x62] = 0;
  local_170[99] = 0;
  local_170[100] = 0;
  local_170[0x65] = 0;
  local_170[0x66] = 0;
  local_170[0x67] = 0;
  local_170[0x68] = 0;
  local_170[0x69] = 0;
  local_170[0x6a] = 0;
  local_170[0x6b] = 0;
  local_170[0x6c] = 0;
  local_170[0x6d] = 0;
  local_170[0x6e] = 0;
  local_170[0x6f] = 0;
  local_170[0x50] = 0;
  local_170[0x51] = 0;
  local_170[0x52] = 0;
  local_170[0x53] = 0;
  local_170[0x54] = 0;
  local_170[0x55] = 0;
  local_170[0x56] = 0;
  local_170[0x57] = 0;
  local_170[0x58] = 0;
  local_170[0x59] = 0;
  local_170[0x5a] = 0;
  local_170[0x5b] = 0;
  local_170[0x5c] = 0;
  local_170[0x5d] = 0;
  local_170[0x5e] = 0;
  local_170[0x5f] = 0;
  local_170[0x40] = 0;
  local_170[0x41] = 0;
  local_170[0x42] = 0;
  local_170[0x43] = 0;
  local_170[0x44] = 0;
  local_170[0x45] = 0;
  local_170[0x46] = 0;
  local_170[0x47] = 0;
  local_170[0x48] = 0;
  local_170[0x49] = 0;
  local_170[0x4a] = 0;
  local_170[0x4b] = 0;
  local_170[0x4c] = 0;
  local_170[0x4d] = 0;
  local_170[0x4e] = 0;
  local_170[0x4f] = 0;
  local_170[0x30] = 0;
  local_170[0x31] = 0;
  local_170[0x32] = 0;
  local_170[0x33] = 0;
  local_170[0x34] = 0;
  local_170[0x35] = 0;
  local_170[0x36] = 0;
  local_170[0x37] = 0;
  local_170[0x38] = 0;
  local_170[0x39] = 0;
  local_170[0x3a] = 0;
  local_170[0x3b] = 0;
  local_170[0x3c] = 0;
  local_170[0x3d] = 0;
  local_170[0x3e] = 0;
  local_170[0x3f] = 0;
  local_170[0x20] = 0;
  local_170[0x21] = 0;
  local_170[0x22] = 0;
  local_170[0x23] = 0;
  local_170[0x24] = 0;
  local_170[0x25] = 0;
  local_170[0x26] = 0;
  local_170[0x27] = 0;
  local_170[0x28] = 0;
  local_170[0x29] = 0;
  local_170[0x2a] = 0;
  local_170[0x2b] = 0;
  local_170[0x2c] = 0;
  local_170[0x2d] = 0;
  local_170[0x2e] = 0;
  local_170[0x2f] = 0;
  local_170[0x10] = 0;
  local_170[0x11] = 0;
  local_170[0x12] = 0;
  local_170[0x13] = 0;
  local_170[0x14] = 0;
  local_170[0x15] = 0;
  local_170[0x16] = 0;
  local_170[0x17] = 0;
  local_170[0x18] = 0;
  local_170[0x19] = 0;
  local_170[0x1a] = 0;
  local_170[0x1b] = 0;
  local_170[0x1c] = 0;
  local_170[0x1d] = 0;
  local_170[0x1e] = 0;
  local_170[0x1f] = 0;
  local_170[0] = 0;
  local_170[1] = 0;
  local_170[2] = 0;
  local_170[3] = 0;
  local_170[4] = 0;
  local_170[5] = 0;
  local_170[6] = 0;
  local_170[7] = 0;
  local_170[8] = 0;
  local_170[9] = 0;
  local_170[10] = 0;
  local_170[0xb] = 0;
  local_170[0xc] = 0;
  local_170[0xd] = 0;
  local_170[0xe] = 0;
  local_170[0xf] = 0;
  puVar8 = *(undefined8 **)(param_1 + 0xb8);
  if (*(int *)(puVar8 + 0x37) == 1) {
    uVar4 = 0;
  }
  else {
    pm_stay_awake(*puVar8);
    mutex_lock(puVar8 + 0xc);
    iVar9 = 0;
    __n = (ulong)param_3;
    do {
      uVar5 = rfc_ta_can_communicate(puVar8);
      if ((uVar5 & 1) == 0) {
        uVar4 = 0xffffffea;
        goto LAB_00102234;
      }
      uVar6 = get_charger_by_name("primary_dvchg");
      charger_dev_i2c_trans(uVar6,1);
      local_170[0] = param_2;
      uVar2 = crc8(&rfc_ta_i2c_probe___key_3,local_170,1,0);
      local_170[1] = uVar2;
      uVar4 = i2c_transfer_buffer_flags(param_1,local_170,2,0);
      if ((int)uVar4 < 0) {
        uVar6 = *puVar8;
        pcVar7 = "%s i2c_master_send ret=%d a\n";
LAB_00102200:
        _dev_err(uVar6,pcVar7,"rfc_ta_read_device",uVar4);
      }
      else {
        usleep_range(800,800);
        uVar4 = i2c_transfer_buffer_flags(param_1,local_170,(ulong)(param_3 + 1),1);
        if ((int)uVar4 < 0) {
          uVar6 = *puVar8;
          pcVar7 = "%s ret=%d b\n";
          goto LAB_00102200;
        }
        bVar3 = crc8(&rfc_ta_i2c_probe___key_3,local_170,__n,0);
        if (local_170[__n] == bVar3) {
          memcpy(param_4,local_170,__n);
          break;
        }
        _dev_err(*puVar8,"%s crc ret=%d c\n","rfc_ta_read_device",uVar4);
        uVar5 = 0;
        do {
          if (uVar5 == 0x100) {
                    /* WARNING: Does not return */
            pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x10229c);
            (*pcVar1)();
          }
          _dev_err(*puVar8,"%s data[%d]=%d c\n","rfc_ta_read_device",uVar5 & 0xffffffff,
                   local_170[uVar5]);
          uVar5 = uVar5 + 1;
        } while (param_3 + 1 != uVar5);
        uVar4 = 0xffffffea;
      }
      iVar9 = iVar9 + 1;
      msleep(10);
      uVar6 = get_charger_by_name("primary_dvchg");
      charger_dev_i2c_trans(uVar6,0);
    } while (iVar9 != 5);
    uVar6 = get_charger_by_name("primary_dvchg");
    charger_dev_i2c_trans(uVar6,0);
LAB_00102234:
    usleep_range(800,800);
    mutex_unlock(puVar8 + 0xc);
    pm_relax(*puVar8);
    uVar4 = uVar4 & (int)uVar4 >> 0x1f;
  }
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

