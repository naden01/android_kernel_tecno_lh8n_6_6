// tran_fp_ioctl  entry=00101794

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_fp_ioctl(long param_1,uint param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined1 *puVar2;
  long *plVar3;
  ushort uVar4;
  char cVar5;
  undefined8 *puVar6;
  ulong uVar7;
  bool bVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  long lVar12;
  long lVar13;
  size_t sVar14;
  undefined *puVar15;
  undefined8 uVar16;
  uint uVar17;
  ulong uVar18;
  undefined4 *puVar19;
  undefined8 *in_x18;
  long lVar20;
  long lVar21;
  code *pcVar22;
  byte bVar23;
  undefined8 unaff_x30;
  byte local_b4 [4];
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  byte local_94 [4];
  uint local_90;
  undefined1 local_8c [4];
  undefined8 local_88;
  undefined1 local_7c [4];
  int local_78;
  int iStack_74;
  undefined4 local_6c;
  undefined8 local_68;
  undefined8 uStack_60;
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  local_68 = 0;
  uStack_60 = 0;
  local_6c = 0;
  local_78 = 0;
  iStack_74 = 0;
  local_7c[0] = 0x1e;
  local_88 = 0;
  local_8c[0] = 0;
  local_90 = 0;
  local_94[0] = 0;
  local_a8 = 0;
  local_a0 = 0;
  local_b0 = 0;
  if ((int)param_2 < 0) {
    puVar6 = (undefined8 *)sp_el0;
    uVar18 = (ulong)(param_2 >> 0x10 & 0x3fff);
    if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
       (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
      puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
    }
    bVar8 = CARRY8((ulong)puVar19,uVar18);
    puVar2 = (undefined1 *)((long)puVar19 + uVar18);
    uVar18 = 0;
    if (!bVar8 || puVar2 == (undefined1 *)0x0) {
      uVar18 = puVar6[1];
    }
    if (bVar8) {
      puVar2 = (undefined1 *)0xffffffffffffffff;
    }
    if (!CARRY8((ulong)puVar2,~uVar18) && !CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8) ||
        puVar2 == (undefined1 *)(uVar18 + !bVar8)) goto LAB_0010183c;
LAB_00101e70:
    printk(&DAT_00112f17,"tran_fp_ioctl",0x143);
    lVar21 = -0xe;
    goto LAB_001048f4;
  }
