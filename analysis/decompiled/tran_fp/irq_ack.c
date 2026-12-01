// irq_ack  entry=0010cc5c

undefined8 irq_ack(void)

{
  undefined8 in_x3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00118639,"irq_ack",0xa3);
  return in_x3;
}

