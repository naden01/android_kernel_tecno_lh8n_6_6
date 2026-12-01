// cf_proc_deinit  entry=0010bed8

undefined8 cf_proc_deinit(long param_1)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x390) != 0) {
    proc_remove();
  }
  return 0;
}

