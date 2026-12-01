// ic_name_store  entry=00101420

undefined8 ic_name_store(void)

{
  undefined8 in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&ic_name_lock);
  printk(&DAT_00115122,"ic_name_store",0x749,"ic_name_store");
  mutex_unlock(&ic_name_lock);
  return in_x3;
}

