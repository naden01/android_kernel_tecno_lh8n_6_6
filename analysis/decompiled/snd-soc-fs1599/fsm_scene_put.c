// fsm_scene_put  entry=00105fd0

undefined8 fsm_scene_put(undefined8 param_1,long param_2)

{
  undefined4 uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = *(undefined4 *)(param_2 + 0x48);
  printk(&DAT_001095b0,"fsm_scene_put",uVar1);
  fsm_set_scene(uVar1);
  return 0;
}

