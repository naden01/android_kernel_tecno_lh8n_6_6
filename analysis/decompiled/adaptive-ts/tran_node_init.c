// tran_node_init  entry=00102cc4

void tran_node_init(long param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  long *plVar4;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar5 = *(long *)(param_1 + 0x290);
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tran_node_init",0x42c);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:tran_platform_t is NULL!\n";
    pcVar2 = "tran_node_init";
    uVar3 = 0x42f;
    goto LAB_00103038;
  }
  plVar4 = *(long **)(param_1 + 0x290);
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tran_proc_node_create",0x3d8);
  if ((plVar4 == (long *)0x0) || (lVar5 = *plVar4, lVar5 == 0)) {
    lVar5 = proc_create("tp_selftest",0x1b6,0,&tran_flash_fops);
    if (lVar5 == 0) {
      uVar3 = 0x3e3;
LAB_00102da0:
      printk(&DAT_0010714a,"tran_proc_node_create",uVar3);
    }
  }
  else {
    lVar5 = proc_create(lVar5,0x1b6,0,&tran_flash_fops);
    if (lVar5 == 0) {
      uVar3 = 0x3de;
      goto LAB_00102da0;
    }
  }
  lVar5 = proc_create("tran_selftest_data",0x1b6,0,&tran_fac_selftest_fops);
  if (lVar5 == 0) {
    printk(&DAT_00107c1a,"tran_proc_node_create",1000);
  }
  lVar5 = proc_create("border_suppression",0x1b6,0,&edge_reject_switch_fops);
  if (lVar5 == 0) {
    printk(&DAT_00108917,"tran_proc_node_create",0x3ee);
  }
  lVar5 = proc_create("game_state",0x1b6,0,&tp_game_state_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp game state node fail\n";
    uVar3 = 0x3f4;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp game state node success\n";
    uVar3 = 0x3f6;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  lVar5 = proc_create("tp_transient_report_rate_switch",0x1b6,0,&tp_transient_report_rate_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp_transient_report_rate_switch node fail\n";
    uVar3 = 0x3fb;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp_transient_report_rate_switch node success\n";
    uVar3 = 0x3fd;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  lVar5 = proc_create("tp_report_rate_switch",0x1b6,0,&tp_report_rate_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp_report_rate_switch node fail\n";
    uVar3 = 0x402;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp_report_rate_switch node success\n";
    uVar3 = 0x404;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  lVar5 = proc_create("game_mode",0x1b6,0,&tp_game_mode_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp game_mode node fail\n";
    uVar3 = 0x409;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp game_mode node success\n";
    uVar3 = 0x40b;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  lVar5 = proc_create("custom_mistouch",0x1b6,0,&custom_mistouch_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp custom_mistouch node fail\n";
    uVar3 = 0x411;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp custom_mistouch node success\n";
    uVar3 = 0x413;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  lVar5 = proc_create("tran_edge_level",0x1b6,0,&tran_edge_level_fops);
  if (lVar5 == 0) {
    pcVar1 = "\x013[tran_touch-ERROR]%s %d:Create tp tran_edge_level node fail\n";
    uVar3 = 0x419;
  }
  else {
    pcVar1 = "[tran_touch-INFO]%s %d:Create tp tran_edge_level node success\n";
    uVar3 = 0x41b;
  }
  printk(pcVar1,"tran_proc_node_create",uVar3);
  printk("[tran_touch]----------%s: Exit(%d)----------\n","tran_proc_node_create",0x41e);
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","tran_sys_node_create",0x424);
  uVar3 = 0x425;
  pcVar1 = "[tran_touch]----------%s: Exit(%d)----------\n";
  pcVar2 = "tran_sys_node_create";
LAB_00103038:
  printk(pcVar1,pcVar2,uVar3);
  return;
}

