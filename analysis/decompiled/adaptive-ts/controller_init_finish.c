// controller_init_finish  entry=00100558

void controller_init_finish(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DAT_00106745 = 1;
  complete(&DAT_00106870);
  printk("[tran_touch-INFO]%s %d:controller load finish\n","controller_init_finish",0x1c2);
  return;
}

