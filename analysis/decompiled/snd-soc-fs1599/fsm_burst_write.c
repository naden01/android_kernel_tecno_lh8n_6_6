// fsm_burst_write  entry=00102e30

int fsm_burst_write(long param_1,undefined1 param_2)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = fsm_i2c_bulkwrite();
    if (iVar1 != 0) {
      printk(&DAT_00109161,"fsm_burst_write",*(undefined1 *)(param_1 + 0x2c9),param_2,iVar1);
    }
  }
  return iVar1;
}

