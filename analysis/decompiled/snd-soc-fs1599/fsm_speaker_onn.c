// fsm_speaker_onn  entry=00100438

void fsm_speaker_onn(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  code *pcVar4;
  undefined8 *in_x18;
  undefined **ppuVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0010a138,"fsm_speaker_onn",DAT_00108bbe,DAT_00108bd4);
  mutex_lock(&g_fsm_mutex);
  DAT_00108be0 = DAT_00108be0 & 0xffffbfff;
  iVar3 = fsm_try_init();
  if (iVar3 == 0) {
    ppuVar5 = (undefined **)fsm_dev_list;
    if ((undefined **)fsm_dev_list != &fsm_dev_list) {
      do {
        if (((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar5 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar5 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar5 + 0x2de) >> 2 & 1) != 0)))) {
          fsm_stub_switch_preset(ppuVar5 + -1);
        }
        ppuVar5 = (undefined **)*ppuVar5;
      } while (ppuVar5 != &fsm_dev_list);
      ppuVar5 = (undefined **)fsm_dev_list;
      if ((undefined **)fsm_dev_list != &fsm_dev_list) {
        do {
          if (((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) &&
             (((((*(ushort *)((long)ppuVar5 + 0x2da) & 0xff) == 0 ||
                (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar5 + 0x2da)) != 0)) &&
               ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) ||
              ((*(byte *)((long)ppuVar5 + 0x2de) >> 2 & 1) != 0)))) {
            pcVar4 = (code *)ppuVar5[0x43];
            if (pcVar4 == (code *)0x0) {
              printk(&DAT_00109ab3,"fsm_stub_start_up",*(undefined1 *)((long)ppuVar5 + 0x2c1));
            }
            else {
              if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
                __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
              }
              (*pcVar4)(ppuVar5 + -1);
            }
          }
          ppuVar5 = (undefined **)*ppuVar5;
        } while (ppuVar5 != &fsm_dev_list);
      }
    }
    usleep_range(10000,0x2711);
    ppuVar5 = (undefined **)fsm_dev_list;
    if ((undefined **)fsm_dev_list == &fsm_dev_list) {
      ppuVar5 = &fsm_dev_list;
    }
    else {
      do {
        if (((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar5 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar5 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar5 + 0x2de) >> 2 & 1) != 0)))) {
          pcVar4 = (code *)ppuVar5[0x46];
          if (pcVar4 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)((long)ppuVar5 + 0x2c1));
          }
          else {
            if (pcVar4 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
              __cfi_slowpath(0xc7c9098b249cdb70,pcVar4);
            }
            (*pcVar4)(ppuVar5 + -1,0);
          }
        }
        ppuVar5 = (undefined **)*ppuVar5;
      } while (ppuVar5 != &fsm_dev_list);
      ppuVar5 = (undefined **)fsm_dev_list;
    }
    DAT_00108bba = DAT_00108bbc;
    uVar2 = DAT_00108be0 | 0x20000;
    uVar1 = DAT_00108be0 >> 6;
    DAT_00108be0 = uVar2;
    if (((uVar1 & 1) != 0) && (ppuVar5 != &fsm_dev_list)) {
      do {
        if (((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar5 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar5 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar5 + 0x2de) >> 2 & 1) != 0)))) {
          pcVar4 = (code *)ppuVar5[0x4b];
          if (pcVar4 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_pre_calib",*(undefined1 *)((long)ppuVar5 + 0x2c1));
          }
          else {
            if (2 < ((ulong)(pcVar4 + -0x108800) >> 3 | (long)pcVar4 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar4);
            }
            (*pcVar4)(ppuVar5 + -1);
          }
        }
        ppuVar5 = (undefined **)*ppuVar5;
      } while (ppuVar5 != &fsm_dev_list);
    }
  }
  else {
    printk(&DAT_00109e5e,"fsm_speaker_onn",iVar3);
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

