// set_bf_val  entry=00102908

ushort set_bf_val(ushort *param_1,uint param_2,int param_3)

{
  ushort uVar1;
  uint uVar2;
  
  if (param_1 == (ushort *)0x0) {
    return 0xffff;
  }
  uVar1 = *param_1;
  uVar2 = (param_2 & 0xffff) >> 8 & 0xf;
  *param_1 = uVar1 & ((ushort)(~(-1 << (ulong)((param_2 >> 0xc & 0xf) + 1)) << (ulong)uVar2) ^
                     0xffff) | (ushort)(param_3 << (ulong)uVar2);
  return uVar1;
}

