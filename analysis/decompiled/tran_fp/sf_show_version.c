// sf_show_version  entry=0010b6b0

long sf_show_version(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,"solution:%s\n",&sf_hw_ver);
  iVar2 = sprintf(param_3 + iVar1,"ca      :%s\n",&DAT_00110a98);
  iVar3 = sprintf(param_3 + (iVar2 + iVar1),"ta      :%s\n",&DAT_00110ad8);
  iVar3 = iVar2 + iVar1 + iVar3;
  iVar1 = sprintf(param_3 + iVar3,"alg     :%s\n",&DAT_00110b18);
  iVar3 = iVar3 + iVar1;
  iVar1 = sprintf(param_3 + iVar3,"nav     :%s\n",&DAT_00110b38);
  iVar3 = iVar3 + iVar1;
  iVar1 = sprintf(param_3 + iVar3,"driver  :%s\n",&DAT_00110b58);
  iVar3 = iVar3 + iVar1;
  iVar1 = sprintf(param_3 + iVar3,"firmware:%s\n",&DAT_00110b78);
  iVar3 = iVar3 + iVar1;
  iVar1 = sprintf(param_3 + iVar3,"sensor  :%s\n",&DAT_00110b98);
  iVar3 = iVar3 + iVar1;
  iVar1 = sprintf(param_3 + iVar3,"vendor  :%s\n",&DAT_00110bb8);
  return (long)(iVar3 + iVar1);
}