LAB_0010183c:
  if ((param_2 >> 0x1e & 1) != 0) {
    puVar6 = (undefined8 *)sp_el0;
    uVar18 = (ulong)(param_2 >> 0x10 & 0x3fff);
    if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
       (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
      puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
    }
    bVar8 = CARRY8((ulong)puVar19,uVar18);
    puVar2 = (undefined1 *)((long)puVar19 + uVar18);
    uVar18 = 0;
    if (!bVar8 || puVar2 == (undefined1 *)0x0) {
      uVar18 = puVar6[1];
    }
    if (bVar8) {
      puVar2 = (undefined1 *)0xffffffffffffffff;
    }
    if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
        puVar2 != (undefined1 *)(uVar18 + !bVar8)) goto LAB_00101e70;
  }
  lVar21 = *(long *)(param_1 + 0xd8);
  if (lVar21 == 0) {
    printk(&DAT_001163e2,"tran_fp_ioctl",0x148);
    lVar21 = -0x16;
    goto LAB_001048f4;
  }
  lVar13 = lVar21 + 0xe0;
  *(undefined4 *)(lVar21 + 0x260) = 0;
  _raw_spin_lock_irq(lVar13);
  lVar20 = *(long *)(lVar21 + 8);
  if ((lVar20 == 0) || (lVar12 = get_device(lVar20), lVar12 == 0)) {
    _raw_spin_unlock_irq(lVar13);
    printk(&DAT_00112541,"tran_fp_ioctl",0x154);
    lVar21 = -0x6c;
    goto LAB_001048f4;
  }
  _raw_spin_unlock_irq(lVar13);
  mutex_lock(lVar21 + 0x148);
  if (0x72ff < (int)param_2) {
    iVar9 = (int)param_3;
    if (0x40017309 < (int)param_2) {
      if (0x40046601 < (int)param_2) {
        if ((int)param_2 < 0x40086709) {
          if ((int)param_2 < 0x40046b04) {
            if (param_2 == 0x40046602) goto LAB_00103d14;
            if (param_2 == 0x40046705) {
              puVar15 = &DAT_0011297e;
              uVar16 = 0x1c4;
              goto LAB_001024d0;
            }
            if (param_2 == 0x4004670e) {
              printk(&DAT_001154d9,"tran_fp_ioctl",0x1f0);
              lVar13 = _copy_from_user(&local_6c,param_3,4);
              if (lVar13 == 0) {
                uVar10 = local_6c;
                switch(local_6c) {
                case 1:
                  local_6c = 6;
                  uVar10 = local_6c;
                  break;
                case 2:
                  local_6c = 7;
                  uVar10 = local_6c;
                  break;
                case 3:
                  local_6c = 8;
                  uVar10 = local_6c;
                  break;
                case 4:
                  local_6c = 9;
                  uVar10 = local_6c;
                  break;
                case 5:
                  local_6c = 10;
                  uVar10 = local_6c;
                  break;
                case 6:
                  local_6c = 0xb;
                  uVar10 = local_6c;
                  break;
                case 7:
                  local_6c = 0xc;
                  uVar10 = local_6c;
                  break;
                case 8:
                  local_6c = 0xd;
                  uVar10 = local_6c;
                  break;
                case 9:
                  local_6c = 0xe;
                  uVar10 = local_6c;
                  break;
                case 10:
                  local_6c = 0xf;
                  uVar10 = local_6c;
                }
                goto switchD_00101c98_default;
              }
              puVar15 = &DAT_00116fa9;
              uVar16 = 0x1f2;
              goto LAB_00105544;
            }
          }
          else {
            if (param_2 == 0x40046b04) goto code_r0x00102308;
            if (param_2 == 0x40046b11) goto code_r0x00102328;
            if (param_2 == 0x40086609) {
              printk(&DAT_00114085,"tran_fp_ioctl",0x590);
              lVar13 = _copy_from_user(&local_a0,param_3,8);
              if (lVar13 == 0) {
                lVar13 = *(long *)(lVar21 + 0x138);
                if (lVar13 != 0) {
                  uVar18 = local_a0 & 0xffffffff;
                  bVar8 = local_a0._4_4_ == 0;
                  goto LAB_00101f54;
                }
              }
              else {
                printk(&DAT_001134ac,"tran_fp_ioctl",0x592);
              }
              goto LAB_001048d8;
            }
          }
          goto switchD_001026d0_default;
        }
        if ((int)param_2 < 0x4008730f) {
          if (param_2 == 0x40086709) {
            printk(&DAT_00118aed,"tran_fp_ioctl",0x1dd);
            lVar13 = _copy_from_user(&local_78,param_3,8);
            if (lVar13 != 0) {
              puVar15 = &DAT_00113e76;
              uVar16 = 0x1df;
              goto LAB_00105544;
            }
            if ((local_78 == 5) || (local_78 == 2)) {
              if (iStack_74 != 1) goto LAB_001048d8;
              tran_fp_report_key_nav_event(*(undefined8 *)(lVar21 + 0x138),&local_78);
              iStack_74 = 0;
              tran_fp_report_key_nav_event(*(undefined8 *)(lVar21 + 0x138),&local_78);
              iStack_74 = 1;
            }
            if (local_78 == 1) {
              local_78 = 0x10;
              goto LAB_001048cc;
            }
            goto LAB_001048d8;
          }
          if (param_2 == 0x4008670d) {
            printk(&DAT_00117e30,"tran_fp_ioctl",0x191);
            lVar13 = _copy_from_user(&local_68,param_3,8);
            if (lVar13 != 0) goto LAB_00104d18;
            g_fp_vendor_id = (undefined1)local_68;
            printk(&DAT_00115d35,"tran_fp_ioctl",0x198);
            printk(&DAT_001149c9,"tran_fp_ioctl",0x199,local_68._1_1_);
            printk(&DAT_00113e4b,"tran_fp_ioctl",0x19a,local_68._2_1_);
            goto LAB_001048d8;
          }
          if (param_2 != 0x40087309) goto switchD_001026d0_default;
          printk(&DAT_001179f7,"tran_fp_ioctl",0x268);
          lVar13 = _copy_from_user(&local_78,param_3,8);
          if (lVar13 != 0) {
            puVar15 = &DAT_001172f1;
            uVar16 = 0x26a;
            goto LAB_00105544;
          }
          switch(local_78) {
          case 2:
            local_78 = 3;
            break;
          case 3:
            local_78 = 4;
            break;
          case 4:
            local_78 = 0x10;
            break;
          case 5:
            local_78 = 0x11;
            break;
          case 6:
            local_78 = 8;
            break;
          case 7:
            local_78 = 10;
            break;
          case 8:
            local_78 = 0xb;
            break;
          case 10:
            local_78 = 0x12;
            break;
          case 0xb:
          case 0xc:
          case 0xd:
          case 0xe:
          case 0xf:
          case 0x10:
          case 0x11:
          case 0x12:
            goto code_r0x001045a8;
          }
          goto switchD_001045a0_default;
        }
        if (0x400e7315 < (int)param_2) {
          if (param_2 == 0x400e7316) {
            printk(&DAT_00115e00,"tran_fp_ioctl",0x412);
            if (param_3 == (undefined4 *)0x0) goto LAB_00104d18;
            lVar13 = _copy_from_user(lVar21 + 0x3d0,param_3,0x12);
            if (lVar13 != 0) {
              puVar15 = &DAT_00112a91;
              uVar16 = 0x418;
              goto LAB_00105544;
            }
            if (*(long *)(lVar21 + 0x138) != 0) {
              input_unregister_device();
            }
            lVar13 = 0;
            do {
              uVar4 = *(ushort *)(lVar21 + 0x3d0 + lVar13);
              if ((ulong)uVar4 != 0) {
                lVar12 = *(long *)(lVar21 + 0x138) + (ulong)(uVar4 >> 6) * 8;
                *(ulong *)(lVar12 + 0x30) = *(ulong *)(lVar12 + 0x30) | 1L << ((ulong)uVar4 & 0x3f);
              }
              lVar13 = lVar13 + 2;
            } while (lVar13 != 0x20);
            iVar9 = input_register_device(*(undefined8 *)(lVar21 + 0x138));
            if (iVar9 != 0) {
              printk(&DAT_0011683a,"tran_fp_ioctl",0x428,iVar9);
              input_free_device(*(undefined8 *)(lVar21 + 0x138));
              *(undefined8 *)(lVar21 + 0x138) = 0;
              lVar21 = -0x13;
              goto LAB_001048f4;
            }
          }
          else {
            if (param_2 != 0x4020731d) goto switchD_001026d0_default;
            printk(&DAT_00111c2e,"tran_fp_ioctl",0x46d);
            if (param_3 != (undefined4 *)0x0) {
              lVar13 = _copy_from_user(&vendor_name,param_3,0x20);
              if (lVar13 != 0) {
                puVar15 = &DAT_00112b09;
                uVar16 = 0x470;
                goto LAB_00105544;
              }
              if (*(long *)(lVar21 + 0x3f8) == 0) {
                lVar13 = proc_create("fp_id",0x1b6,0,&silfp_proc_fops);
                *(long *)(lVar21 + 0x3f8) = lVar13;
                if (lVar13 == 0) {
                  printk(&DAT_00115068,"silfp_proc_create_node",400,"fp_id");
                  iVar11 = -0xc;
                  printk(&DAT_00118fdb,"tran_fp_ioctl",0x476,0xfffffff4);
                  goto code_r0x001048e0;
                }
              }
            }
          }
          goto LAB_001048d8;
        }
        if (param_2 == 0x4008730f) {
          printk(&DAT_00113fd8,"tran_fp_ioctl",0x3f5);
          lVar13 = _copy_from_user(&local_88,param_3,8);
          if (lVar13 == 0) {
            iVar11 = silfp_keyevent(lVar21,&local_88);
            goto code_r0x001048e0;
          }
          puVar15 = &DAT_00117328;
          uVar16 = 0x3f7;
          goto LAB_00105544;
        }
        if (param_2 != 0x4008fb13) goto switchD_001026d0_default;
        printk(&DAT_00113a85,"tran_fp_ioctl",0x4b7);
        lVar13 = _copy_from_user(&local_78,param_3,8);
        if (lVar13 != 0) {
          puVar15 = &DAT_001172f1;
          uVar16 = 0x4b9;
          goto LAB_00105544;
        }
        iVar9 = 8;
        switch(local_78) {
        case 0x67:
          break;
        case 0x68:
        case 0x6b:
          goto code_r0x00104580;
        case 0x69:
          iVar9 = 10;
          break;
        case 0x6a:
          iVar9 = 0xb;
          break;
        case 0x6c:
          iVar9 = 9;
          break;
        default:
          if (local_78 == 0xfe) {
            iVar9 = 0x10;
            break;
          }
          goto code_r0x00104580;
        }
        local_78 = iVar9;
code_r0x00104580:
        switch(local_78) {
        case 8:
        case 9:
code_r0x001045a8:
          local_78 = 0;
          break;
        case 10:
          local_78 = 0x14;
          break;
        case 0xb:
          local_78 = 0x13;
        }
switchD_001045a0_default:
        iVar11 = tran_fp_report_key_nav_event(*(undefined8 *)(lVar21 + 0x138),&local_78);
        goto code_r0x001048e0;
      }
      switch(param_2) {
      case 0x4001fb00:
        printk(&DAT_0011562c,"tran_fp_ioctl",0x48f);
        break;
      case 0x4001fb01:
        printk(&DAT_00118bc9,"tran_fp_ioctl",0x492);
        break;
      case 0x4001fb02:
        printk(&DAT_00114ac6,"tran_fp_ioctl",0x495);
        pcVar22 = *(code **)(lVar21 + 0x340);
        *(undefined4 *)(lVar21 + 0x410) = 0;
        *(undefined4 *)(lVar21 + 0x45c) = 1;
        if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
          __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
        }
        (*pcVar22)(lVar21,2000,2000);
        goto LAB_00104ab8;
      case 0x4001fb03:
        printk(&DAT_00114ebd,"tran_fp_ioctl",0x4a9);
        uVar16 = 4;
        uVar10 = 4;
        goto LAB_00104b4c;
      case 0x4001fb04:
        printk(&DAT_00117aa0,"tran_fp_ioctl",0x4a1);
        uVar16 = 8;
        uVar10 = 8;
        goto LAB_00104b4c;
      case 0x4001fb05:
      case 0x4001fb06:
      case 0x4001fb08:
      case 0x4001fb09:
      case 0x4001fb0b:
      case 0x4001fb0c:
      case 0x4001fb0d:
      case 0x4001fb0f:
      case 0x4001fb11:
      case 0x4001fb12:
      case 0x4001fb13:
      case 0x4001fb14:
      case 0x4001fb15:
      case 0x4001fb16:
      case 0x4001fb17:
      case 0x4001fb18:
      case 0x4001fb19:
      case 0x4001fb1b:
      case 0x4001fb1c:
      case 0x4001fb1d:
      case 0x4001fb1f:
      case 0x4001fb20:
      case 0x4001fb21:
      case 0x4001fb22:
      case 0x4001fb23:
      case 0x4001fb24:
switchD_001026d0_default:
        printk(&DAT_0011261e,"tran_fp_ioctl",0x6bc,param_2,param_2 >> 8 & 0xff,param_2 & 0xff);
        break;
      case 0x4001fb07:
        printk(&DAT_00113047,"tran_fp_ioctl",0x4b0);
        break;
      case 0x4001fb0a:
        printk(&DAT_00114b06,"tran_fp_ioctl",0x4c2);
        lVar13 = *(long *)(lVar21 + 0x138);
        bVar8 = ((ulong)param_3 & 0xff) == 0;
        uVar18 = 0xfe;
LAB_00101f54:
        input_event(lVar13,1,uVar18,!bVar8);
        input_event(*(undefined8 *)(lVar21 + 0x138),0,0,0);
        break;
      case 0x4001fb0e:
        printk(&DAT_00118743,"tran_fp_ioctl",0x4db);
        pcVar22 = *(code **)(lVar21 + 0x340);
        if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
          __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
        }
        (*pcVar22)(lVar21,iVar9 * 1000,iVar9 * 1000);
        break;
      case 0x4001fb10:
      case 0x4001fb1e:
        if (param_3 == (undefined4 *)0x0) {
          puVar15 = &DAT_001183ba;
          uVar16 = 0x4d6;
          goto LAB_00104604;
        }
        if (param_3 == (undefined4 *)0x1) {
          puVar15 = &DAT_00114f00;
          uVar16 = 0x4d3;
          goto LAB_001024d0;
        }
        break;
      case 0x4001fb1a:
        printk(&DAT_00115661,"tran_fp_ioctl",0x4b3);
        printk(&DAT_00113652,"cdfinger_wake_lock",0x65);
        uVar16 = *(undefined8 *)(lVar21 + 0x240);
        if (iVar9 == 0) {
LAB_00104be0:
          __pm_relax(uVar16);
        }
        else {
          __pm_stay_awake();
        }
        break;
      case 0x4001fb25:
        printk(&DAT_00113470,"tran_fp_ioctl",0x49c);
        *(undefined4 *)(lVar21 + 0x45c) = 0;
LAB_00104ab8:
        uVar16 = 2;
        uVar10 = 2;
LAB_00104b4c:
        printk(&DAT_00114922,"cdfinger_mode_init",0x5b,uVar16);
        iVar11 = 0;
        *(undefined8 *)(lVar21 + 0x46c) = 1;
        *(undefined4 *)(lVar21 + 0x474) = uVar10;
        goto code_r0x001048e0;
      default:
        switch(param_2) {
        case 0x4001730a:
          local_94[0] = 2;
          printk(&DAT_001155e9,"tran_fp_ioctl",0x3c0,2);
          bVar23 = 2;
          if (param_3 != (undefined4 *)0x0) {
            lVar13 = _copy_from_user(local_94,param_3,1);
            if (lVar13 != 0) goto LAB_00104d18;
            bVar23 = local_94[0];
          }
          printk(&DAT_00111be8,"tran_fp_ioctl",0x3c8,bVar23);
          if (*(int *)(lVar21 + 0xdc) == 0) {
            pcVar22 = *(code **)(lVar21 + 0x310);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,1);
            pcVar22 = *(code **)(lVar21 + 0x318);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,1);
            *(undefined4 *)(lVar21 + 0xdc) = 1;
          }
          *(undefined4 *)(lVar21 + 0x3a0) = 1;
          if ((*(char *)(lVar21 + 0x1d9) == '\0') && (*(int *)(lVar21 + 0x39c) == 0)) {
            pcVar22 = *(code **)(lVar21 + 0x350);
            if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
            }
            (*pcVar22)(lVar21);
            pcVar22 = *(code **)(lVar21 + 0x340);
            if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
              __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
            }
            uVar17 = (uint)local_94[0];
            iVar9 = 5000;
            if (uVar17 != 0) {
              iVar9 = uVar17 * 1000;
            }
            iVar11 = 3000;
            if (uVar17 != 0) {
              iVar11 = uVar17 * 1000;
            }
            (*pcVar22)(lVar21,iVar9,iVar11);
            pcVar22 = *(code **)(lVar21 + 0x358);
            if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
            }
            (*pcVar22)(lVar21);
          }
          else {
            pcVar22 = *(code **)(lVar21 + 0x340);
            if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
              __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
            }
            uVar17 = (uint)local_94[0];
            iVar9 = 5000;
            if (uVar17 != 0) {
              iVar9 = uVar17 * 1000;
            }
            iVar11 = 3000;
            if (uVar17 != 0) {
              iVar11 = uVar17 * 1000;
            }
            (*pcVar22)(lVar21,iVar9,iVar11);
          }
          iVar11 = 0;
          *(undefined4 *)(lVar21 + 0x3a0) = 0;
          goto code_r0x001048e0;
        default:
          goto switchD_001026d0_default;
        case 0x4001731b:
          if (param_3 != (undefined4 *)0x0) {
            local_b4[0] = 0;
            lVar13 = _copy_from_user(local_b4,param_3,1);
            if (lVar13 != 0) {
              puVar15 = &DAT_001177a4;
              uVar16 = 0x454;
              goto LAB_00105544;
            }
            uVar16 = *(undefined8 *)(lVar21 + 0x3c8);
            if (local_b4[0] == 0) goto LAB_00104be0;
            pm_wakeup_ws_event(uVar16,0x9c4,0);
          }
          break;
        case 0x4001731c:
          printk(&DAT_00115201,"tran_fp_ioctl",0x45d);
          if (param_3 == (undefined4 *)0x0) {
            printk(&DAT_00116f60,"silfp_pwdn",0xd0,"silfp_pwdn",*(undefined4 *)(lVar21 + 0x1e8));
            pinctrl_select_state(*(undefined8 *)(lVar21 + 0x200),*(undefined8 *)(lVar21 + 0x218));
            if (*(int *)(lVar21 + 0x39c) != 0) {
              lVar13 = *(long *)(lVar21 + 0x200);
              goto LAB_00103d38;
            }
          }
          else {
            local_b4[0] = 0;
            lVar13 = _copy_from_user(local_b4,param_3,1);
            if (lVar13 != 0) {
              puVar15 = &DAT_00112fc3;
              uVar16 = 0x461;
              goto LAB_00105544;
            }
            silfp_pwdn(lVar21,local_b4[0]);
          }
          break;
        case 0x4001731e:
          printk(&DAT_00114e8e,"tran_fp_ioctl",0x47c);
          if (param_3 != (undefined4 *)0x0) {
            local_b4[0] = 0;
            lVar13 = _copy_from_user(local_b4,param_3,1);
            if (lVar13 != 0) {
              puVar15 = &DAT_00114005;
              uVar16 = 0x480;
              goto LAB_00105544;
            }
            if (local_b4[0] == 1) {
              printk(&DAT_00118382,"tran_fp_ioctl",0x485);
              pcVar22 = *(code **)(lVar21 + 0x358);
              if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
                __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
              }
              (*pcVar22)(lVar21);
              free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
              pinctrl_select_state(*(undefined8 *)(lVar21 + 0x200),*(undefined8 *)(lVar21 + 0x218));
              iVar11 = 0;
              *(undefined4 *)(lVar21 + 0x39c) = 1;
              goto code_r0x001048e0;
            }
          }
        }
      }
      goto LAB_001048d8;
    }
    if (0x7400 < (int)param_2) {
      switch(param_2) {
      case 0xfb05:
        printk(&DAT_00113006,"tran_fp_ioctl",0x4a5);
        printk(&DAT_001191bd,"cdfinger_release_wakelock",0x50);
        __pm_relax(*(undefined8 *)(lVar21 + 0x240));
        printk(&DAT_00118618,"cdfinger_release_wakelock",0x56);
        break;
      case 0xfb06:
        printk(&DAT_00116ccb,"tran_fp_ioctl",0x4ad);
        break;
      case 0xfb07:
      case 0xfb08:
      case 0xfb09:
      case 0xfb0a:
      case 0xfb0e:
      case 0xfb10:
      case 0xfb11:
      case 0xfb12:
      case 0xfb13:
      case 0xfb14:
      case 0xfb15:
      case 0xfb16:
      case 0xfb17:
      case 0xfb18:
      case 0xfb19:
      case 0xfb1a:
      case 0xfb1b:
      case 0xfb1c:
      case 0xfb1d:
      case 0xfb1e:
        goto switchD_001026d0_default;
      case 0xfb0b:
        printk(&DAT_001159ca,"tran_fp_ioctl",0x4c6);
        break;
      case 0xfb0c:
        puVar15 = &DAT_00115e2c;
        uVar16 = 0x4c9;
        goto LAB_001040e0;
      case 0xfb0d:
        puVar15 = &DAT_00112b51;
        uVar16 = 0x4cd;
        goto LAB_001042bc;
      case 0xfb0f:
        printk(&DAT_0011522f,"tran_fp_ioctl",0x4df);
        iVar11 = *(int *)(lVar21 + 0x458);
        goto code_r0x001048e0;
      case 0xfb1f:
        printk(&DAT_00117f10,"tran_fp_ioctl",0x4e3);
        *(undefined4 *)(lVar21 + 0x410) = 2;
        goto LAB_00104200;
      default:
        switch(param_2) {
        case 0x7401:
          lVar13 = _copy_from_user(&local_90,param_3,4);
          if (lVar13 != 0) {
            printk(&DAT_0011735b,"tran_fp_ioctl",0x687,local_90);
          }
          if (local_90 == 0) {
            set_tee_worker_threads_on_big_core(0,0);
            tee_set_affinity();
            printk(&DAT_00112bfe,"tran_fp_ioctl",0x68f);
          }
          else {
            set_tee_worker_threads_on_big_core(1,*(undefined1 *)(lVar21 + 0x1a9));
            tee_set_affinity();
            printk(&DAT_001137f6,"tran_fp_ioctl",0x68b);
          }
          break;
        case 0x7402:
          lVar13 = _copy_from_user(&local_90,param_3,4);
          if (lVar13 != 0) {
            printk(&DAT_00115ef1,"tran_fp_ioctl",0x696,local_90);
          }
          if (local_90 == 0) {
            lVar13 = _copy_to_user(param_3,(undefined1 *)(lVar21 + 0x1aa),4);
            if (lVar13 != 0) {
              puVar15 = &DAT_00111b7b;
              uVar16 = 0x69d;
              goto LAB_00105544;
            }
            printk(&DAT_0011655b,"tran_fp_ioctl",0x6a1);
          }
          else {
            *(undefined1 *)(lVar21 + 0x1aa) = 1;
            printk(&DAT_001187ae,"tran_fp_ioctl",0x69a);
          }
          break;
        case 0x7403:
          if (*(char *)(lVar21 + 0x1ab) == '\0') {
            iVar9 = tran_read_fp_chip_id(lVar21);
            if (iVar9 < 0) {
              tran_netlink_send(lVar21,7);
              printk(&DAT_00113b04,"tran_fp_ioctl",0x6ab);
            }
            else {
              tran_netlink_send(lVar21,6);
              printk(&DAT_00117b28,"tran_fp_ioctl",0x6af);
            }
          }
          else {
            printk(&DAT_00118c79,"tran_fp_ioctl",0x6b4);
          }
          break;
        case 0x7404:
          *(undefined1 *)(lVar21 + 0x1ab) = 1;
          printk(&DAT_00116589,"tran_fp_ioctl",0x6b8);
          break;
        default:
          if (param_2 != 0x40016b0d) goto switchD_001026d0_default;
          printk(&DAT_00112a5b,"tran_fp_ioctl",0x354);
        }
      }
      goto LAB_001048d8;
    }
    switch(param_2) {
    case 0x7300:
      printk(&DAT_00115d96,"tran_fp_ioctl",0x22b);
      break;
    case 0x7301:
      printk(&DAT_001145ec,"tran_fp_ioctl",0x231);
      break;
    case 0x7302:
code_r0x001027c4:
      puVar15 = &DAT_0011617a;
      uVar16 = 0x238;
      goto LAB_001041b0;
    case 0x7303:
      printk(&DAT_001129e8,"tran_fp_ioctl",0x23e);
      break;
    case 0x7304:
      printk(&DAT_001167cb,"tran_fp_ioctl",0x244);
      break;
    case 0x7305:
      puVar15 = &DAT_001182bf;
      uVar16 = 0x250;
      goto LAB_001024d0;
    case 0x7306:
      puVar15 = &DAT_00113386;
      uVar16 = 0x256;
      goto LAB_00104604;
    case 0x7307:
      pcVar22 = *(code **)(lVar21 + 0x310);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,1);
      pcVar22 = *(code **)(lVar21 + 0x318);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,1);
      break;
    case 0x7308:
      pcVar22 = *(code **)(lVar21 + 0x318);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
