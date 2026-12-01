// aw22xxx_imax_show  entry=001011c0

long aw22xxx_imax_show(long param_1,undefined8 param_2,char *param_3)

{
  uint param3;
  code *pcVar1;
  int iVar2;
  undefined8 *in_x18;
  long lVar3;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar2 = snprintf(param_3,0x1000,"imax[%x] = %s\n",0,aw22xxx_imax_name);
  lVar4 = (long)iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",1,s_AW22XXX_IMAX_3mA_001046e8);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",2,s_AW22XXX_IMAX_4mA_00104708);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",3,s_AW22XXX_IMAX_6mA_00104728);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",4,s_AW22XXX_IMAX_9mA_00104748);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",5,s_AW22XXX_IMAX_10mA_00104768);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",6,s_AW22XXX_IMAX_15mA_00104788);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",7,s_AW22XXX_IMAX_20mA_001047a8);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",8,s_AW22XXX_IMAX_30mA_001047c8);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",9,s_AW22XXX_IMAX_40mA_001047e8);
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",10,s_AW22XXX_IMAX_45mA_00104808)
  ;
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",0xb,s_AW22XXX_IMAX_60mA_00104828
                  );
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"imax[%x] = %s\n",0xc,s_AW22XXX_IMAX_75mA_00104848
                  );
  param3 = *(uint *)(lVar3 + 0x2ec);
  if (0xd < param3) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1013b0);
    (*pcVar1)();
  }
  lVar4 = lVar4 + iVar2;
  iVar2 = snprintf(param_3 + lVar4,0x1000 - lVar4,"current id = 0x%02x, imax = %s\n",param3,
                   aw22xxx_imax_name + (ulong)param3 * 0x20);
  return lVar4 + iVar2;
}

