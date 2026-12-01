// fsm_set_sel_mask  entry=0010472c

void fsm_set_sel_mask(byte param_1)

{
  undefined8 *in_x18;
  undefined **ppuVar1;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  DAT_00108bd4 = param_1;
  if (((DAT_00108be0._2_1_ >> 1 & 1) != 0) &&
     (ppuVar1 = (undefined **)fsm_dev_list, (undefined **)fsm_dev_list != &fsm_dev_list)) {
    do {
      if (((ppuVar1 + -1 != (undefined **)0x0) && (((ulong)ppuVar1[0x54] & 1) != 0)) &&
         (((((*(ushort *)((long)ppuVar1 + 0x2da) & 0xff) == 0 ||
            (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar1 + 0x2da)) != 0)) &&
           ((DAT_00108bbe & *(ushort *)((long)ppuVar1 + 0x2ca)) != 0)) ||
          ((*(byte *)((long)ppuVar1 + 0x2de) >> 2 & 1) != 0)))) {
        fsm_stub_switch_preset(ppuVar1 + -1);
      }
      ppuVar1 = (undefined **)*ppuVar1;
    } while (ppuVar1 != &fsm_dev_list);
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

