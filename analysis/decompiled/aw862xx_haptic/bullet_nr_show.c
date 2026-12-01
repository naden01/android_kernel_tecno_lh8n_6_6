// bullet_nr_show  entry=001114a0

long bullet_nr_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"0x%02X\n",*(uint *)(*(long *)(param_1 + 0x98) + -0x3c));
  return (long)iVar1;
}

