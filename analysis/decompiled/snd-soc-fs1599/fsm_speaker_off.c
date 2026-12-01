// fsm_speaker_off  entry=00101eac

void fsm_speaker_off(void)

{
  int iVar1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined **ppuVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0010a138,"fsm_speaker_off",DAT_00108bbe,DAT_00108bd4);
  mutex_lock(&g_fsm_mutex);
  DAT_00108bd4 = 0xf;
  DAT_00108be0 = DAT_00108be0 | 0x4000;
  iVar1 = fsm_try_init();
  if (iVar1 == 0) {
    ppuVar3 = (undefined **)fsm_dev_list;
    if ((undefined **)fsm_dev_list != &fsm_dev_list) {
      do {
        if (((ppuVar3 + -1 != (undefined **)0x0) && (((ulong)ppuVar3[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar3 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar3 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar3 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar3 + 0x2de) >> 2 & 1) != 0)))) {
          pcVar2 = (code *)ppuVar3[0x46];
          if (pcVar2 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_set_mute",*(undefined1 *)((long)ppuVar3 + 0x2c1));
          }
          else {
            if (pcVar2 != __typeid__ZTSFiP7fsm_deviE_global_addr) {
              __cfi_slowpath(0xc7c9098b249cdb70,pcVar2);
            }
            (*pcVar2)(ppuVar3 + -1,2);
          }
        }
        ppuVar3 = (undefined **)*ppuVar3;
      } while (ppuVar3 != &fsm_dev_list);
    }
    usleep_range(30000,0x7531);
    ppuVar3 = (undefined **)fsm_dev_list;
    if ((undefined **)fsm_dev_list != &fsm_dev_list) {
      do {
        if (((ppuVar3 + -1 != (undefined **)0x0) && (((ulong)ppuVar3[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar3 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar3 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar3 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar3 + 0x2de) >> 2 & 1) != 0)))) {
          pcVar2 = (code *)ppuVar3[0x47];
          if (pcVar2 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_shut_down",*(undefined1 *)((long)ppuVar3 + 0x2c1));
          }
          else {
            if (2 < ((ulong)(pcVar2 + -0x108800) >> 3 | (long)pcVar2 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar2);
            }
            (*pcVar2)(ppuVar3 + -1);
          }
        }
        ppuVar3 = (undefined **)*ppuVar3;
      } while (ppuVar3 != &fsm_dev_list);
    }
    DAT_00108be0 = DAT_00108be0 & 0xfff9ffbf;
    mutex_unlock(&g_fsm_mutex);
    fsm_set_scene(0);
  }
  else {
    printk(&DAT_001095d5,"fsm_speaker_off",iVar1);
    mutex_unlock(&g_fsm_mutex);
  }
  return;
}

