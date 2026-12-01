// tiktap_init  entry=0010ce88

undefined8 tiktap_init(long param_1)

{
  long *plVar1;
  long lVar2;
  ulong *puVar3;
  long lVar4;
  long lVar5;
  char cVar6;
  bool bVar7;
  long lVar8;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (tiktap_init_tiktap_init == '\x01') {
    lVar8 = tiktap_init_tiktap_start_buf;
  }
  else {
    tiktap_init_tiktap_config_proc = 0;
    tiktap_init_tiktap_config_proc = proc_create("tiktap_buf",0x1b6,0,&tiktap_proc_ops);
    if (tiktap_init_tiktap_config_proc == 0) {
      printk(&DAT_00118a4e,"haptic_nv",0xc15,"tiktap_init","tiktap_buf");
      return 0xffffffff;
    }
    printk(&DAT_00118025,"haptic_nv",0xc18,"tiktap_init","tiktap_buf");
    tiktap_init_tiktap_start_buf = __get_free_pages(0xcc0,2);
    if (tiktap_init_tiktap_start_buf == 0) {
      printk(&DAT_0011786b,"haptic_nv",0xc1d,"tiktap_init");
      return 0xfffffff4;
    }
    puVar3 = (ulong *)((((tiktap_init_tiktap_start_buf << 8) >> 8) + 0x8000000000U >> 6 &
                       0x3ffffffffffffc0) - 0x100200000);
    Hint_Prefetch(puVar3,2,0,1);
    do {
      cVar6 = '\x01';
      bVar7 = (bool)ExclusiveMonitorPass(puVar3,0x10);
      if (bVar7) {
        *puVar3 = *puVar3 | 0x1000;
        cVar6 = ExclusiveMonitorsStatus();
      }
      lVar8 = tiktap_init_tiktap_start_buf;
    } while (cVar6 != '\0');
    plVar1 = (long *)(tiktap_init_tiktap_start_buf + 0x404);
    lVar4 = tiktap_init_tiktap_start_buf + 0x1400;
    lVar5 = tiktap_init_tiktap_start_buf + 0x1800;
    lVar2 = tiktap_init_tiktap_start_buf + 0x1000;
    *(long *)(tiktap_init_tiktap_start_buf + 4) = tiktap_init_tiktap_start_buf + 0x400;
    *(long *)(lVar8 + 0x1004) = lVar4;
    *(long *)(lVar8 + 0x1404) = lVar5;
    *(long *)(lVar8 + 0xc04) = lVar2;
    *plVar1 = lVar8 + 0x800;
    *(long *)(lVar8 + 0x804) = lVar8 + 0xc00;
    *(long *)(lVar8 + 0x1804) = lVar8 + 0x1c00;
    *(long *)(lVar8 + 0x2004) = lVar8 + 0x2400;
    *(long *)(lVar8 + 0x1c04) = lVar8 + 0x2000;
    *(long *)(lVar8 + 0x2804) = lVar8 + 0x2c00;
    *(long *)(lVar8 + 0x2404) = lVar8 + 0x2800;
    *(long *)(lVar8 + 0x2c04) = lVar8 + 0x3000;
    *(long *)(lVar8 + 0x3004) = lVar8 + 0x3400;
    *(long *)(lVar8 + 0x3404) = lVar8 + 0x3800;
    *(long *)(lVar8 + 0x3804) = lVar8 + 0x3c00;
    *(long *)(lVar8 + 0x3c04) = lVar8;
    *(undefined1 *)(lVar8 + 1) = 0;
    *(undefined1 *)(lVar8 + 0x401) = 1;
    *(undefined1 *)(lVar8 + 0x801) = 2;
    *(undefined1 *)(lVar8 + 0xc01) = 3;
    *(undefined1 *)(lVar8 + 0x1001) = 4;
    *(undefined1 *)(lVar8 + 0x1401) = 5;
    *(undefined1 *)(lVar8 + 0x1801) = 6;
    *(undefined1 *)(lVar8 + 0x1c01) = 7;
    *(undefined1 *)(lVar8 + 0x2001) = 8;
    *(undefined1 *)(lVar8 + 0x2401) = 9;
    *(undefined1 *)(lVar8 + 0x2801) = 10;
    *(undefined1 *)(lVar8 + 0x2c01) = 0xb;
    *(undefined1 *)(lVar8 + 0x3001) = 0xc;
    *(undefined1 *)(lVar8 + 0x3401) = 0xd;
    *(undefined1 *)(lVar8 + 0x3801) = 0xe;
    *(undefined1 *)(lVar8 + 0x3c01) = 0xf;
  }
  lVar2 = tiktap_init_tiktap_config_proc;
  tiktap_init_tiktap_init = 1;
  *(long *)(param_1 + 0x2b8) = lVar8;
  *(undefined8 *)(param_1 + 0x280) = 0xfffffffe0;
  *(undefined1 *)(param_1 + 0x27a) = 1;
  *(undefined1 *)(param_1 + 0x278) = 0;
  *(long *)(param_1 + 0x2b0) = lVar2;
  *(long *)(param_1 + 0x288) = param_1 + 0x288;
  *(long *)(param_1 + 0x290) = param_1 + 0x288;
  *(code **)(param_1 + 0x298) = tiktap_work_routine_cfi_jt;
  return 0;
}

