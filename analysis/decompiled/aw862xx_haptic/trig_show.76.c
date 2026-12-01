// trig_show.76  entry=0010a1cc

long trig_show_76(long param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  long lVar4;
  byte *pbVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pbVar5 = (byte *)(*(long *)(param_1 + 0x98) + 0x488);
  lVar3 = 0;
  lVar4 = 0;
  lVar1 = 3;
  if ((*(uint *)(*(long *)(param_1 + 0x98) + -0x88) & 0xfffffffe) == 2) {
    lVar1 = 1;
  }
  do {
    lVar3 = lVar3 + 1;
    iVar2 = snprintf((char *)(param_3 + lVar4),0x1000 - lVar4,"trig%d: trig_level=%d, trig_polar=%d"
                     ,(int)lVar3,(uint)pbVar5[-5],(uint)pbVar5[-4]);
    lVar4 = lVar4 + iVar2;
    iVar2 = snprintf((char *)(param_3 + lVar4),0x1000 - lVar4,"pos_enable=%d, pos_sequence=%d,",
                     (uint)pbVar5[-3],(uint)pbVar5[-1]);
    lVar4 = lVar4 + iVar2;
    iVar2 = snprintf((char *)(param_3 + lVar4),0x1000 - lVar4,
                     "neg_enable=%d, neg_sequence=%d trig_brk=%d\n",(uint)pbVar5[-2],(uint)*pbVar5,
                     (uint)pbVar5[-6]);
    lVar4 = lVar4 + iVar2;
    pbVar5 = pbVar5 + 9;
  } while (lVar1 != lVar3);
  return lVar4;
}

