// fsm_volume_put  entry=00106064

undefined8 fsm_volume_put(undefined8 param_1,long param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(undefined4 *)(param_2 + 0x48);
  printk(&DAT_00109f01,"fsm_volume_put",uVar1);
  fsm_set_volume(uVar1);
  return 0;
}

