// cleanup_module  entry=00105624

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  platform_driver_unregister(&tran_battery_driver);
  remove_proc_entry("limit_current",tran_proc_limit_current_file);
  proc_remove(tran_proc_limit_current_file);
  return;
}

