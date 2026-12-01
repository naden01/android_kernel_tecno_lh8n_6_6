// cont_drv_show  entry=001054a0

long cont_drv_show(long param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  long lVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = *(long *)(param_1 + 0x98);
  iVar1 = snprintf(param_3,0x1000,"cont drv level = 0x%02X\n",*(uint *)(lVar2 + 0x4b8));
  lVar3 = (long)iVar1;
  iVar1 = snprintf(param_3 + lVar3,0x1000 - lVar3,"cont drv level overdrive= 0x%02X\n",
                   *(uint *)(lVar2 + 0x4bc));
  return lVar3 + iVar1;
}

