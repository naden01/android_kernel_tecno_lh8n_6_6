// fpc_ic_is_exist  entry=0010ce6c

long fpc_ic_is_exist(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = scnprintf(param_3,0x1000,&DAT_0011454b,*(undefined1 *)(g_tran_fp_datap + 0x479));
  return (long)iVar1;
}

