// fsm_deinit  entry=00105324

void fsm_deinit(void)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined **ppuVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  if (g_fsm_config != '\0') {
    ppuVar2 = (undefined **)fsm_dev_list;
    if ((undefined **)fsm_dev_list != &fsm_dev_list) {
      do {
        if (((ppuVar2 + -1 != (undefined **)0x0) && (((ulong)ppuVar2[0x54] & 1) != 0)) &&
           (((((*(ushort *)((long)ppuVar2 + 0x2da) & 0xff) == 0 ||
              (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar2 + 0x2da)) != 0)) &&
             ((DAT_00108bbe & *(ushort *)((long)ppuVar2 + 0x2ca)) != 0)) ||
            ((*(byte *)((long)ppuVar2 + 0x2de) >> 2 & 1) != 0)))) {
          pcVar1 = (code *)ppuVar2[0x48];
          if (pcVar1 == (code *)0x0) {
            printk(&DAT_00109ab3,"fsm_stub_dev_deinit",*(undefined1 *)((long)ppuVar2 + 0x2c1));
          }
          else {
            if (2 < ((ulong)(pcVar1 + -0x108800) >> 3 | (long)pcVar1 << 0x3d)) {
              __cfi_slowpath(0x18f5bb1f4c60bc2,pcVar1);
            }
            (*pcVar1)(ppuVar2 + -1);
          }
        }
        ppuVar2 = (undefined **)*ppuVar2;
      } while (ppuVar2 != &fsm_dev_list);
    }
    if (DAT_00108c30 != 0) {
      kfree();
    }
    DAT_00108c30 = 0;
    g_fsm_fw_init = 0;
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

