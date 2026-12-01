// tran_netlink_destroy  entry=00108c7c

undefined8 tran_netlink_destroy(long param_1)

{
  undefined8 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(long *)(param_1 + 0x1b0) == 0) {
    printk(&DAT_00114d01,"tran_netlink_destroy",0x4d3);
    uVar1 = 0xffffffff;
  }
  else {
    netlink_kernel_release();
    uVar1 = 0;
    *(undefined8 *)(param_1 + 0x1b0) = 0;
  }
  return uVar1;
}

