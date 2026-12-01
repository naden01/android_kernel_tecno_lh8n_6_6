// haptic_playback  entry=0010ee08

undefined8 haptic_playback(long param_1,undefined8 param_2,int param_3)

{
  char cVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar4 = *(long *)(param_1 + 0x2d8);
  printk(&DAT_001176ab,"haptic_nv",0xe00,"haptic_playback",param_3,*(undefined4 *)(lVar4 + 0x40),
         *(undefined1 *)(lVar4 + 0xc));
  if (*(char *)(lVar4 + 2) != '\0') {
    return 0xffffffde;
  }
  if (*(int *)(lVar4 + 0x40) < 0) {
    printk(&DAT_001176f5,"haptic_nv",0xe06,"haptic_playback");
    return 0xffffffde;
  }
  *(uint *)(lVar4 + 0x30) = (uint)(0 < param_3);
  hrtimer_cancel(lVar4 + 0x2f8);
  cVar1 = *(char *)(lVar4 + 0xc);
  if (cVar1 == '\x01') {
    puVar2 = &DAT_00119f22;
    uVar3 = 0xe13;
  }
  else {
    if (cVar1 == '\x04') {
      printk(&DAT_0011a345,"haptic_nv",0xe16,"haptic_playback");
      uVar3 = *(undefined8 *)(lVar4 + 0x898);
      lVar4 = lVar4 + 0x478;
      goto LAB_0010ef4c;
    }
    if (cVar1 != '\x02') {
      return 0;
    }
    puVar2 = &DAT_0011903b;
    uVar3 = 0xe10;
  }
  printk(puVar2,"haptic_nv",uVar3,"haptic_playback");
  uVar3 = *(undefined8 *)(lVar4 + 0x898);
  lVar4 = lVar4 + 0x778;
LAB_0010ef4c:
  queue_work_on(0x20,uVar3,lVar4);
  return 0;
}

