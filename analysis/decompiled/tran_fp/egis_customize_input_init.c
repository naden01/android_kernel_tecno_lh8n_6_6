// egis_customize_input_init  entry=0010fc8c

undefined8 egis_customize_input_init(long param_1)

{
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) | 0x10000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) | 0x200000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x48) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x48) | 0x4000000000000000;
  return 0;
}

