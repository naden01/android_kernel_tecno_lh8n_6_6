// aw22xxx_fw_show  entry=001016dc

long aw22xxx_fw_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = snprintf(param_3,0x1000,"firmware name = %s\n","aw22xxx_fw.bin");
  return (long)iVar1;
}

