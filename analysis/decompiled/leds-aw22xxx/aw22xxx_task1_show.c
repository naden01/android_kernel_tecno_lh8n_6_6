// aw22xxx_task1_show  entry=00100e44

long aw22xxx_task1_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"task1 = 0x%02x\n",
                   (uint)*(byte *)(*(long *)(param_1 + 0x98) + 0x2f5));
  return (long)iVar1;
}

