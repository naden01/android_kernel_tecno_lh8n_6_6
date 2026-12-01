// cont_drv_time_show  entry=0010a6f8

long cont_drv_time_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"cont_drv1_time = 0x%02X, cont_drv2_time = 0x%02X\n",
                   *(uint *)(*(long *)(param_1 + 0x98) + 0x62c),
                   *(uint *)(*(long *)(param_1 + 0x98) + 0x630));
  return (long)iVar1;
}

