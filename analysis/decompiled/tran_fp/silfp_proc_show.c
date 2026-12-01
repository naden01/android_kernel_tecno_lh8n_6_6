// silfp_proc_show  entry=0010f210

undefined8 silfp_proc_show(undefined8 param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  seq_printf(param_1,&DAT_00118e55,&vendor_name);
  return 0;
}

