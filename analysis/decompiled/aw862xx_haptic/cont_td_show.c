// cont_td_show  entry=0010563c

long cont_td_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"cont_delay_time = 0x%04X\n",
                   *(uint *)(*(long *)(param_1 + 0x98) + 0x520));
  return (long)iVar1;
}

