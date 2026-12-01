// get_bf_val  entry=0010295c

uint get_bf_val(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = (param_1 & 0xffff) >> 8 & 0xf;
  return (param_2 & ~(-1 << (ulong)((param_1 >> 0xc & 0xf) + 1)) << (ulong)uVar1 & 0xffff) >>
         (ulong)uVar1;
}