LAB_00101ebc:
      pcVar22 = *(code **)(lVar21 + 0x310);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
      break;
    default:
      goto switchD_001026d0_default;
    case 0x730b:
code_r0x00102308:
      printk(&DAT_00116801,"tran_fp_ioctl",0x27b);
      break;
    case 0x730c:
      puVar15 = &DAT_00114e30;
      uVar16 = 0x3df;
      goto LAB_001042bc;
    case 0x730d:
code_r0x00102328:
      printk(&DAT_0011772e,"tran_fp_ioctl",0x28b);
      puVar6 = (undefined8 *)sp_el0;
      if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
         (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
        puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
      }
      bVar8 = (undefined4 *)0xfffffffffffffffb < puVar19;
      puVar19 = puVar19 + 1;
      uVar18 = 0;
      if (!bVar8 || puVar19 == (undefined4 *)0x0) {
        uVar18 = puVar6[1];
      }
      if (bVar8) {
        puVar19 = (undefined4 *)0xffffffffffffffff;
      }
      if ((CARRY8((ulong)puVar19,~uVar18) || CARRY8((ulong)((long)puVar19 + ~uVar18),(ulong)bVar8))
          && puVar19 != (undefined4 *)(uVar18 + !bVar8)) goto LAB_00104d18;
      if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) != 0) {
        param_3 = (undefined4 *)0x0;
      }
      if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
        uVar18 = daif;
        if ((uVar18 & 0x80) == 0) {
          uVar7 = daif;
          daif = uVar7 | 0x80;
        }
        uVar7 = ttbr1_el1;
        ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
        InstructionSynchronizationBarrier();
        ttbr0_el1 = puVar6[2];
        InstructionSynchronizationBarrier();
        daif = uVar18;
      }
      iVar11 = 0;
      *param_3 = *(undefined4 *)(lVar21 + 0x380);
      if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
        uVar18 = daif;
        if ((uVar18 & 0x80) == 0) {
          uVar7 = daif;
          daif = uVar7 | 0x80;
        }
        uVar7 = ttbr1_el1;
        ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
        InstructionSynchronizationBarrier();
        ttbr1_el1 = uVar7 & 0xffffffffffff;
        InstructionSynchronizationBarrier();
        daif = uVar18;
      }
      goto code_r0x001048e0;
    case 0x730e:
      printk(&DAT_001182f8,"tran_fp_ioctl",0x3e4);
      break;
    case 0x7311:
      printk(&DAT_00114df9,"tran_fp_ioctl",0x399);
      piVar1 = (int *)(lVar21 + 0x40c);
      if (*piVar1 != 0) {
        Hint_Prefetch(piVar1,2,0,1);
        do {
          cVar5 = '\x01';
          bVar8 = (bool)ExclusiveMonitorPass(piVar1,0x10);
          if (bVar8) {
            *piVar1 = *piVar1 + -1;
            cVar5 = ExclusiveMonitorsStatus();
          }
        } while (cVar5 != '\0');
        if (*piVar1 == 0) {
          printk(&DAT_00114a61,"tran_fp_ioctl",0x3a1);
          if (*(int *)(lVar21 + 0x39c) == 0) {
            pcVar22 = *(code **)(lVar21 + 0x358);
            if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
            }
            (*pcVar22)(lVar21);
            free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
            *(undefined4 *)(lVar21 + 0x39c) = 1;
          }
          gpio_to_desc(*(undefined4 *)(lVar21 + 0x1ec));
          gpiod_direction_input();
          *(undefined8 *)(lVar21 + 0x1e8) = 0;
          if (*(long *)(lVar21 + 0x138) != 0) {
            input_unregister_device();
            *(undefined8 *)(lVar21 + 0x138) = 0;
          }
          if (*(int *)(lVar21 + 0xdc) == 1) {
            pcVar22 = *(code **)(lVar21 + 0x318);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,0);
            pcVar22 = *(code **)(lVar21 + 0x310);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,0);
            *(undefined4 *)(lVar21 + 0xdc) = 0;
          }
          if (*(long *)(lVar21 + 0x3f8) != 0) {
            remove_proc_entry("fp_id",0);
            *(undefined8 *)(lVar21 + 0x3f8) = 0;
          }
        }
        tran_netlink_send(lVar21,5);
      }
      printk(&DAT_001155b2,"tran_fp_ioctl",0x3bb);
      break;
    case 0x7317:
      printk(&DAT_00114a98,"tran_fp_ioctl",0x430);
      pcVar22 = *(code **)(lVar21 + 0x330);
      goto LAB_00103c90;
    case 0x7318:
      printk(&DAT_00117ee1,"tran_fp_ioctl",0x435);
      pcVar22 = *(code **)(lVar21 + 0x338);
