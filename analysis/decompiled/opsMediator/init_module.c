// init_module  entry=001004f0

undefined8 init_module(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[OPS_MEDIATOR]%s %d:tran interface module init\n","tran_module_init",0x7b);
  return 0;
}

