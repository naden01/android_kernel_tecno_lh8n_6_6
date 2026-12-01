// cdfinger_interrupt_handler  entry=0010c6f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cdfinger_interrupt_handler(undefined8 param_1,long param_2)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(int *)(param_2 + 0x46c) == 1) {
    mod_timer(param_2 + 0x418,_jiffies + 0x19);
    *(undefined4 *)(param_2 + 0x468) = 1;
    __wake_up(&waiter,1,1,0);
  }
  return 1;
}