LAB_00103c90:
      if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
      }
      iVar11 = (*pcVar22)(lVar21);
      goto code_r0x001048e0;
    case 0x7321:
      printk(&DAT_00113350,"tran_fp_ioctl",0x24a);
      break;
    case 0x7330:
      printk(&DAT_001161aa,"tran_fp_ioctl",0x29c);
      lVar13 = _copy_from_user(&sf_hw_ver,param_3,0x160);
      if (lVar13 != 0) {
        puVar15 = &DAT_00116c4b;
        uVar16 = 0x29e;
        goto LAB_00105544;
      }
      break;
    case 0x7331:
      printk(&DAT_00113788,"tran_fp_ioctl",0x2a6);
      lVar13 = _copy_to_user(param_3,&sf_hw_ver,0x160);
      if (lVar13 != 0) {
        puVar15 = &DAT_00117762;
        uVar16 = 0x2a8;
        goto LAB_00105544;
      }
      break;
    case 0x7340:
      printk(&DAT_00117a32,"tran_fp_ioctl",0x2b0);
      iVar11 = 0;
      *(int *)(lVar21 + 500) = iVar9;
      goto code_r0x001048e0;
    case 0x7350:
      printk(&DAT_00115dc5,"tran_fp_ioctl",0x2b6);
      if (param_3 == (undefined4 *)0x0) {
LAB_001040a0:
        pcVar22 = *(code **)(lVar21 + 0x348);
        goto LAB_0010460c;
      }
