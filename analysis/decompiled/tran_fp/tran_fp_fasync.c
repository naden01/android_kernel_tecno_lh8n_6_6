// tran_fp_fasync  entry=001062e8

void tran_fp_fasync(undefined4 param_1,undefined8 param_2,undefined4 param_3)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = g_tran_fp_datap;
  printk(&DAT_00118f3a,"tran_fp_fasync",0x707,param_3);
  fasync_helper(param_1,param_2,param_3,lVar1 + 0x460);
  return;
}

