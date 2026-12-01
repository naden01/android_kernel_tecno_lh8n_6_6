// chg_get_cmd  entry=0010b0f4

undefined1 * chg_get_cmd(void)

{
  long lVar1;
  char *__src;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (__chg_cmdline == '\0') {
    lVar1 = of_find_node_opts_by_path("/chosen",0);
    if (lVar1 == 0) {
      puVar2 = &DAT_0011ac76;
      uVar3 = 0xc8d;
    }
    else {
      __src = (char *)of_get_property(lVar1,"bootargs",0);
      if (__src != (char *)0x0) {
        strcpy(&__chg_cmdline,__src);
        return &__chg_cmdline;
      }
      puVar2 = &DAT_001184c3;
      uVar3 = 0xc88;
    }
    printk(puVar2,"haptic_nv",uVar3,"chg_get_cmd","chg_get_cmd");
  }
  return &__chg_cmdline;
}