LAB_0010403c:
      pinctrl_select_state(*(undefined8 *)(lVar21 + 0x200),*(undefined8 *)(lVar21 + 0x210));
      __const_udelay(0x8312b0);
      gpio_to_desc(*(undefined4 *)(lVar21 + 0x1e8));
      uVar10 = gpiod_get_raw_value_cansleep();
      printk(&DAT_00117860,"tran_fp_reset_gpio_high",0x238,*(undefined4 *)(lVar21 + 0x1e8),uVar10);
    }
    goto LAB_001048d8;
  }
  iVar11 = 0;
  if ((int)param_2 < -0x3ff78cf6) {
    if ((int)param_2 < -0x7fcf8cf0) {
      if ((int)param_2 < -0x7ffb94fc) {
        if ((int)param_2 < -0x7ffe8cf5) {
          if (param_2 != 0x8001660b) {
            if (param_2 == 0x80016700) {
              printk(&DAT_001174e7,"tran_fp_ioctl",0x15a);
              printk(&DAT_00111b1a,"tran_fp_ioctl",0x15b,"V1.01.04");
              lVar13 = _copy_to_user(param_3,local_7c,1);
              if (lVar13 != 0) goto LAB_00104d18;
              if (*(char *)(lVar21 + 0x1dd) == '\0') {
                iVar11 = request_threaded_irq
                                   (*(undefined4 *)(lVar21 + 0x1f0),0,gf_irq_cfi_jt,0x2001,
                                    "goodix_fp_irq",lVar21);
                if (iVar11 != 0) {
                  puVar15 = &DAT_00116bce;
                  uVar16 = 0x16c;
                  goto LAB_00104d54;
                }
                printk(&DAT_0011641e,"tran_fp_ioctl",0x168);
                g_tran_fp_req_irq_times = 1;
                iVar11 = irq_set_irq_wake(*(undefined4 *)(lVar21 + 0x1f0),1);
                if (iVar11 < 0) {
                  uVar16 = 0x171;
                  goto LAB_00104f88;
                }
                printk(&DAT_001176f1,"tran_fp_ioctl",0x175);
                pcVar22 = *(code **)(lVar21 + 0x358);
                *(undefined1 *)(lVar21 + 0x1d9) = 1;
                if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
                  __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
                }
                (*pcVar22)(lVar21);
                if (*(char *)(lVar21 + 0x236) == '\0') {
                  printk(&DAT_00115d04,"tran_fp_ioctl",0x17b);
                  iVar11 = mtk_disp_notifier_register("FINGERPRINT",lVar21 + 0x1c0);
                  if (iVar11 != 0) {
                    printk(&DAT_0011293e,"tran_fp_ioctl",0x183,iVar11);
                  }
                  *(undefined1 *)(lVar21 + 0x236) = 1;
                }
                *(undefined1 *)(lVar21 + 0x1db) = 0;
                *(undefined1 *)(lVar21 + 0x1dd) = 1;
                printk(&DAT_00113247,"tran_fp_ioctl",0x18d);
                goto code_r0x001048e0;
              }
              printk(&DAT_00113754,"tran_fp_ioctl",0x162);
            }
            else {
              if (param_2 != 0x8001670b) goto switchD_001026d0_default;
              printk(&DAT_00113ec5,"tran_fp_ioctl",0x203);
              local_8c[0] = *(undefined1 *)(lVar21 + 0x1da);
              printk(&DAT_0011550f,"tran_fp_ioctl",0x205);
              lVar13 = _copy_to_user(param_3,local_8c,1);
              if (lVar13 != 0) {
                puVar15 = &DAT_00111b7b;
                uVar16 = 0x207;
                goto LAB_00105544;
              }
            }
            goto LAB_001048d8;
          }
          printk(&DAT_001170b2,"tran_fp_ioctl",0x5a6);
          ff_ctl_get_version_version = 0;
          sVar14 = strlen(&ff_ctl_get_version_version);
          *(undefined4 *)(&ff_ctl_get_version_version + sVar14) = 0x312e3276;
          *(undefined4 *)(&DAT_00110c5b + sVar14) = 0x312e31;
          sVar14 = strlen(&ff_ctl_get_version_version);
          *(undefined8 *)(&ff_ctl_get_version_version + sVar14) = s__20240910_00113346._0_8_;
          *(undefined2 *)(&DAT_00110c60 + sVar14) = 0x30;
          printk(&DAT_00115895,"ff_ctl_get_version",0x159,&ff_ctl_get_version_version);
          lVar13 = _copy_to_user(param_3,&ff_ctl_get_version_version,0x20);
          iVar11 = 0;
          if (lVar13 != 0) {
            puVar15 = &DAT_001137c2;
            uVar16 = 0x5a8;
            goto LAB_00105544;
          }
        }
        else {
          switch(param_2) {
          case 0x8001730b:
            puVar15 = &DAT_00114358;
            uVar16 = 0x3da;
            goto LAB_001040e0;
          default:
            goto switchD_001026d0_default;
          case 0x8001730d:
            printk(&DAT_00118325,"tran_fp_ioctl",1000);
            wait_for_completion(lVar21 + 0x3a8);
            puVar6 = (undefined8 *)sp_el0;
            if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
               (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
              puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
            }
            bVar8 = (undefined4 *)0xfffffffffffffffe < puVar19;
            puVar2 = (undefined1 *)((long)puVar19 + 1);
            uVar18 = 0;
            if (!bVar8 || puVar2 == (undefined1 *)0x0) {
              uVar18 = puVar6[1];
            }
            if (bVar8) {
              puVar2 = (undefined1 *)0xffffffffffffffff;
            }
            if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
                puVar2 != (undefined1 *)(uVar18 + !bVar8)) {
LAB_00104d18:
              iVar11 = -0xe;
            }
            else {
              if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) !=
                  0) {
                param_3 = (undefined4 *)0x0;
              }
              if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
                uVar18 = daif;
                if ((uVar18 & 0x80) == 0) {
                  uVar7 = daif;
                  daif = uVar7 | 0x80;
                }
                uVar7 = ttbr1_el1;
                ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
                InstructionSynchronizationBarrier();
                ttbr0_el1 = puVar6[2];
                InstructionSynchronizationBarrier();
                daif = uVar18;
              }
              iVar11 = 0;
              *(undefined1 *)param_3 = 1;
              if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
                uVar18 = daif;
                if ((uVar18 & 0x80) == 0) {
                  uVar7 = daif;
                  daif = uVar7 | 0x80;
                }
                uVar7 = ttbr1_el1;
                ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
                InstructionSynchronizationBarrier();
                ttbr1_el1 = uVar7 & 0xffffffffffff;
                InstructionSynchronizationBarrier();
                daif = uVar18;
              }
            }
            break;
          case 0x80017312:
            printk(&DAT_0011599c,"tran_fp_ioctl",0x3ee);
            if (*(int *)(lVar21 + 0x1ec) != 0) {
              gpio_to_desc();
              local_90 = gpiod_get_raw_value();
            }
            puVar6 = (undefined8 *)sp_el0;
            if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
               (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
              puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
            }
            bVar8 = (undefined4 *)0xfffffffffffffffe < puVar19;
            puVar2 = (undefined1 *)((long)puVar19 + 1);
            uVar18 = 0;
            if (!bVar8 || puVar2 == (undefined1 *)0x0) {
              uVar18 = puVar6[1];
            }
            if (bVar8) {
              puVar2 = (undefined1 *)0xffffffffffffffff;
            }
            if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
                puVar2 != (undefined1 *)(uVar18 + !bVar8)) goto LAB_00104d18;
            if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) != 0
               ) {
              param_3 = (undefined4 *)0x0;
            }
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              ttbr0_el1 = puVar6[2];
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
            iVar11 = 0;
            *(char *)param_3 = (char)local_90;
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
              InstructionSynchronizationBarrier();
              ttbr1_el1 = uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
            break;
          case 0x80017314:
            printk(&DAT_00118351,"tran_fp_ioctl",0x3ff);
            bVar8 = *(int *)(lVar21 + 0x3f0) == 0;
            if (param_3 == (undefined4 *)0x0) {
              printk(&DAT_00114386,"tran_fp_ioctl",0x404,bVar8);
              uVar10 = 2;
              if (*(int *)(lVar21 + 0x3f0) == 0) {
                uVar10 = 3;
              }
              tran_netlink_send(lVar21,uVar10);
              goto LAB_001048d8;
            }
            printk(&DAT_00116499,"tran_fp_ioctl",0x401,bVar8);
            puVar6 = (undefined8 *)sp_el0;
            if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
               (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
              puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
            }
            bVar8 = (undefined4 *)0xfffffffffffffffe < puVar19;
            puVar2 = (undefined1 *)((long)puVar19 + 1);
            uVar18 = 0;
            if (!bVar8 || puVar2 == (undefined1 *)0x0) {
              uVar18 = puVar6[1];
            }
            if (bVar8) {
              puVar2 = (undefined1 *)0xffffffffffffffff;
            }
            if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
                puVar2 != (undefined1 *)(uVar18 + !bVar8)) goto LAB_00104d18;
            if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) != 0
               ) {
              param_3 = (undefined4 *)0x0;
            }
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              ttbr0_el1 = puVar6[2];
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
            iVar11 = 0;
            *(bool *)param_3 = *(int *)(lVar21 + 0x3f0) == 0;
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
              InstructionSynchronizationBarrier();
              ttbr1_el1 = uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
            break;
          case 0x80017319:
            printk(&DAT_00112f93,"tran_fp_ioctl",0x43a);
            if (param_3 == (undefined4 *)0x0) goto LAB_001048d8;
            printk(&DAT_00112ad3,"tran_fp_ioctl",0x43c,1);
            puVar6 = (undefined8 *)sp_el0;
            if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
               (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
              puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
            }
            bVar8 = (undefined4 *)0xfffffffffffffffe < puVar19;
            puVar2 = (undefined1 *)((long)puVar19 + 1);
            uVar18 = 0;
            if (!bVar8 || puVar2 == (undefined1 *)0x0) {
              uVar18 = puVar6[1];
            }
            if (bVar8) {
              puVar2 = (undefined1 *)0xffffffffffffffff;
            }
            if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
                puVar2 != (undefined1 *)(uVar18 + !bVar8)) goto LAB_00104d18;
            if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) != 0
               ) {
              param_3 = (undefined4 *)0x0;
            }
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              ttbr0_el1 = puVar6[2];
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
            iVar11 = 0;
            *(undefined1 *)param_3 = 1;
            if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
              uVar18 = daif;
              if ((uVar18 & 0x80) == 0) {
                uVar7 = daif;
                daif = uVar7 | 0x80;
              }
              uVar7 = ttbr1_el1;
              ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
              InstructionSynchronizationBarrier();
              ttbr1_el1 = uVar7 & 0xffffffffffff;
              InstructionSynchronizationBarrier();
              daif = uVar18;
            }
          }
        }
      }
      else if (param_2 != 0x80046b04) {
        if (param_2 == 0x80087320) {
          printk(&DAT_00118b29,"tran_fp_ioctl",0x291);
          DAT_00110a60._0_1_ = s_2018_06_19_001199b8[0];
          DAT_00110a60._1_1_ = s_2018_06_19_001199b8[1];
          DAT_00110a60._2_1_ = s_2018_06_19_001199b8[2];
          DAT_00110a60._3_1_ = s_2018_06_19_001199b8[3];
          DAT_00110a60._4_1_ = s_2018_06_19_001199b8[4];
          DAT_00110a60._5_1_ = s_2018_06_19_001199b8[5];
          DAT_00110a60._6_1_ = s_2018_06_19_001199b8[6];
          DAT_00110a60._7_1_ = s_2018_06_19_001199b8[7];
          DAT_00110a68._0_7_ = 0x3931;
          DAT_00110a68._7_1_ = 0;
          uRam0000000000110a70 = 0;
          sf_ctl_get_version_version = DAT_001199b0;
          DAT_00110a77 = 0;
          lVar13 = _copy_to_user(param_3,&sf_ctl_get_version_version,0x20);
          iVar11 = 0;
          if (lVar13 == 0) goto code_r0x001048e0;
          puVar15 = &DAT_0011461d;
          uVar16 = 0x293;
        }
        else {
          if (param_2 != 0x800a7315) goto switchD_001026d0_default;
          printk(&DAT_00114e5f,"tran_fp_ioctl",0x40a);
          lVar13 = _copy_to_user(param_3,"v0.3.0",7);
          if (lVar13 == 0) goto LAB_001048d8;
          puVar15 = &DAT_001151c2;
          uVar16 = 0x40c;
        }
        goto LAB_00105544;
      }
      goto code_r0x001048e0;
    }
    switch(param_2) {
    case 0xc004f000:
      printk(&DAT_00117e66,"tran_fp_ioctl",0x2c2);
      iVar11 = request_threaded_irq
                         (*(undefined4 *)(lVar21 + 0x1f0),fpsensor_irq_cfi_jt,0,0x2001,"fpsensor",
                          lVar21);
      if (iVar11 != 0) {
        puVar15 = &DAT_001133c0;
        uVar16 = 0x2ce;
        goto LAB_00104d54;
      }
      printk(&DAT_0011641e,"tran_fp_ioctl",0x2cb);
      g_tran_fp_req_irq_times = 1;
      iVar11 = irq_set_irq_wake(*(undefined4 *)(lVar21 + 0x1f0),1);
      if (iVar11 < 0) {
        uVar16 = 0x2d3;
LAB_00104f88:
        printk(&DAT_00117ded,"tran_fp_ioctl",uVar16,iVar11);
LAB_0010501c:
        free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
      }
      else {
        printk(&DAT_001176f1,"tran_fp_ioctl",0x2d7);
        pcVar22 = *(code **)(lVar21 + 0x330);
        *(undefined1 *)(lVar21 + 0x1d9) = 1;
        *(undefined1 *)(lVar21 + 0x234) = 1;
        if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
        }
        (*pcVar22)(lVar21);
        pcVar22 = *(code **)(lVar21 + 0x358);
        if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
        }
        (*pcVar22)(lVar21);
        lVar13 = _copy_to_user(param_3,&android_version,1);
        if (lVar13 != 0) {
          puVar15 = &DAT_00111b7b;
          uVar16 = 0x2de;
          goto LAB_00105544;
        }
        printk(&DAT_00113efb,"tran_fp_ioctl",0x2e2);
      }
      goto code_r0x001048e0;
    case 0xc004f001:
      printk(&DAT_00118f68,"tran_fp_ioctl",0x2e6);
      pcVar22 = *(code **)(lVar21 + 0x358);
      if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
      }
      (*pcVar22)(lVar21);
      pcVar22 = *(code **)(lVar21 + 0x338);
      if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
      }
      (*pcVar22)(lVar21);
      if ((*(int *)(lVar21 + 0x1f0) != 0) && (g_tran_fp_req_irq_times == 1)) {
        free_irq(*(int *)(lVar21 + 0x1f0),lVar21);
        *(undefined1 *)(lVar21 + 0x1d9) = 0;
        g_tran_fp_req_irq_times = 0;
      }
      *(undefined1 *)(lVar21 + 0x234) = 0;
      printk(&DAT_00113f34,"tran_fp_ioctl",0x2ef);
      break;
    case 0xc004f002:
      puVar15 = &DAT_00115964;
      uVar16 = 0x2f3;
      goto LAB_001041b0;
    case 0xc004f003:
      puVar15 = &DAT_00114652;
      uVar16 = 0x2f8;
      goto LAB_001040e0;
    case 0xc004f004:
      puVar15 = &DAT_001161e4;
      uVar16 = 0x2fd;
      goto LAB_001042bc;
    case 0xc004f005:
      printk(&DAT_00118b5f,"tran_fp_ioctl",0x301);
      gpio_to_desc(*(undefined4 *)(lVar21 + 0x1ec));
      local_90 = gpiod_get_raw_value();
      lVar13 = _copy_to_user(param_3,&local_90,4);
      if (lVar13 != 0) {
        puVar15 = &DAT_00111b7b;
        uVar16 = 0x304;
        goto LAB_00105544;
      }
      break;
    case 0xc004f006:
      puVar15 = &DAT_00113405;
      uVar16 = 0x30f;
      goto LAB_00104604;
    case 0xc004f007:
      puVar15 = &DAT_0011751d;
      uVar16 = 0x30b;
      goto LAB_001024d0;
    case 0xc004f008:
      printk(&DAT_00117e9e,"tran_fp_ioctl",0x313);
      break;
    case 0xc004f009:
      printk(&DAT_00112a1d,"tran_fp_ioctl",0x316);
      break;
    case 0xc004f00a:
    case 0xc004f00b:
    case 0xc004f00e:
    case 0xc004f00f:
    case 0xc004f010:
    case 0xc004f011:
    case 0xc004f012:
    case 0xc004f014:
      goto switchD_001026d0_default;
    case 0xc004f00c:
      printk(&DAT_00113f6d,"tran_fp_ioctl",0x319);
      pcVar22 = *(code **)(lVar21 + 0x358);
      if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
      }
      (*pcVar22)(lVar21);
      if ((*(int *)(lVar21 + 0x1f0) != 0) && (g_tran_fp_req_irq_times == 1)) {
        free_irq(*(int *)(lVar21 + 0x1f0),lVar21);
        *(undefined1 *)(lVar21 + 0x1d9) = 0;
      }
      *(undefined1 *)(lVar21 + 0x234) = 0;
      printk(&DAT_001185ee,"fpsensor_dev_cleanup",0xca,"fpsensor_dev_cleanup",0xca);
      misc_deregister(lVar21 + 0x270);
      printk(&DAT_00111ec9,"fpsensor_dev_cleanup",0xce,"fpsensor_dev_cleanup",0xce);
      *(undefined4 *)(lVar21 + 0x26c) = 1;
      printk(&DAT_00113fa4,"tran_fp_ioctl",0x323);
      break;
    case 0xc004f00d:
      printk(&DAT_00118b98,"tran_fp_ioctl",0x326);
      *(undefined4 *)(lVar21 + 0x260) = 1;
      goto LAB_00104200;
    case 0xc004f013:
      local_90 = (uint)*(byte *)(lVar21 + 0x264);
      printk(&DAT_00116ff2,"tran_fp_ioctl",0x32c);
      lVar13 = _copy_to_user(param_3,&local_90,4);
      if (lVar13 != 0) {
        puVar15 = &DAT_00111b7b;
        uVar16 = 0x32e;
        goto LAB_00105544;
      }
      break;
    case 0xc004f015:
      printk(&DAT_00114a21,"tran_fp_ioctl",0x335);
      lVar13 = _copy_from_user(&local_90,param_3,4);
      if (lVar13 != 0) goto LAB_00104d18;
      *(uint *)(lVar21 + 0x268) = local_90;
      printk(&DAT_00116456,"tran_fp_ioctl",0x33b);
      break;
    case 0xc004f016:
      goto code_r0x001048e0;
    default:
      if (param_2 == 0x80307310) {
        printk(&DAT_00115540,"tran_fp_ioctl",0x358);
        piVar1 = (int *)(lVar21 + 0x40c);
        if (*piVar1 == 0) {
          *(undefined4 *)(lVar21 + 0x39c) = 0;
          if (*(int *)(lVar21 + 0xdc) == 0) {
            pcVar22 = *(code **)(lVar21 + 0x310);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,1);
            pcVar22 = *(code **)(lVar21 + 0x318);
            if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
            }
            (*pcVar22)(lVar21,1);
            *(undefined4 *)(lVar21 + 0xdc) = 1;
          }
          iVar9 = request_threaded_irq
                            (*(undefined4 *)(lVar21 + 0x1f0),silfp_irq_handler_cfi_jt,0,1,"silfp",
                             lVar21);
          if (iVar9 < 0) {
            printk(&DAT_00112f4f,"tran_fp_ioctl",0x371,*(undefined4 *)(lVar21 + 0x1f0),iVar9);
            iVar11 = -0x13;
          }
          else {
            g_tran_fp_req_irq_times = 1;
            printk(&DAT_00112575,"tran_fp_ioctl",0x376);
            iVar11 = irq_set_irq_wake(*(undefined4 *)(lVar21 + 0x1f0),1);
            if (iVar11 < 0) {
              uVar16 = 0x379;
              goto LAB_00104f88;
            }
            printk(&DAT_001176f1,"tran_fp_ioctl",0x37d);
            pcVar22 = *(code **)(lVar21 + 0x358);
            *(undefined1 *)(lVar21 + 0x1d9) = 1;
            if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
              __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
            }
            (*pcVar22)(lVar21);
            if (*(long *)(lVar21 + 0x138) == 0) {
              iVar9 = tran_fp_input_init();
              iVar11 = 0;
              if (iVar9 != 0) {
                puVar15 = &DAT_00115575;
                uVar16 = 0x386;
                iVar11 = iVar9;
                goto LAB_00104d54;
              }
            }
            *(undefined4 *)(lVar21 + 0x40c) = 1;
            DAT_00111222 = 0x1000;
            if (*(int *)(lVar21 + 0x400) != 0) {
              DAT_00111221 = (undefined1)*(int *)(lVar21 + 0x400);
              DAT_00111222 = *(ushort *)(lVar21 + 0x404) & 0xfff | 0x1000;
              DAT_00111224 = *(undefined4 *)(lVar21 + 0x408);
            }
            lVar13 = _copy_to_user(param_3,&silfp_dev_init_d,0x30);
            if (lVar13 != 0) {
              iVar11 = -0xe;
            }
            printk(0xfffffff2,&DAT_00111bb3,"tran_fp_ioctl",0x396);
          }
        }
        else {
          Hint_Prefetch(piVar1,2,0,1);
          do {
            cVar5 = '\x01';
            bVar8 = (bool)ExclusiveMonitorPass(piVar1,0x10);
            if (bVar8) {
              *piVar1 = *piVar1 + 1;
              cVar5 = ExclusiveMonitorsStatus();
            }
          } while (cVar5 != '\0');
          printk(&DAT_0011518f,"tran_fp_ioctl",0x35e,*piVar1);
          lVar13 = _copy_to_user(param_3,&silfp_dev_init_d,0x30);
          iVar11 = 0;
          if (lVar13 != 0) {
            iVar11 = -0xe;
          }
        }
      }
      else {
        if (param_2 != 0xc001731a) goto switchD_001026d0_default;
        printk(&DAT_00113441,"tran_fp_ioctl",0x442);
        if (param_3 == (undefined4 *)0x0) break;
        local_b4[0] = 0;
        lVar13 = _copy_from_user(local_b4,param_3,1);
        if ((lVar13 != 0) || (3 < local_b4[0])) goto LAB_00104d18;
        printk(&DAT_00111fd3,"tran_fp_ioctl",0x449,sil_debug_level);
        puVar6 = (undefined8 *)sp_el0;
        if (((*(byte *)((long)puVar6 + 0x46) >> 5 & 1) != 0) ||
           (puVar19 = param_3, ((uint)*puVar6 >> 0x1a & 1) != 0)) {
          puVar19 = (undefined4 *)((ulong)param_3 & ((long)param_3 << 8) >> 8);
        }
        bVar8 = (undefined4 *)0xfffffffffffffffe < puVar19;
        puVar2 = (undefined1 *)((long)puVar19 + 1);
        uVar18 = 0;
        if (!bVar8 || puVar2 == (undefined1 *)0x0) {
          uVar18 = puVar6[1];
        }
        if (bVar8) {
          puVar2 = (undefined1 *)0xffffffffffffffff;
        }
        if ((CARRY8((ulong)puVar2,~uVar18) || CARRY8((ulong)(puVar2 + ~uVar18),(ulong)bVar8)) &&
            puVar2 != (undefined1 *)(uVar18 + !bVar8)) {
          iVar11 = -0xe;
        }
        else {
          if (((ulong)param_3 & ((long)param_3 << 8) >> 8 & (puVar6[1] ^ 0xffffffffffffffff)) != 0)
          {
            param_3 = (undefined4 *)0x0;
          }
          if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
            uVar18 = daif;
            if ((uVar18 & 0x80) == 0) {
              uVar7 = daif;
              daif = uVar7 | 0x80;
            }
            uVar7 = ttbr1_el1;
            ttbr1_el1 = puVar6[2] & 0xffff000000000000 | uVar7 & 0xffffffffffff;
            InstructionSynchronizationBarrier();
            ttbr0_el1 = puVar6[2];
            InstructionSynchronizationBarrier();
            daif = uVar18;
          }
          iVar11 = 0;
          *(char *)param_3 = (char)sil_debug_level;
          if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
            uVar18 = daif;
            if ((uVar18 & 0x80) == 0) {
              uVar7 = daif;
              daif = uVar7 | 0x80;
            }
            uVar7 = ttbr1_el1;
            ttbr0_el1 = (uVar7 & 0xffffffffffff) - 0x1000;
            InstructionSynchronizationBarrier();
            ttbr1_el1 = uVar7 & 0xffffffffffff;
            InstructionSynchronizationBarrier();
            daif = uVar18;
          }
        }
        sil_debug_level = (uint)local_b4[0];
      }
      goto code_r0x001048e0;
    }
    goto LAB_001048d8;
  }
  if (0x65ff < (int)param_2) {
    switch(param_2) {
    case 0x6600:
      printk(&DAT_00112227,"tran_fp_ioctl",0x4ea);
      if (*(char *)(lVar21 + 0x47a) != '\0') {
        printk(&DAT_00114b48,"tran_fp_ioctl",0x4ec);
        goto LAB_001048d8;
      }
      iVar11 = request_threaded_irq
                         (*(undefined4 *)(lVar21 + 0x1f0),ff_ctl_device_irq_cfi_jt,0,0x2001,"ff_irq"
                          ,lVar21);
      if (iVar11 == 0) {
        g_tran_fp_req_irq_times = 1;
        iVar11 = irq_set_irq_wake(*(undefined4 *)(lVar21 + 0x1f0),1);
        if (iVar11 != 0) {
          printk(&DAT_00112b8d,"tran_fp_ioctl",0x4f7,*(undefined4 *)(lVar21 + 0x1f0),iVar11);
          goto LAB_0010501c;
        }
        printk(&DAT_001176f1,"tran_fp_ioctl",0x4fb);
        *(undefined1 *)(lVar21 + 0x1d9) = 1;
        if ((ff_g_config != (undefined1 *)0x0) && (ff_g_config[0x24] != '\0')) {
          printk(&DAT_0011702e,"tran_fp_ioctl",0x503,*(undefined2 *)(ff_g_config + 0x28));
          iVar9 = irq_set_irq_wake(*(undefined4 *)(lVar21 + 0x1f0),0);
          if (iVar9 != 0) {
            printk(&DAT_0011404f,"tran_fp_ioctl",0x506,*(undefined4 *)(lVar21 + 0x1f0),iVar9);
          }
          free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
          iVar11 = -0x13;
          break;
        }
        if ((*(long *)(lVar21 + 0x138) == 0) &&
           (iVar9 = focaltech_customize_input_init(lVar21), iVar9 != 0)) {
          printk(&DAT_00113085,"tran_fp_ioctl",0x51e,iVar9);
        }
        pcVar22 = *(code **)(lVar21 + 0x330);
        if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
        }
        iVar11 = (*pcVar22)(lVar21);
        if (*(char *)(lVar21 + 0x236) == '\0') {
          iVar11 = mtk_disp_notifier_register("FINGERPRINT",lVar21 + 0x1c0);
          if (iVar11 != 0) {
            puVar15 = &DAT_00117f4d;
            uVar16 = 0x527;
            goto LAB_00104d54;
          }
          *(undefined1 *)(lVar21 + 0x236) = 1;
          iVar11 = 0;
        }
LAB_001053a0:
        *(undefined1 *)(lVar21 + 0x47a) = 1;
      }
      else {
        puVar15 = &DAT_0011877d;
        uVar16 = 0x4f1;
LAB_00104d54:
        printk(puVar15,"tran_fp_ioctl",uVar16,iVar11);
      }
      break;
    case 0x6601:
      printk(&DAT_00118c02,"tran_fp_ioctl",0x534);
      if (*(char *)(lVar21 + 0x47a) != '\0') {
        if (*(char *)(lVar21 + 0x236) != '\0') {
          *(undefined1 *)(lVar21 + 0x236) = 0;
        }
        pcVar22 = *(code **)(lVar21 + 0x338);
        if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
        }
        (*pcVar22)(lVar21);
        if (*(long *)(lVar21 + 0x138) != 0) {
          input_unregister_device();
          *(undefined8 *)(lVar21 + 0x138) = 0;
        }
        if (*(long *)(lVar21 + 0x200) != 0) {
          devm_pinctrl_put();
          *(undefined8 *)(lVar21 + 0x200) = 0;
        }
        if (*(int *)(lVar21 + 0x1f0) != 0) {
          iVar11 = irq_set_irq_wake(*(int *)(lVar21 + 0x1f0),0);
          if (iVar11 != 0) {
            printk(&DAT_0011404f,"tran_fp_ioctl",0x558,*(undefined4 *)(lVar21 + 0x1f0),iVar11);
          }
          free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
          *(undefined4 *)(lVar21 + 0x1f0) = 0xffffffff;
          *(undefined1 *)(lVar21 + 0x47a) = 0;
          break;
        }
      }
      iVar11 = 0;
      *(undefined1 *)(lVar21 + 0x47a) = 0;
      break;
    case 0x6602:
      printk(&DAT_00111c5b,"tran_fp_ioctl",0x561);
      pcVar22 = *(code **)(lVar21 + 0x340);
      if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
        __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
      }
      (*pcVar22)(lVar21,*(undefined4 *)(lVar21 + 900),*(undefined4 *)(lVar21 + 0x388));
