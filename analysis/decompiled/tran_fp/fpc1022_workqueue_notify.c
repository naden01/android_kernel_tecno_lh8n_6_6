// fpc1022_workqueue_notify  entry=0010cbc0

void fpc1022_workqueue_notify(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  sysfs_notify(*(long *)(g_tran_fp_datap + 0x10) + 0x10,0,dev_attr_irq);
  return;
}

