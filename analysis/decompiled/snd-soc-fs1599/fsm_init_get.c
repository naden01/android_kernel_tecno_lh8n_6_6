// fsm_init_get  entry=00105edc

undefined8 fsm_init_get(undefined8 param_1,long param_2)

{
  bool bVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  bVar1 = DAT_00108c30 != 0;
  printk(&DAT_00109f13,"fsm_init_get",(ulong)bVar1);
  *(ulong *)(param_2 + 0x48) = (ulong)bVar1;
  return 0;
}

