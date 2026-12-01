// ram_num_show  entry=00111af4

long ram_num_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x98);
  get_ram_num(lVar2 + -0xb0);
  iVar1 = snprintf(param_3,0x1000,"ram_num = %d\n",(uint)*(byte *)(lVar2 + 0x2c8));
  return (long)iVar1;
}