LAB_00103d14:
      printk(&DAT_00114b85,"tran_fp_ioctl",0x564);
      lVar13 = *(long *)(lVar21 + 0x200);
      if (lVar13 == 0) {
        printk(&DAT_00115e67,"tran_fp_ioctl",0x56c);
      }
      else if (param_3 == (undefined4 *)0x0) {
        pinctrl_select_state(lVar13,*(undefined8 *)(lVar21 + 0x218));
      }
      else {
LAB_00103d38:
        pinctrl_select_state(lVar13,*(undefined8 *)(lVar21 + 0x210));
      }
      goto LAB_001048d8;
    case 0x6603:
      puVar15 = &DAT_001183f6;
      uVar16 = 0x570;
LAB_001040e0:
      printk(puVar15,"tran_fp_ioctl",uVar16);
      pcVar22 = *(code **)(lVar21 + 0x350);
      goto LAB_001042c4;
    case 0x6604:
      puVar15 = &DAT_001164e4;
      uVar16 = 0x574;
LAB_001042bc:
      printk(puVar15,"tran_fp_ioctl",uVar16);
      pcVar22 = *(code **)(lVar21 + 0x358);
LAB_001042c4:
      if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
      }
      (*pcVar22)(lVar21);
      goto LAB_001048d8;
    case 0x6605:
      puVar15 = &DAT_0011651e;
      uVar16 = 0x578;
      goto LAB_001024d0;
    case 0x6606:
      puVar15 = &DAT_0011687e;
      uVar16 = 0x57c;
