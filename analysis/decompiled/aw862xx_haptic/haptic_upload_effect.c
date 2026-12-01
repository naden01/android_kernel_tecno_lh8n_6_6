// haptic_upload_effect  entry=0010eb24

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void haptic_upload_effect(long param_1,ushort *param_2)

{
  int iVar1;
  byte bVar2;
  int iVar3;
  undefined8 uVar4;
  ulong uVar5;
  long lVar6;
  undefined *puVar7;
  ushort uVar8;
  uint uVar9;
  uint uVar10;
  undefined1 uVar11;
  undefined8 *in_x18;
  long lVar12;
  uint uVar13;
  undefined8 unaff_x30;
  ushort local_4c [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar12 = *(long *)(param_1 + 0x2d8);
  printk(&DAT_00118bc4,"haptic_nv",0xde3,"haptic_upload_effect",*param_2);
  if (*(char *)(lVar12 + 1) == '\0') {
    printk(&DAT_00118125,"haptic_nv",0xde6,"haptic_upload_effect");
  }
  else if (*(char *)(lVar12 + 2) == '\0') {
    uVar5 = hrtimer_active(lVar12 + 0x2f8);
    if ((uVar5 & 1) != 0) {
      lVar6 = __hrtimer_get_remaining(lVar12 + 0x2f8,0);
      lVar6 = lVar6 / 1000;
      printk(&DAT_00117522,"haptic_nv",0xdf0,"haptic_upload_effect",lVar6);
      usleep_range(lVar6,lVar6 + 100);
    }
    mutex_lock(lVar12 + 0x2c0);
    local_4c[0] = 0;
    bVar2 = *(byte *)(lVar12 + 0x378);
    if (bVar2 == 0) {
      puVar7 = &DAT_001183ab;
      uVar4 = 0xda7;
      uVar8 = 0;
LAB_0010ed34:
      printk(puVar7,"haptic_nv",uVar4,"parse_effect",uVar8);
    }
    else {
      uVar8 = *param_2;
      iVar1 = *(int *)(lVar12 + 0x7c);
      *(uint *)(lVar12 + 0x4c) = (uint)uVar8;
      uVar13 = (uint)bVar2;
      if (uVar8 == 0x51) {
        printk(&DAT_00119f42,"haptic_nv",0xdb7,"parse_effect");
        iVar3 = _copy_from_user(local_4c,*(undefined8 *)(param_2 + 0x14));
        if (iVar3 == 0) {
          uVar9 = (uint)local_4c[0];
          if ((local_4c[0] != 0) && ((uint)local_4c[0] <= (uint)bVar2 + iVar1 + 1)) {
            uVar10 = (uint)local_4c[0];
            *(uint *)(lVar12 + 0x40) = uVar10;
            if (uVar10 < uVar13) {
              uVar11 = 1;
              *(undefined1 *)(lVar12 + 0xc) = 1;
            }
            else if (uVar10 - uVar13 == 0) {
              *(undefined4 *)(lVar12 + 0x40) = 0xffffffff;
              printk(&DAT_00119549,"haptic_nv",0xdcd,"parse_effect");
              uVar9 = *(uint *)(lVar12 + 0x40);
              uVar11 = *(undefined1 *)(lVar12 + 0xc);
            }
            else {
              uVar11 = 4;
              *(undefined1 *)(lVar12 + 0xc) = 4;
              *(uint *)(lVar12 + 0x88) = uVar10 - uVar13;
            }
            printk(&DAT_0011815a,"haptic_nv",0xdd1,"parse_effect",uVar9,uVar11);
            goto LAB_0010ed38;
          }
          printk(&DAT_00118956,"haptic_nv",0xdbf,"parse_effect");
        }
        *(undefined4 *)(lVar12 + 0x40) = 0xffffffff;
      }
      else {
        if (uVar8 != 0x52) {
          puVar7 = &DAT_0011aaaa;
          uVar4 = 0xdd4;
          goto LAB_0010ed34;
        }
        printk(&DAT_00117d52,"haptic_nv",0xdb1,"parse_effect");
        uVar8 = param_2[5];
        *(undefined1 *)(lVar12 + 0xc) = 2;
        *(uint *)(lVar12 + 0x3c) = (uint)uVar8;
        *(uint *)(lVar12 + 0x40) = uVar13;
      }
    }
LAB_0010ed38:
    mutex_unlock(lVar12 + 0x2c0);
    uVar4 = 0;
    goto LAB_0010eb90;
  }
  uVar4 = 0xffffffde;
LAB_0010eb90:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

