// fsm_get_fsm_dev  entry=00102d6c

undefined ** fsm_get_fsm_dev(char param_1)

{
  undefined **ppuVar1;
  
  if ((g_fsm_config != '\0') &&
     (ppuVar1 = (undefined **)fsm_dev_list, (undefined **)fsm_dev_list != &fsm_dev_list)) {
    do {
      if ((ppuVar1 + -1 != (undefined **)0x0) && (*(char *)((long)ppuVar1 + 0x2c1) == param_1)) {
        return ppuVar1 + -1;
      }
      ppuVar1 = (undefined **)*ppuVar1;
    } while (ppuVar1 != &fsm_dev_list);
  }
  return (undefined **)0x0;
}

