// show_CHG_CAPACITY_TEST  entry=0010313c

long show_CHG_CAPACITY_TEST(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (0 < TRAN_THERMAL_LOG) {
    printk(&DAT_00104a0f,"show_CHG_CAPACITY_TEST",monkey_flag);
  }
  iVar1 = sprintf(param_3,"%u\n",(ulong)monkey_flag);
  return (long)iVar1;
}