LAB_00104604:
      printk(puVar15,"tran_fp_ioctl",uVar16);
      pcVar22 = *(code **)(lVar21 + 0x338);
      goto LAB_0010460c;
    case 0x6607:
      printk(&DAT_00117077,"tran_fp_ioctl",0x580);
      if (*(int *)(lVar21 + 0xdc) != 0) goto LAB_001048d8;
      pcVar22 = *(code **)(lVar21 + 0x310);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,1);
      pcVar22 = *(code **)(lVar21 + 0x318);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,1);
LAB_00103ddc:
      iVar11 = 0;
      *(undefined4 *)(lVar21 + 0xdc) = 1;
      break;
    case 0x6608:
      printk(&DAT_001177eb,"tran_fp_ioctl",0x588);
      if (*(int *)(lVar21 + 0xdc) != 1) goto LAB_001048d8;
      pcVar22 = *(code **)(lVar21 + 0x318);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
      pcVar22 = *(code **)(lVar21 + 0x310);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
LAB_00104994:
      iVar11 = 0;
      *(undefined4 *)(lVar21 + 0xdc) = 0;
      break;
    default:
      switch(param_2) {
      case 0x6701:
        printk(&DAT_00111fa4,"tran_fp_ioctl",0x19e);
        pcVar22 = *(code **)(lVar21 + 0x358);
        if (4 < ((ulong)(pcVar22 + -0x10ff70) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0xa556e69c3f73342b,pcVar22);
        }
        (*pcVar22)(lVar21);
        if ((*(int *)(lVar21 + 0x1f0) != 0) && (g_tran_fp_req_irq_times == 1)) {
          free_irq(*(int *)(lVar21 + 0x1f0),lVar21);
          g_tran_fp_req_irq_times = 0;
          *(undefined1 *)(lVar21 + 0x1d9) = 0;
        }
        if (*(char *)(lVar21 + 0x236) != '\0') {
          printk(&DAT_00111b48,"tran_fp_ioctl",0x1a7);
          *(undefined1 *)(lVar21 + 0x236) = 0;
        }
        *(undefined1 *)(lVar21 + 0x1dd) = 0;
        printk(&DAT_0011515b,"tran_fp_ioctl",0x1b1);
        break;
      case 0x6702:
        puVar15 = &DAT_001149ef;
        uVar16 = 0x1b5;
        goto LAB_001041b0;
      case 0x6703:
        puVar15 = &DAT_001145b7;
        uVar16 = 0x1ba;
        goto LAB_001040e0;
      case 0x6704:
        puVar15 = &DAT_00115d60;
        uVar16 = 0x1bf;
        goto LAB_001042bc;
      case 0x6705:
      case 0x6709:
      case 0x670b:
        goto switchD_001026d0_default;
      case 0x6706:
        puVar15 = &DAT_001121ed;
        uVar16 = 0x1c9;
        goto LAB_00104604;
      case 0x6707:
        printk(&DAT_0011870c,"tran_fp_ioctl",0x1ce);
        pcVar22 = *(code **)(lVar21 + 0x310);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,1);
        pcVar22 = *(code **)(lVar21 + 0x318);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,1);
        tran_fp_get_power_val(lVar21,&uStack_60);
        goto LAB_001041b4;
      case 0x6708:
        printk(&DAT_001172b9,"tran_fp_ioctl",0x1d6);
        pcVar22 = *(code **)(lVar21 + 0x318);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,0);
        tran_fp_get_power_val(lVar21,&uStack_60);
        goto LAB_00101ebc;
      case 0x670a:
        printk(&DAT_00116c10,"tran_fp_ioctl",0x1ff);
        break;
      case 0x670c:
        printk(&DAT_001129b7,"tran_fp_ioctl",0x20c);
        if (*(long *)(lVar21 + 0x1b0) == 0) {
          printk(&DAT_00114d01,"tran_netlink_destroy",0x4d3);
        }
        else {
          netlink_kernel_release();
          *(undefined8 *)(lVar21 + 0x1b0) = 0;
        }
        lVar13 = lVar21 + 0x178;
        mutex_lock(lVar13);
        if (*(long *)(lVar21 + 0x138) == 0) {
          mutex_unlock(lVar13);
        }
        else {
          input_unregister_device();
          *(undefined8 *)(lVar21 + 0x138) = 0;
          mutex_unlock(lVar13);
          sysfs_remove_group(*(undefined8 *)(lVar21 + 8),&tran_fp_attribute_group);
          misc_deregister(lVar21 + 0x270);
          uVar18 = __list_del_entry_valid(lVar21 + 0xe8);
          if ((uVar18 & 1) != 0) {
            lVar12 = *(long *)(lVar21 + 0xe8);
            plVar3 = *(long **)(lVar21 + 0xf0);
            *(long **)(lVar12 + 8) = plVar3;
            *plVar3 = lVar12;
          }
          pcVar22 = *(code **)(lVar21 + 0x318);
          *(undefined8 *)(lVar21 + 0xe8) = 0xdead000000000100;
          *(undefined8 *)(lVar21 + 0xf0) = 0xdead000000000122;
          if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
            __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
          }
          (*pcVar22)(lVar21,0);
          tran_fp_get_power_val(lVar21,&uStack_60);
          pcVar22 = *(code **)(lVar21 + 0x310);
          if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
            __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
          }
          (*pcVar22)(lVar21,0);
          pcVar22 = *(code **)(lVar21 + 0x338);
          if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
            __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
          }
          (*pcVar22)(lVar21);
          mutex_lock(lVar13);
          if (*(long *)(lVar21 + 0x140) != 0) {
            kfree();
            *(undefined8 *)(lVar21 + 0x140) = 0;
          }
          mutex_unlock(lVar13);
          *(undefined8 *)(*(long *)(lVar21 + 8) + 0x98) = 0;
          *(undefined8 *)(lVar21 + 8) = 0;
          printk(&DAT_00114dc3,"tran_fp_ioctl",0x227);
        }
        break;
      default:
        switch(param_2) {
        case 0x6b04:
          puVar15 = &DAT_00117a6d;
          uVar16 = 0x348;
          break;
        case 0x6b05:
          goto code_r0x001027c4;
        case 0x6b06:
          printk(&DAT_00116c8f,"tran_fp_ioctl",0x34c);
          goto LAB_0010403c;
        case 0x6b07:
          printk(&DAT_00118fa0,"tran_fp_ioctl",0x350);
          goto LAB_001040a0;
        default:
          goto switchD_001026d0_default;
        }
LAB_001041b0:
        printk(puVar15,"tran_fp_ioctl",uVar16);
LAB_001041b4:
        pcVar22 = *(code **)(lVar21 + 0x340);
        if (pcVar22 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
          __cfi_slowpath(0xe4a4acbb66f7559b,pcVar22);
        }
        (*pcVar22)(lVar21,*(undefined4 *)(lVar21 + 900),*(undefined4 *)(lVar21 + 0x388));
      }
      goto LAB_001048d8;
    }
    goto code_r0x001048e0;
  }
  switch(param_2) {
  case 4:
    puVar15 = &DAT_00119023;
    uVar16 = 0x5fa;
    goto LAB_001041b0;
  case 5:
    printk(&DAT_00116d0b,"tran_fp_ioctl",0x5fe);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if (lVar13 == 0) {
      if (local_a8._4_4_ == 0) {
        if (*(int *)(lVar21 + 0xdc) == 1) {
          pcVar22 = *(code **)(lVar21 + 0x318);
          if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
            __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
          }
          (*pcVar22)(lVar21,0);
          pcVar22 = *(code **)(lVar21 + 0x310);
          if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
            __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
          }
          (*pcVar22)(lVar21,0);
          tran_fp_get_power_val(lVar21,&uStack_60);
          __const_udelay(0xc49c08);
          goto LAB_00104994;
        }
      }
      else if (*(int *)(lVar21 + 0xdc) == 0) {
        pcVar22 = *(code **)(lVar21 + 0x310);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,1);
        pcVar22 = *(code **)(lVar21 + 0x318);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,1);
        tran_fp_get_power_val(lVar21,&uStack_60);
        __const_udelay(0xc49c08);
        goto LAB_00103ddc;
      }
      break;
    }
    puVar15 = &DAT_0011200b;
    uVar16 = 0x601;
