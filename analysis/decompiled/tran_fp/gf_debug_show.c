// gf_debug_show  entry=0010a3e8

long gf_debug_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = sprintf(param_3,"vendor id 0x%x\n",(uint)g_fp_vendor_id);
  return (long)iVar1;
}

