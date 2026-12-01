// sif_proc_deinit  entry=0010f0cc

void sif_proc_deinit(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 != 0) && (*(long *)(param_1 + 0x3f8) != 0)) {
    remove_proc_entry("fp_id",0);
    *(undefined8 *)(param_1 + 0x3f8) = 0;
  }
  return;
}

