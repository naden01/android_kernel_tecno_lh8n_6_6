// cdfinger_customize_input_init  entry=0010c460

undefined8 cdfinger_customize_input_init(long param_1)

{
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x48) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x48) | 0x4000000000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) | 0x800000000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) | 0x1000000000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) | 0x2000000000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x30) | 0x4000000000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) | 0x10000000000;
  *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) =
       *(ulong *)(*(long *)(param_1 + 0x138) + 0x38) | 0x200000000000;
  *(undefined2 *)(*(long *)(param_1 + 0x138) + 0x18) = 0x19;
  return 0;
}

