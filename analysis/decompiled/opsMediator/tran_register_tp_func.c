// tran_register_tp_func  entry=00100148

void tran_register_tp_func(undefined8 param_1,int param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_2 < 2) {
    if (param_2 == 1) {
      tran_module_intf_0_3 = param_1;
    }
    else if (param_2 == 0) {
      tran_module_intf_1_0 = param_1;
    }
    else {
      printk("[OPS_MEDIATOR]%s %d:unknown tp function type!!\n","tran_register_tp_func",0x71);
    }
  }
  return;
}

