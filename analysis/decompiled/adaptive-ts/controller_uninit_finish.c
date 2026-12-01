// controller_uninit_finish  entry=001005a8

void controller_uninit_finish(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  DAT_00106745 = 0;
  printk("[tran_touch-INFO]%s %d:controller remove finish\n","controller_uninit_finish",0x1c8);
  return;
}

