// hvdcp20_huawei_hrtimer_init  entry=0010072c

void hvdcp20_huawei_hrtimer_init(void)

{
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  hrtimer_init(&hvdcp20_huawei_hrtimer,1,1);
  DAT_00104c70 = hvdcp20_huawei_hrtimer_func_cfi_jt;
  return;
}

