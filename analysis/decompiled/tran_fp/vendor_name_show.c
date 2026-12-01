// vendor_name_show  entry=00101484

long vendor_name_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&vendor_name_lock);
  iVar1 = sprintf(param_3,"%s\n",g_tran_fp_datap + 0xf8);
  mutex_unlock(&vendor_name_lock);
  return (long)iVar1;
}

