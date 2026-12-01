// osc_cali_store  entry=001102b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long osc_cali_store(long param_1,undefined8 param_2,undefined8 param_3,long param_4)

{
  undefined4 uVar1;
  ulong uVar2;
  int iVar3;
  ulong uVar4;
  undefined8 uVar5;
  ulong uVar6;
  undefined8 *in_x18;
  long lVar7;
  code *pcVar8;
  ulong uVar9;
  uint uVar10;
  long lVar11;
  undefined8 unaff_x30;
  int local_6c;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  lVar11 = *(long *)(param_1 + 0x98);
  local_6c = 0;
  iVar3 = kstrtouint(param_3,0,&local_6c);
  if (iVar3 < 0) {
    param_4 = (long)iVar3;
    goto LAB_00110348;
  }
  lVar7 = lVar11 + -0xb0;
  mutex_lock(lVar11 + 0x210);
  *(undefined1 *)(lVar11 + -0xae) = 1;
  if (local_6c == 2) {
    printk(&DAT_001193a1,"haptic_nv",0x39a,"upload_lra",*(undefined4 *)(lVar11 + -0x1c));
    uVar1 = *(undefined4 *)(lVar11 + -0x1c);
    pcVar8 = *(code **)(*(long *)(lVar11 + 0x2d8) + 0x108);
    if (9 < ((ulong)(pcVar8 + -0x114980) >> 3 | (long)pcVar8 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar8);
    }
    (*pcVar8)(lVar7,uVar1);
    rtp_osc_cali(lVar7);
  }
  else if (local_6c == 1) {
    printk(&DAT_00117776,"haptic_nv",0x390,"upload_lra");
    pcVar8 = *(code **)(*(long *)(lVar11 + 0x2d8) + 0x108);
    if (9 < ((ulong)(pcVar8 + -0x114980) >> 3 | (long)pcVar8 << 0x3d)) {
      __cfi_slowpath(0x288d426c28175a36,pcVar8);
    }
    (*pcVar8)(lVar7,0);
    iVar3 = rtp_osc_cali(lVar7);
    if (iVar3 == 0) {
      uVar9 = *(ulong *)(lVar11 + -0x10);
      pcVar8 = *(code **)(*(long *)(lVar11 + 0x2d8) + 0x168);
      if (1 < ((ulong)(pcVar8 + -0x114b78) >> 3 | (long)pcVar8 << 0x3d)) {
        __cfi_slowpath(0x3fa1e69bf068c404,pcVar8);
      }
      uVar4 = (*pcVar8)(lVar7);
      if (uVar4 == uVar9) {
        printk(&DAT_00119222,"haptic_nv",0x47c,"rtp_trim_lra_cali",uVar9);
      }
      else if (uVar4 < uVar9) {
        uVar10 = *(uint *)(lVar11 + -0x18);
        if (uVar10 == 0) {
          printk(&DAT_00118756,"haptic_nv",0x480,"rtp_trim_lra_cali");
        }
        else {
          uVar6 = uVar9 - uVar4;
          uVar2 = 0;
          if ((ulong)uVar10 != 0) {
            uVar2 = uVar4 / uVar10;
          }
          if (uVar2 < uVar6) {
            printk(&DAT_001181e0,"haptic_nv",0x485,"rtp_trim_lra_cali");
          }
          else {
            if ((uVar4 * 10) / 10000 <= uVar6) {
              uVar2 = 0;
              if (uVar4 / 1000 != 0) {
                uVar2 = (uVar6 * 4) / (uVar4 / 1000);
              }
              iVar3 = (int)((uVar2 & 0xffffffff) / 10);
              if (4 < (uint)((int)uVar2 + iVar3 * -10)) {
                iVar3 = (int)((uVar2 & 0xffffffff) / 10) + 1;
              }
              uVar10 = iVar3 + 0x20;
              goto LAB_00110540;
            }
            uVar5 = 0x48c;
LAB_00110694:
            printk(&DAT_00119dfb,"haptic_nv",uVar5,"rtp_trim_lra_cali",uVar9,uVar4);
          }
        }
      }
      else {
        uVar2 = uVar4 - uVar9;
        if (uVar4 < uVar9 || uVar2 == 0) {
          uVar10 = 0;
          iVar3 = 0x20;
LAB_00110540:
          *(int *)(lVar11 + -0x1c) = iVar3;
          printk(&DAT_001193a1,"haptic_nv",0x39a,"upload_lra",iVar3);
          uVar1 = *(undefined4 *)(lVar11 + -0x1c);
          pcVar8 = *(code **)(*(long *)(lVar11 + 0x2d8) + 0x108);
          if (9 < ((ulong)(pcVar8 + -0x114980) >> 3 | (long)pcVar8 << 0x3d)) {
            __cfi_slowpath(0x288d426c28175a36,pcVar8);
          }
          (*pcVar8)(lVar7,uVar1);
          printk(&DAT_0011859f,"haptic_nv",0x4af,"rtp_trim_lra_cali",uVar9,uVar4);
          printk(&DAT_00117ff1,"haptic_nv",0x4b0,"rtp_trim_lra_cali",uVar10,iVar3);
        }
        else {
          uVar10 = *(uint *)(lVar11 + -0x18);
          if (uVar10 == 0) {
            printk(&DAT_00118756,"haptic_nv",0x495,"rtp_trim_lra_cali");
          }
          else {
            uVar6 = 0;
            if ((ulong)uVar10 != 0) {
              uVar6 = uVar4 / uVar10;
            }
            if (uVar2 <= uVar6) {
              if (uVar2 < (uVar4 * 10) / 10000) {
                uVar5 = 0x4a0;
                goto LAB_00110694;
              }
              uVar6 = 0;
              if (uVar4 / 1000 != 0) {
                uVar6 = (uVar2 * 4) / (uVar4 / 1000);
              }
              iVar3 = (int)((uVar6 & 0xffffffff) / 10);
              if (4 < (uint)((int)uVar6 + iVar3 * -10)) {
                iVar3 = (int)((uVar6 & 0xffffffff) / 10) + 1;
              }
              uVar10 = 0x20 - iVar3;
              if (uVar10 < 0x20) {
                iVar3 = 0x40 - iVar3;
              }
              else {
                iVar3 = -iVar3;
              }
              goto LAB_00110540;
            }
            printk(&DAT_0011a523,"haptic_nv",0x49a,"rtp_trim_lra_cali");
          }
        }
      }
    }
  }
  *(undefined1 *)(lVar11 + -0xae) = 0;
  mutex_unlock(lVar11 + 0x210);
LAB_00110348:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

