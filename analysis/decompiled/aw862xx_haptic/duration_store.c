// duration_store  entry=001139c4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 duration_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  long lVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  long lVar5;
  code *pcVar6;
  undefined8 *in_x18;
  long lVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  long lVar10;
  undefined8 unaff_x30;
  uint local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar10 = *(long *)(param_1 + 0x98);
  local_4c = 0;
  iVar4 = kstrtouint(param_3,0,&local_4c);
  uVar3 = local_4c;
  if ((-1 < iVar4) && (local_4c != 0)) {
    lVar7 = lVar10 + -0xb0;
    *(uint *)(lVar10 + -0x74) = local_4c;
    printk(&DAT_00117f6f,"haptic_nv",0x340,"ram_config");
    printk(&DAT_00117f6f,"haptic_nv",0x322,"analyse_duration_range");
    lVar5 = 0;
    do {
      iVar4 = (int)lVar5;
      if (iVar4 == -2) {
        uVar2 = 100;
        if (uVar3 != 200) {
          uVar2 = uVar3;
        }
        uVar3 = 0;
        if (uVar2 != 0xc) {
          uVar3 = uVar2;
        }
        if ((uVar3 == 0x5f) || (uVar3 == 0x41)) {
LAB_00113b10:
          uVar9 = 1;
          uVar8 = 0;
          *(undefined1 *)(lVar10 + -0xa4) = 1;
        }
        else if (((int)uVar3 < 1) || (*(uint *)(lVar10 + 0x4c0) <= uVar3)) {
          if ((*(uint *)(lVar10 + 0x4c0) <= uVar3) && (uVar3 < *(uint *)(lVar10 + 0x4c4)))
          goto LAB_00113b10;
          if ((uVar3 < *(uint *)(lVar10 + 0x4c4)) ||
             ((uVar3 == 0x41 || (*(uint *)(lVar10 + 0x4c8) <= uVar3)))) {
            if ((uVar3 == 0x5f) || (uVar3 < *(uint *)(lVar10 + 0x4c8))) {
              uVar9 = 0;
              uVar8 = 0;
              *(undefined1 *)(lVar10 + -0xa4) = 1;
            }
            else {
              uVar8 = 0xe;
              *(undefined1 *)(lVar10 + -0xa4) = 2;
              uVar9 = 4;
            }
          }
          else {
            uVar8 = 0xe;
            *(undefined1 *)(lVar10 + -0xa4) = 1;
            uVar9 = 5;
          }
        }
        else {
          uVar8 = 0;
          *(undefined1 *)(lVar10 + -0xa4) = 1;
          uVar9 = 3;
        }
        printk(&DAT_00118809,"haptic_nv",0x381,"ram_config",*(undefined4 *)(lVar10 + -0x74),uVar9);
        pcVar6 = *(code **)(*(long *)(lVar10 + 0x2d8) + 0xa8);
        if (5 < ((ulong)(pcVar6 + -0x114900) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x280e06efeabacbd6,pcVar6);
        }
        (*pcVar6)(lVar7,0,uVar9);
        pcVar6 = *(code **)(*(long *)(lVar10 + 0x2d8) + 0xb8);
        if (5 < ((ulong)(pcVar6 + -0x114900) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x280e06efeabacbd6,pcVar6);
        }
        (*pcVar6)(lVar7,0,uVar8);
        pcVar6 = *(code **)(*(long *)(lVar10 + 0x2d8) + 0xa8);
        if (5 < ((ulong)(pcVar6 + -0x114900) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x280e06efeabacbd6,pcVar6);
        }
        (*pcVar6)(lVar7,1,0);
        pcVar6 = *(code **)(*(long *)(lVar10 + 0x2d8) + 0xb8);
        if (5 < ((ulong)(pcVar6 + -0x114900) >> 3 | (long)pcVar6 << 0x3d)) {
          __cfi_slowpath(0x280e06efeabacbd6,pcVar6);
        }
        (*pcVar6)(lVar7,1,0);
        printk(&DAT_0011784e,"haptic_nv",0x5db,"duration_store",*(undefined4 *)(lVar10 + -0x74));
        goto LAB_00113a1c;
      }
      lVar1 = lVar5 * 4;
      lVar5 = lVar5 + -1;
    } while (*(int *)(lVar7 + (ulong)(iVar4 + 1) * 4 + 0x570) < *(int *)(lVar10 + 0x4c8 + lVar1));
    printk(&DAT_001193f2,"haptic_nv",0x333,"analyse_duration_range");
  }
LAB_00113a1c:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

