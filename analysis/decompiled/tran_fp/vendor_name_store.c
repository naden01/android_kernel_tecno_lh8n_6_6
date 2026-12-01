// vendor_name_store  entry=001014ec

undefined8 vendor_name_store(void)

{
  undefined8 in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&vendor_name_lock);
  printk(&DAT_00115122,"vendor_name_store",0x738,"vendor_name_store");
  mutex_unlock(&vendor_name_lock);
  return in_x3;
}

