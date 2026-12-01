// cont_zc_thr_show  entry=001051dc

long cont_zc_thr_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"cont_zero_cross_thr = 0x%04X\n",
                   *(uint *)(*(long *)(param_1 + 0x98) + 0x524));
  return (long)iVar1;
}

