// ram_vbat_comp_show  entry=00111b48

long ram_vbat_comp_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"ram_vbat_comp = %d\n",
                   (uint)*(byte *)(*(long *)(param_1 + 0x98) + -0xa3));
  return (long)iVar1;
}

