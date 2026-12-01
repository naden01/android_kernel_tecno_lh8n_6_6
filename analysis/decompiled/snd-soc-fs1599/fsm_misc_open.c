// fsm_misc_open  entry=00106cc4

undefined8 fsm_misc_open(undefined8 param_1,long param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  Hint_Prefetch(0x108bb0,2,0,1);
  do {
    iVar3 = g_misc_opened;
    cVar1 = '\x01';
    bVar2 = (bool)ExclusiveMonitorPass(0x108bb0,0x10);
    if (bVar2) {
      g_misc_opened = 1;
      cVar1 = ExclusiveMonitorsStatus();
    }
  } while (cVar1 != '\0');
  DataMemoryBarrier(2,3);
  if (iVar3 == 0) {
    puVar5 = (undefined8 *)__kmalloc(0x28,0xdc0);
    if (puVar5 == (undefined8 *)0x0) {
      printk(&DAT_0010903a,"fsm_misc_open");
      uVar4 = 0xffffffea;
    }
    else {
      uVar4 = 0;
      *(undefined1 *)(puVar5 + 4) = 0;
      puVar5[2] = 0;
      puVar5[3] = 0;
      *puVar5 = 0;
      puVar5[1] = 0;
      *(undefined8 **)(param_2 + 0xd8) = puVar5;
    }
  }
  else {
    uVar4 = 0xfffffff0;
  }
  return uVar4;
}

