// f0_save_show  entry=00112188

long f0_save_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"f0_cali_data = 0x%02X\n",
                   *(uint *)(*(long *)(param_1 + 0x98) + -0x2c));
  return (long)iVar1;
}

