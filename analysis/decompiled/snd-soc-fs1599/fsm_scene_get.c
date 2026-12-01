// fsm_scene_get  entry=00105f60

undefined8 fsm_scene_get(undefined8 param_1,long param_2)

{
  uint uVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar1 = 0;
  if (DAT_00108bbe != 0) {
    uVar1 = 0x20 - (int)LZCOUNT((uint)(DAT_00108bbe >> 1));
  }
  printk(&DAT_0010a035,"fsm_scene_get",DAT_00108bbe,uVar1 & 0xffff);
  *(ulong *)(param_2 + 0x48) = (ulong)uVar1 & 0xffff;
  return 0;
}

