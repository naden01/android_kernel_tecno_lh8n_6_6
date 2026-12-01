// fsm_get_fsm_dev_by_id  entry=00102dcc

undefined ** fsm_get_fsm_dev_by_id(int param_1)

{
  undefined **ppuVar1;
  
  if ((g_fsm_config != '\0') &&
     (ppuVar1 = (undefined **)fsm_dev_list, (undefined **)fsm_dev_list != &fsm_dev_list)) {
    do {
      if ((ppuVar1 + -1 != (undefined **)0x0) && (*(int *)(ppuVar1 + 0x5d) == param_1)) {
        return ppuVar1 + -1;
      }
      ppuVar1 = (undefined **)*ppuVar1;
    } while (ppuVar1 != &fsm_dev_list);
  }
  return (undefined **)0x0;
}

