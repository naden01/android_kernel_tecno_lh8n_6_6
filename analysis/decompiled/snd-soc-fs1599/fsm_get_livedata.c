// fsm_get_livedata  entry=00104fb0

void fsm_get_livedata(uint *param_1)

{
  ushort uVar1;
  undefined **ppuVar2;
  long lVar3;
  uint uVar4;
  int iVar5;
  undefined8 *in_x18;
  uint uVar6;
  int iVar7;
  code *pcVar8;
  undefined **ppuVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = DAT_00108c30;
  if ((param_1 == (uint *)0x0) || (DAT_00108c30 == 0)) {
    printk(&DAT_00109a4e,"fsm_get_livedata");
  }
  else {
    mutex_lock(&g_fsm_mutex);
    iVar7 = 0;
    do {
      if ((undefined **)fsm_dev_list == &fsm_dev_list) {
LAB_0010515c:
        printk(&DAT_0010944b,"fsm_get_livedata",iVar7);
        break;
      }
      uVar6 = 0;
      ppuVar9 = (undefined **)fsm_dev_list;
      do {
        ppuVar2 = ppuVar9 + -1;
        if (((ppuVar2 != (undefined **)0x0) && (((ulong)ppuVar9[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar9 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar9 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar9 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar9 + 0x2de) >> 2 & 1) != 0)))) {
          if (((DAT_00108be0 >> 6 & 1) == 0) ||
             (pcVar8 = (code *)ppuVar9[0x4a], pcVar8 == (code *)0x0)) {
            uVar4 = 0;
          }
          else {
            if (2 < ((ulong)(pcVar8 + -0x108800) >> 3 | (long)pcVar8 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar8);
            }
            uVar4 = (*pcVar8)(ppuVar2);
          }
          if (((DAT_00108be0 >> 0x12 & 1) != 0) &&
             (pcVar8 = (code *)ppuVar9[0x4f], pcVar8 != (code *)0x0)) {
            if (2 < ((ulong)(pcVar8 + -0x108800) >> 3 | (long)pcVar8 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar8);
            }
            uVar4 = (*pcVar8)(ppuVar2);
          }
          uVar6 = uVar4 | uVar6;
        }
        ppuVar9 = (undefined **)*ppuVar9;
      } while (ppuVar9 != &fsm_dev_list);
      if (uVar6 == 0) goto LAB_0010515c;
      usleep_range(20000,0x4e21);
      iVar7 = iVar7 + 1;
    } while (iVar7 != 0x14);
    uVar1 = *(ushort *)(lVar3 + 0x1a);
    *param_1 = (uint)uVar1;
    if (uVar1 != 0) {
      iVar7 = 0;
      do {
        if (g_fsm_config != '\0') {
          for (ppuVar9 = (undefined **)fsm_dev_list; ppuVar9 != &fsm_dev_list;
              ppuVar9 = (undefined **)*ppuVar9) {
            if ((ppuVar9 + -1 != (undefined **)0x0) && (*(int *)(ppuVar9 + 0x5d) == iVar7)) {
              iVar5 = fsm_get_index_by_position(*(undefined1 *)((long)ppuVar9 + 0x2da));
              if ((-1 < iVar5) && (param_1 + (ulong)(uint)(iVar5 * 6) + 1 != (uint *)0x0)) {
                pcVar8 = (code *)ppuVar9[0x51];
                if (pcVar8 == (code *)0x0) {
                  printk(&DAT_00109ab3,"fsm_stub_get_livedata",
                         *(undefined1 *)((long)ppuVar9 + 0x2c1));
                }
                else {
                  __cfi_slowpath(0x4e580949bd903a8e,pcVar8);
                  (*pcVar8)(ppuVar9 + -1,param_1 + (ulong)(uint)(iVar5 * 6) + 1);
                }
              }
              break;
            }
          }
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < (int)*param_1);
    }
    mutex_unlock(&g_fsm_mutex);
  }
  return;
}

