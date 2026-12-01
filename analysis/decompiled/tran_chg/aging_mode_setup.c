// aging_mode_setup  entry=001016b0

void aging_mode_setup(void)

{
  long lVar1;
  undefined *puVar2;
  char *pcVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = of_find_node_opts_by_path("/chosen",0);
  if (lVar1 == 0) {
    puVar2 = &DAT_00104a71;
  }
  else {
    pcVar3 = (char *)of_get_property(lVar1,"bootargs",0);
    if (pcVar3 != (char *)0x0) {
      pcVar3 = strstr(pcVar3,"tran_aging_mode=1");
      tran_is_aging_mode = (uint)(pcVar3 != (char *)0x0);
      printk(&DAT_0010413d,"aging_mode_setup");
      return;
    }
    puVar2 = &DAT_001044c3;
  }
  printk(puVar2,"aging_mode_setup");
  return;
}

