// fsm_dump  entry=00105268

void fsm_dump(void)

{
  undefined8 *in_x18;
  undefined **ppuVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  ppuVar1 = (undefined **)fsm_dev_list;
  if ((undefined **)fsm_dev_list != &fsm_dev_list) {
    do {
      if (((ppuVar1 + -1 != (undefined **)0x0) && (((ulong)ppuVar1[0x54] & 1) != 0)) &&
         (((((*(ushort *)((long)ppuVar1 + 0x2da) & 0xff) == 0 ||
            (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar1 + 0x2da)) != 0)) &&
           ((DAT_00108bbe & *(ushort *)((long)ppuVar1 + 0x2ca)) != 0)) ||
          ((*(byte *)((long)ppuVar1 + 0x2de) >> 2 & 1) != 0)))) {
        fsm_reg_dump(ppuVar1 + -1);
      }
      ppuVar1 = (undefined **)*ppuVar1;
    } while (ppuVar1 != &fsm_dev_list);
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

