// fsm_set_re25_data  entry=00104510

undefined8 fsm_set_re25_data(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  int iVar5;
  undefined **ppuVar6;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == (int *)0x0) || (*param_1 < 1)) {
    uVar4 = 0xffffffea;
  }
  else {
    mutex_lock(&g_fsm_mutex);
    if (0 < *param_1) {
      iVar5 = 0;
      do {
        if (g_fsm_config != '\0') {
          for (ppuVar6 = (undefined **)fsm_dev_list; ppuVar6 != &fsm_dev_list;
              ppuVar6 = (undefined **)*ppuVar6) {
            if ((ppuVar6 != (undefined **)0x8) && (*(int *)(ppuVar6 + 0x5d) == iVar5)) {
              uVar3 = fsm_get_index_by_position(*(undefined1 *)((long)ppuVar6 + 0x2da));
              if ((int)uVar3 < 0) {
                printk(&DAT_00109720,"fsm_set_re25_data",*(undefined1 *)((long)ppuVar6 + 0x2c1));
              }
              else {
                iVar2 = param_1[(ulong)uVar3 + 1];
                iVar1 = iVar2 + 3;
                if (-1 < iVar2) {
                  iVar1 = iVar2;
                }
                if ((*(byte *)((long)ppuVar6 + 0x2de) & 0x28) != 0) {
                  iVar2 = iVar1 >> 2;
                }
                *(int *)(ppuVar6 + 0x5e) = iVar2;
                printk(&DAT_00109ac9,"fsm_set_re25_data",*(undefined1 *)((long)ppuVar6 + 0x2c1),
                       (ulong)uVar3,*(undefined1 *)((long)ppuVar6 + 0x2da));
              }
              goto LAB_001045f8;
            }
          }
        }
        printk(&DAT_00109e25,"fsm_set_re25_data",iVar5);
LAB_001045f8:
        iVar5 = iVar5 + 1;
      } while (iVar5 < *param_1);
    }
    mutex_unlock(&g_fsm_mutex);
    uVar4 = 0;
  }
  return uVar4;
}

