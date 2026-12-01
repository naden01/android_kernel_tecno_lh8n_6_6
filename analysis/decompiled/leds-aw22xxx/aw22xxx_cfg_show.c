// aw22xxx_cfg_show  entry=0010155c

long aw22xxx_cfg_show(long param_1,undefined8 param_2,long param_3)

{
  code *pcVar1;
  int iVar2;
  ulong uVar3;
  undefined8 *in_x18;
  long lVar4;
  char *param4;
  long lVar5;
  long lVar6;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar6 = *(long *)(param_1 + 0x98);
  lVar4 = 0;
  lVar5 = 0;
  param4 = aw22xxx_cfg_name;
  do {
    iVar2 = snprintf((char *)(param_3 + lVar5),0x1000 - lVar5,"cfg[%x] = %s\n",(uint)lVar4,param4);
    lVar4 = lVar4 + 1;
    lVar5 = lVar5 + iVar2;
    param4 = param4 + 0x40;
  } while (lVar4 != 0x25);
  uVar3 = (ulong)*(byte *)(lVar6 + 0x2f6);
  if (0x25 < uVar3) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x101620);
    (*pcVar1)();
  }
  iVar2 = snprintf((char *)(param_3 + lVar5),0x1000 - lVar5,"current cfg = %s\n",
                   aw22xxx_cfg_name + uVar3 * 0x40);
  return lVar5 + iVar2;
}

