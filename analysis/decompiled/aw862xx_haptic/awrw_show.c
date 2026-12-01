// awrw_show  entry=001116b8

long awrw_show(long param_1,undefined8 param_2,long param_3)

{
  int iVar1;
  long lVar2;
  undefined8 *in_x18;
  long lVar3;
  ulong uVar4;
  byte *pbVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x98);
  uVar4 = (ulong)*(byte *)(lVar2 + 0x2e1);
  if (uVar4 == 0) {
    printk(&DAT_001185d1,"haptic_nv",0x876,"awrw_show");
  }
  else if (*(char *)(lVar2 + 0x2e0) == '\x01') {
    lVar3 = 0;
    pbVar5 = (byte *)(lVar2 + 0x2e3);
    do {
      iVar1 = snprintf((char *)(param_3 + lVar3),0x1000 - lVar3,"0x%02X,",(uint)*pbVar5);
      uVar4 = uVar4 - 1;
      lVar3 = lVar3 + iVar1;
      pbVar5 = pbVar5 + 1;
    } while (uVar4 != 0);
    iVar1 = snprintf((char *)(param_3 + lVar3 + -1),0x1000 - lVar3,"\n");
    return lVar3 + iVar1;
  }
  return 0;
}

