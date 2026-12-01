// fsm_set_scene  entry=00102154

void fsm_set_scene(ulong param_1)

{
  uint uVar1;
  code *pcVar2;
  undefined8 *in_x18;
  ulong uVar3;
  undefined **ppuVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar3 = param_1 & 0xffffffff;
  uVar1 = (uint)param_1;
  if (0x11 < uVar1) {
    printk(&DAT_001098fd,"fsm_set_scene",uVar3);
    return;
  }
  mutex_lock(&g_fsm_mutex);
  if (uVar1 == 0x11) {
    printk(&DAT_00109e0c,"fsm_set_scene",0x11);
    DAT_00108be0 = DAT_00108be0 | 0x40000;
  }
  else {
    if (uVar1 != 0x10) {
      if ((DAT_00108be0 >> 6 & 1) != 0) {
        ppuVar4 = (undefined **)fsm_dev_list;
        if ((undefined **)fsm_dev_list != &fsm_dev_list) {
          do {
            if (((ppuVar4 + -1 != (undefined **)0x0) && (((ulong)ppuVar4[0x54] & 1) != 0)) &&
               (((((*(ushort *)((long)ppuVar4 + 0x2da) & 0xff) == 0 ||
                  (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar4 + 0x2da)) != 0)) &&
                 ((DAT_00108bbe & *(ushort *)((long)ppuVar4 + 0x2ca)) != 0)) ||
                ((*(byte *)((long)ppuVar4 + 0x2de) >> 2 & 1) != 0)))) {
              pcVar2 = (code *)ppuVar4[0x4d];
              if (pcVar2 == (code *)0x0) {
                printk(&DAT_00109ab3,"fsm_stub_post_calib",*(undefined1 *)((long)ppuVar4 + 0x2c1));
              }
              else {
                if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
                  __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
                }
                (*pcVar2)(ppuVar4 + -1);
              }
            }
            ppuVar4 = (undefined **)*ppuVar4;
          } while (ppuVar4 != &fsm_dev_list);
        }
        DAT_00108be0 = DAT_00108be0 & 0xffffffbf;
      }
      if ((DAT_00108be0 >> 0x12 & 1) != 0) {
        ppuVar4 = (undefined **)fsm_dev_list;
        if ((undefined **)fsm_dev_list != &fsm_dev_list) {
          do {
            if (((ppuVar4 + -1 != (undefined **)0x0) && (((ulong)ppuVar4[0x54] & 1) != 0)) &&
               (((((*(ushort *)((long)ppuVar4 + 0x2da) & 0xff) == 0 ||
                  (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar4 + 0x2da)) != 0)) &&
                 ((DAT_00108bbe & *(ushort *)((long)ppuVar4 + 0x2ca)) != 0)) ||
                ((*(byte *)((long)ppuVar4 + 0x2de) >> 2 & 1) != 0)))) {
              pcVar2 = (code *)ppuVar4[0x50];
              if (pcVar2 == (code *)0x0) {
                printk(&DAT_00109ab3,"fsm_stub_post_f0",*(undefined1 *)((long)ppuVar4 + 0x2c1));
              }
              else {
                if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
                  __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
                }
                (*pcVar2)(ppuVar4 + -1);
              }
            }
            ppuVar4 = (undefined **)*ppuVar4;
          } while (ppuVar4 != &fsm_dev_list);
        }
        DAT_00108be0 = DAT_00108be0 & 0xfffbffff;
      }
      goto LAB_00102380;
    }
    printk(&DAT_00109a1a,"fsm_set_scene",0x10);
    DAT_00108be0 = DAT_00108be0 | 0x40;
  }
  uVar3 = 0;
  DAT_00108bd4 = 0xf;
LAB_00102380:
  DAT_00108bbe = (ushort)(1L << (uVar3 & 0x3f));
  fsm_try_init();
  ppuVar4 = (undefined **)fsm_dev_list;
  if ((undefined **)fsm_dev_list != &fsm_dev_list) {
    do {
      if (((ppuVar4 + -1 != (undefined **)0x0) && (((ulong)ppuVar4[0x54] & 1) != 0)) &&
         (((((*(ushort *)((long)ppuVar4 + 0x2da) & 0xff) == 0 ||
            (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar4 + 0x2da)) != 0)) &&
           ((DAT_00108bbe & *(ushort *)((long)ppuVar4 + 0x2ca)) != 0)) ||
          ((*(byte *)((long)ppuVar4 + 0x2de) >> 2 & 1) != 0)))) {
        fsm_stub_switch_preset(ppuVar4 + -1);
      }
      ppuVar4 = (undefined **)*ppuVar4;
    } while (ppuVar4 != &fsm_dev_list);
  }
  if ((DAT_00108be0 >> 0x11 & 1) != 0) {
    if ((DAT_00108be0 >> 6 & 1) == 0) {
      if (((DAT_00108be0 >> 0x12 & 1) != 0) &&
         (ppuVar4 = (undefined **)fsm_dev_list, (undefined **)fsm_dev_list != &fsm_dev_list)) {
        do {
          if (((ppuVar4 + -1 != (undefined **)0x0) && (((ulong)ppuVar4[0x54] & 1) != 0)) &&
             (((((*(ushort *)((long)ppuVar4 + 0x2da) & 0xff) == 0 ||
                (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar4 + 0x2da)) != 0)) &&
               ((DAT_00108bbe & *(ushort *)((long)ppuVar4 + 0x2ca)) != 0)) ||
              ((*(byte *)((long)ppuVar4 + 0x2de) >> 2 & 1) != 0)))) {
            pcVar2 = (code *)ppuVar4[0x4e];
            if (pcVar2 == (code *)0x0) {
              printk(&DAT_00109ab3,"fsm_stub_pre_f0",*(undefined1 *)((long)ppuVar4 + 0x2c1));
            }
            else {
              if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
                __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
              }
              (*pcVar2)(ppuVar4 + -1);
            }
          }
          ppuVar4 = (undefined **)*ppuVar4;
        } while (ppuVar4 != &fsm_dev_list);
      }
    }
    else {
      ppuVar4 = (undefined **)fsm_dev_list;
      if ((undefined **)fsm_dev_list != &fsm_dev_list) {
        do {
          if (((ppuVar4 + -1 != (undefined **)0x0) && (((ulong)ppuVar4[0x54] & 1) != 0)) &&
             (((((*(ushort *)((long)ppuVar4 + 0x2da) & 0xff) == 0 ||
                (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar4 + 0x2da)) != 0)) &&
               ((DAT_00108bbe & *(ushort *)((long)ppuVar4 + 0x2ca)) != 0)) ||
              ((*(byte *)((long)ppuVar4 + 0x2de) >> 2 & 1) != 0)))) {
            pcVar2 = (code *)ppuVar4[0x4b];
            if (pcVar2 == (code *)0x0) {
              printk(&DAT_00109ab3,"fsm_stub_pre_calib",*(undefined1 *)((long)ppuVar4 + 0x2c1));
            }
            else {
              if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
                __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
              }
              (*pcVar2)(ppuVar4 + -1);
            }
          }
          ppuVar4 = (undefined **)*ppuVar4;
        } while (ppuVar4 != &fsm_dev_list);
      }
    }
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