LAB_00105544:
    printk(puVar15,"tran_fp_ioctl",uVar16);
    iVar11 = -0xe;
    goto code_r0x001048e0;
  case 6:
    printk(&DAT_00115a04,"tran_fp_ioctl",0x5e6);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if (lVar13 != 0) {
      puVar15 = &DAT_0011200b;
      uVar16 = 0x5e8;
      goto LAB_00105544;
    }
    *(int *)(lVar21 + 0x4e8) = (int)local_b0 * 1000000;
    printk(&DAT_001130c7,"tran_fp_ioctl",0x5ed);
    break;
  case 7:
    printk(&DAT_00117827,"tran_fp_ioctl",0x61c);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if (lVar13 != 0) {
      puVar15 = &DAT_0011200b;
      uVar16 = 0x61f;
      goto LAB_00105544;
    }
    lVar13 = *(long *)(lVar21 + 0x200);
    if (lVar13 != 0) {
      if ((int)local_b0 == 0) {
        iVar11 = pinctrl_select_state(lVar13,*(undefined8 *)(lVar21 + 0x218));
        __const_udelay(0xc49c08);
      }
      else {
        iVar11 = pinctrl_select_state(lVar13,*(undefined8 *)(lVar21 + 0x210));
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
        __const_udelay(0x418958);
      }
      goto code_r0x001048e0;
    }
    break;
  case 8:
    printk(&DAT_00111c96,"tran_fp_ioctl",0x62e);
    pm_stay_awake(*(undefined8 *)(lVar21 + 8));
    break;
  case 9:
    printk(&DAT_0011351e,"tran_fp_ioctl",0x632);
    pm_relax(*(undefined8 *)(lVar21 + 8));
    break;
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x6f:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7c:
  case 0x7d:
  case 0x7e:
  case 0x7f:
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
  case 0x8e:
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa6:
  case 0xa7:
  case 0xa9:
  case 0xb0:
    goto switchD_001026d0_default;
  case 0x11:
    printk(&DAT_001134e2,"tran_fp_ioctl",0x5af);
    if (*(char *)(lVar21 + 0x47a) == '\0') {
      if (*(int *)(lVar21 + 0xdc) == 1) {
        pcVar22 = *(code **)(lVar21 + 0x318);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,0);
        pcVar22 = *(code **)(lVar21 + 0x310);
        if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
          __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
        }
        (*pcVar22)(lVar21,0);
        *(undefined4 *)(lVar21 + 0xdc) = 0;
      }
      pcVar22 = *(code **)(lVar21 + 0x348);
      if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
      }
      (*pcVar22)(lVar21);
      uVar18 = *(ulong *)(lVar21 + 0x200);
      if (uVar18 == 0) {
        uVar18 = devm_pinctrl_get(*(undefined8 *)(lVar21 + 8));
        *(ulong *)(lVar21 + 0x200) = uVar18;
        if (0xfffffffffffff000 < uVar18) {
          printk(&DAT_001146d6,"tran_fp_ioctl",0x5ba);
          uVar18 = *(ulong *)(lVar21 + 0x200);
        }
      }
      iVar11 = pinctrl_select_state(uVar18,*(undefined8 *)(lVar21 + 0x220));
      if (iVar11 == 0) {
        puVar15 = &DAT_001179b7;
        uVar16 = 0x5c2;
      }
      else {
        puVar15 = &DAT_00113ac0;
        uVar16 = 0x5c0;
      }
      printk(puVar15,"tran_fp_ioctl",uVar16);
      goto LAB_001053a0;
    }
    break;
  case 0x12:
    printk(&DAT_0011755f,"tran_fp_ioctl",0x5c7);
    if (*(char *)(lVar21 + 0x47a) == '\0') break;
    if (g_tran_fp_req_irq_times == 1) {
      if (*(int *)(lVar21 + 0x4dc) == 1) {
        disable_irq_nosync(*(undefined4 *)(lVar21 + 0x1f0));
        *(undefined4 *)(lVar21 + 0x4dc) = 0;
      }
      free_irq(*(undefined4 *)(lVar21 + 0x1f0),lVar21);
      g_tran_fp_req_irq_times = 0;
    }
    pcVar22 = *(code **)(lVar21 + 0x338);
    if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
      __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
    }
    (*pcVar22)(lVar21);
    iVar11 = pinctrl_select_state(*(undefined8 *)(lVar21 + 0x200),*(undefined8 *)(lVar21 + 0x228));
    if (iVar11 != 0) {
      printk(&DAT_00115eb0,"tran_fp_ioctl",0x5d5);
    }
    pcVar22 = *(code **)(lVar21 + 0x348);
    if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
      __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
    }
    (*pcVar22)(lVar21);
    __const_udelay(0x418958);
    if (*(int *)(lVar21 + 0xdc) == 1) {
      pcVar22 = *(code **)(lVar21 + 0x318);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
      pcVar22 = *(code **)(lVar21 + 0x310);
      if (1 < ((ulong)(pcVar22 + -0x10fe28) >> 3 | (long)pcVar22 << 0x3d)) {
        __cfi_slowpath(0x1b8c2353e0d59f4a,pcVar22);
      }
      (*pcVar22)(lVar21,0);
      *(undefined4 *)(lVar21 + 0xdc) = 0;
    }
    __const_udelay(0xc49c08);
    if (*(long *)(lVar21 + 0x200) != 0) {
      devm_pinctrl_put();
      *(undefined8 *)(lVar21 + 0x200) = 0;
    }
    *(undefined1 *)(lVar21 + 0x47a) = 0;
    goto code_r0x001048e0;
  case 0x21:
    printk(&DAT_0011842f,"tran_fp_ioctl",0x636);
    tran_fp_get_power_val(lVar21,&uStack_60);
    break;
  case 0x31:
    printk(&DAT_00112bc2,"tran_fp_ioctl",0x63a);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if (lVar13 != 0) {
      puVar15 = &DAT_0011200b;
      uVar16 = 0x63d;
      goto LAB_00105544;
    }
    uVar10 = (int)local_b0;
    switch(local_b0 & 0xffffffff) {
    case 0:
      uVar10 = 0xfe;
      break;
    case 1:
      uVar10 = 3;
      break;
    case 2:
      uVar10 = 8;
      break;
    case 3:
      uVar10 = 9;
      break;
    case 4:
      uVar10 = 10;
      break;
    case 5:
      uVar10 = 0xb;
      break;
    case 6:
      uVar10 = 0x13;
      break;
    case 7:
      uVar10 = 0x14;
      break;
    case 8:
      uVar10 = 1;
    }
switchD_00101c98_default:
    _local_78 = CONCAT44(1,uVar10);
    tran_fp_report_key_nav_event(*(undefined8 *)(lVar21 + 0x138),&local_78);
    iStack_74 = 0;
LAB_001048cc:
    tran_fp_report_key_nav_event(*(undefined8 *)(lVar21 + 0x138),&local_78);
    break;
  case 0xa4:
    printk(&DAT_00117f98,"tran_fp_ioctl",0x5f0);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if (lVar13 != 0) {
      puVar15 = &DAT_0011200b;
      uVar16 = 0x5f3;
      goto LAB_00105544;
    }
    iVar11 = egisfp_interrupt_init
                       (lVar21,local_b0 & 0xffffffff,local_b0._4_4_,local_a8 & 0xffffffff);
    goto code_r0x001048e0;
  case 0xa5:
    printk(&DAT_001125e0,"tran_fp_ioctl",0x655);
    egisfp_interrupt_free(lVar21);
    break;
  case 0xa8:
    printk(&DAT_0011526a,"tran_fp_ioctl",0x659);
    *(undefined4 *)(lVar21 + 0x4d0) = 0;
    *(undefined4 *)(lVar21 + 0x4e0) = 1;
LAB_00104200:
    __wake_up(lVar21 + 0x248,1,1,0);
    break;
  case 0xaa:
    puVar15 = &DAT_00118c3c;
    uVar16 = 0x670;
LAB_001024d0:
    printk(puVar15,"tran_fp_ioctl",uVar16);
    pcVar22 = *(code **)(lVar21 + 0x330);
LAB_0010460c:
    if (0xd < ((ulong)(pcVar22 + -0x10ff00) >> 3 | (long)pcVar22 << 0x3d)) {
      __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar22);
    }
    (*pcVar22)(lVar21);
    break;
  case 0xab:
    puVar15 = &DAT_00114bfd;
    uVar16 = 0x674;
    goto LAB_00104604;
  case 0xac:
    printk(&DAT_0011905f,"tran_fp_ioctl",0x678);
    break;
  case 0xad:
    printk(&DAT_0011569b,"tran_fp_ioctl",0x649);
    lVar13 = *(long *)(lVar21 + 0x200);
    if (lVar13 == 0) break;
    uVar16 = *(undefined8 *)(lVar21 + 0x220);
LAB_001038f0:
    iVar11 = pinctrl_select_state(lVar13,uVar16);
    goto code_r0x001048e0;
  case 0xae:
    printk(&DAT_001125a2,"tran_fp_ioctl",0x64f);
    lVar13 = *(long *)(lVar21 + 0x200);
    if (lVar13 != 0) {
      uVar16 = *(undefined8 *)(lVar21 + 0x228);
      goto LAB_001038f0;
    }
    break;
  case 0xaf:
    printk(&DAT_00117aef,"tran_fp_ioctl",0x65f);
    break;
  case 0xb1:
    printk(&DAT_001168bc,"tran_fp_ioctl",0x662);
    lVar13 = _copy_from_user(&local_b0,param_3,0x10);
    if ((lVar13 != 0) || ((int)local_b0 == 0)) {
      local_b0 = CONCAT44(local_b0._4_4_,2000);
    }
    printk(&DAT_00117fd5,"tran_fp_ioctl",0x669);
    pm_wakeup_dev_event(*(undefined8 *)(lVar21 + 8),local_b0 & 0xffffffff,0);
    break;
  case 0xb2:
    printk(&DAT_00112261,"tran_fp_ioctl",0x66d);
    break;
  case 0xb3:
    printk(&DAT_001143d5,"tran_fp_ioctl",0x67b);
    local_b0 = CONCAT44(local_b0._4_4_,*(undefined4 *)(lVar21 + 0x458));
    lVar13 = _copy_to_user(param_3,&local_b0,0x10);
    if (lVar13 != 0) {
      puVar15 = &DAT_00116222;
      uVar16 = 0x67f;
      goto LAB_00105544;
    }
    break;
  default:
    if (param_2 != 0xc008730a) {
      if (param_2 != 0xc058660a) goto switchD_001026d0_default;
      printk(&DAT_00114bc3,"tran_fp_ioctl",0x59c);
      lVar13 = _copy_from_user(&driver_config,param_3,0x58);
      if (lVar13 != 0) {
        printk(&DAT_001134ac,"tran_fp_ioctl",0x59e);
        break;
      }
      ff_g_config = &driver_config;
      iVar11 = 0;
      g_log_level = DAT_00110918;
    }
    goto code_r0x001048e0;
  }
LAB_001048d8:
  iVar11 = 0;
code_r0x001048e0:
  mutex_unlock(lVar21 + 0x148);
  put_device(lVar20);
  lVar21 = (long)iVar11;
LAB_001048f4:
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(lVar21);
  }
  return;
}

