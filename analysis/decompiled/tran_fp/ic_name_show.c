// ic_name_show  entry=001013b8

long ic_name_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&ic_name_lock);
  iVar1 = sprintf(param_3,"%s\n",g_tran_fp_datap + 0x118);
  mutex_unlock(&ic_name_lock);
  return (long)iVar1;
}

