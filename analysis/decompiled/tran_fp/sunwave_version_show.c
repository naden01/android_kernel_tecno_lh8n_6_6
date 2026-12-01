// sunwave_version_show  entry=0010b62c

long sunwave_version_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,"%s\n",&DAT_00110b58);
  return (long)iVar1;
}

