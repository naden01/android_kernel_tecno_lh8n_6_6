// silfp_proc_create_node  entry=0010f158

undefined8 silfp_proc_create_node(long param_1)

{
  long lVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x3f8) == 0) {
    lVar1 = proc_create("fp_id",0x1b6,0,&silfp_proc_fops);
    *(long *)(param_1 + 0x3f8) = lVar1;
    if (lVar1 == 0) {
      printk(&DAT_00115068,"silfp_proc_create_node",400,"fp_id");
      return 0xfffffff4;
    }
  }
  return 0;
}

