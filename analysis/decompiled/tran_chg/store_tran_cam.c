// store_tran_cam  entry=00102934

undefined8 store_tran_cam(void)

{
  undefined8 in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (1 < TRAN_THERMAL_LOG) {
    printk(&DAT_0010531f);
  }
  return in_x3;
}

