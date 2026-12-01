// fsm_misc_ioctl  entry=0010671c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long fsm_misc_ioctl(long param_1,uint param_2,ulong param_3)

{
  undefined8 *puVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  char *pcVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  undefined **ppuVar10;
  undefined8 *in_x18;
  uint uVar11;
  long lVar12;
  undefined8 unaff_x30;
  uint local_d4;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined4 local_58;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined4 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_c8 = 0;
  uStack_c0 = 0;
  local_d0 = 0;
  local_40 = 0;
  local_50 = 0;
  uStack_48 = 0;
  local_58 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_78 = 0;
  uStack_70 = 0;
  local_88 = 0;
  uStack_80 = 0;
  local_98 = 0;
  uStack_90 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  local_b8 = 0;
  uStack_b0 = 0;
  local_d4 = 0;
  if ((param_1 == 0) || (lVar7 = *(long *)(param_1 + 0xd8), lVar7 == 0)) {
    printk(&DAT_001096ad,"fsm_misc_ioctl");
    lVar12 = -0x16;
    goto LAB_0010695c;
  }
  if (param_2 == 0x706) {
code_r0x00106798:
    uVar11 = (uint)param_3;
    param_2 = uVar11 & 0xff;
    if ((uVar11 & 0xfc) == 0x34) {
      uVar8 = (ulong)(param_2 - 0x34);
      if (*(long *)(lVar7 + uVar8 * 8) != 0) {
LAB_001067b4:
        iVar3 = 0;
        *(char *)(lVar7 + 0x21) = (char)(param_2 - 0x34);
        *(char *)(lVar7 + 0x20) = (char)param_3;
        goto code_r0x00106958;
      }
      if ((g_fsm_config != 0) && ((undefined **)fsm_dev_list != &fsm_dev_list)) {
        ppuVar10 = (undefined **)fsm_dev_list;
        do {
          if ((ppuVar10 + -1 != (undefined **)0x0) &&
             ((uint)*(byte *)((long)ppuVar10 + 0x2c1) == (uVar11 & 0xff))) {
            *(undefined ***)(lVar7 + uVar8 * 8) = ppuVar10 + -1;
            goto LAB_001067b4;
          }
          ppuVar10 = (undefined **)*ppuVar10;
        } while (ppuVar10 != &fsm_dev_list);
      }
      *(undefined8 *)(lVar7 + uVar8 * 8) = 0;
      *(undefined2 *)(lVar7 + 0x20) = 0;
    }
    else {
      puVar5 = &DAT_00109304;
      pcVar6 = "fsm_misc_set_slave";
LAB_00106acc:
      printk(puVar5,pcVar6,param_2);
    }
LAB_00106950:
    iVar3 = -0x16;
code_r0x00106958:
    lVar12 = (long)iVar3;
  }
  else {
    lVar12 = -0x19;
    if (((param_2 & 0xff00) == 0x7c00) && ((param_2 & 0xfe) < 0xe)) {
      puVar1 = (undefined8 *)sp_el0;
      uVar8 = (ulong)(param_2 >> 0x10 & 0x3fff);
      if (((*(byte *)((long)puVar1 + 0x46) >> 5 & 1) != 0) ||
         (uVar9 = param_3, ((uint)*puVar1 >> 0x1a & 1) != 0)) {
        uVar9 = param_3 & (long)(param_3 << 8) >> 8;
      }
      bVar2 = CARRY8(uVar9,uVar8);
      uVar9 = uVar9 + uVar8;
      uVar8 = 0;
      if (!bVar2 || uVar9 == 0) {
        uVar8 = puVar1[1];
      }
      if (bVar2) {
        uVar9 = 0xffffffffffffffff;
      }
      if (!CARRY8(uVar9,~uVar8) && !CARRY8(uVar9 + ~uVar8,(ulong)bVar2) || uVar9 == uVar8 + !bVar2)
      {
        if ((int)param_2 < -0x3ff783f5) {
          if (param_2 == 0x80047c01) {
            local_d4 = (uint)g_fsm_config;
            iVar3 = _copy_to_user(param_3,&local_d4,4);
            if (iVar3 != 0) {
              puVar5 = &DAT_0010961e;
              param_2 = 0x80047c01;
LAB_00106bc8:
              printk(puVar5,"fsm_misc_ioctl",param_2);
              lVar12 = -0xe;
              goto LAB_0010695c;
            }
            iVar3 = 0;
          }
          else if (param_2 == 0x80087c09) {
            local_58 = 0;
            local_68 = 0;
            uStack_60 = 0;
            local_78 = 0;
            uStack_70 = 0;
            local_88 = 0;
            uStack_80 = 0;
            local_98 = 0;
            uStack_90 = 0;
            local_a8 = 0;
            uStack_a0 = 0;
            local_b8 = 0;
            uStack_b0 = 0;
            fsm_get_livedata(&local_b8);
            iVar4 = _copy_to_user(param_3,&local_b8,100);
            iVar3 = 0;
            if (iVar4 != 0) {
              puVar5 = &DAT_0010961e;
              param_2 = 0x80087c09;
              goto LAB_00106bc8;
            }
          }
          else {
            if (param_2 != 0x80087c0c) goto code_r0x00106b98;
            iVar3 = fsm_get_dev_info(param_3);
          }
        }
        else {
          switch(param_2) {
          case 0x40047c02:
          case 0x40047c03:
          case 0x40047c04:
          case 0x40047c07:
          case 0x40047c08:
            iVar3 = _copy_from_user(&local_d0,param_3,0x18);
            if (iVar3 != 0) {
              puVar5 = &DAT_00109d7b;
              goto LAB_00106bc8;
            }
            iVar3 = 0;
            switch(param_2) {
            case 0x40047c02:
              iVar3 = local_d0._4_4_;
              iVar4 = (int)local_c8;
              mutex_lock(&g_fsm_mutex);
              DAT_00108bd8 = iVar4;
              DAT_00108bdc = iVar3;
              if (iVar3 == 32000) {
                DAT_00108bd8 = iVar4 + 0x20;
              }
              mutex_unlock(&g_fsm_mutex);
              iVar3 = 0;
              break;
            case 0x40047c03:
              fsm_set_scene(local_d0 & 0xffff);
              iVar3 = 0;
              break;
            case 0x40047c04:
              DAT_00108be0 = DAT_00108be0 & 0xffffffef | (uint)local_c8._4_1_ << 4;
              fsm_init();
              iVar3 = 0;
              DAT_00108be0 = DAT_00108be0 & 0xffffffef;
              break;
            default:
              printk(&DAT_00109642,"fsm_misc_cmd_with_args",param_2);
              iVar3 = -0x16;
              printk(&DAT_00109f84,"fsm_misc_ioctl",param_2,0xffffffea);
              break;
            case 0x40047c07:
            case 0x40047c08:
              break;
            }
            break;
          case 0x40047c05:
            fsm_speaker_onn();
            iVar3 = 0;
            break;
          case 0x40047c06:
            fsm_speaker_off();
            iVar3 = 0;
            break;
          case 0x40047c09:
code_r0x00106b98:
            puVar5 = &DAT_00109cbb;
            pcVar6 = "fsm_misc_ioctl";
            goto LAB_00106acc;
          case 0x40047c0a:
            goto code_r0x00106798;
          default:
            if (param_2 == 0xc0087c0b) goto LAB_00106950;
            if (param_2 != 0x40087c0d) goto code_r0x00106b98;
            iVar3 = _copy_from_user(&local_50,param_3,0x14);
            if (iVar3 != 0) {
              puVar5 = &DAT_00109d7b;
              param_2 = 0x40087c0d;
              goto LAB_00106bc8;
            }
            iVar3 = fsm_set_re25_data(&local_50);
          }
        }
        goto code_r0x00106958;
      }
      lVar12 = -0xe;
    }
    printk(&DAT_001092e5,"fsm_misc_ioctl",param_2,param_3);
  }
LAB_0010695c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar12;
}

