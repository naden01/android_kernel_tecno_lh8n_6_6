// fsm_get_version  entry=00102800

void fsm_get_version(undefined1 *param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar2 = s_20220706_00109810._0_8_;
  uVar1 = s_v4_0_7_a_00108ff9._0_8_;
  *param_1 = 0;
  param_1[0x32] = 0;
  param_1[99] = 0;
  *(undefined8 *)(param_1 + 0x5b) = uVar2;
  *(undefined8 *)(param_1 + 0x6d) = uVar1;
  param_1[0x75] = 0;
  printk(&DAT_00109002,"fsm_get_version");
  return;
}

