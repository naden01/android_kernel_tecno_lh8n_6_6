// cleanup_module  entry=0010052c

void cleanup_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[OPS_MEDIATOR]%s %d:tran interface module exit\n","tran_module_exit",0x80);
  return;
}

