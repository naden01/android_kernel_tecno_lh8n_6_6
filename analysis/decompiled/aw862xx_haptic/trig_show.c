// trig_show  entry=00104fb4

long trig_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x98);
  iVar1 = snprintf(param_3,0x1000,"trig: trig_enable=%d, trig_edge=%d\n",
                   (uint)*(byte *)(lVar2 + 0x480),(uint)*(byte *)(lVar2 + 0x481));
  lVar3 = (long)iVar1;
  iVar1 = snprintf(param_3 + lVar3,0x1000 - lVar3,
                   "trig_polar=%d, pos_sequence=%d, neg_sequence=%d\n",
                   (uint)*(byte *)(lVar2 + 0x484),(uint)*(byte *)(lVar2 + 0x487),
                   (uint)*(byte *)(lVar2 + 0x488));
  return lVar3 + iVar1;
}

