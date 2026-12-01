// _copy_to_user.145  entry=001034f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong _copy_to_user_145(ulong param_1,undefined8 param_2,ulong param_3)

{
  undefined8 *puVar1;
  ulong uVar2;
  ulong uVar3;
  bool bVar4;
  ulong uVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  puVar1 = (undefined8 *)sp_el0;
  uVar2 = (long)(param_1 << 8) >> 8;
  if (((*(byte *)((long)puVar1 + 0x46) >> 5 & 1) != 0) ||
     (uVar5 = param_1, ((uint)*puVar1 >> 0x1a & 1) != 0)) {
    uVar5 = param_1 & uVar2;
  }
  bVar4 = CARRY8(uVar5,param_3);
  uVar5 = uVar5 + param_3;
  uVar3 = 0;
  if (!bVar4 || uVar5 == 0) {
    uVar3 = puVar1[1];
  }
  if (bVar4) {
    uVar5 = 0xffffffffffffffff;
  }
  if (!CARRY8(uVar5,~uVar3) && !CARRY8(uVar5 + ~uVar3,(ulong)bVar4) || uVar5 == uVar3 + !bVar4) {
    if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
      uVar5 = daif;
      if ((uVar5 & 0x80) == 0) {
        uVar3 = daif;
        daif = uVar3 | 0x80;
      }
      uVar3 = ttbr1_el1;
      ttbr1_el1 = puVar1[2] & 0xffff000000000000 | uVar3 & 0xffffffffffff;
      InstructionSynchronizationBarrier();
      ttbr0_el1 = puVar1[2];
      InstructionSynchronizationBarrier();
      daif = uVar5;
    }
    if ((param_1 & uVar2 & (puVar1[1] ^ 0xffffffffffffffff)) != 0) {
      param_1 = 0;
    }
    param_3 = __arch_copy_to_user(param_1);
    if (((uint)_cpu_hwcaps >> 4 & 1) == 0) {
      uVar2 = daif;
      if ((uVar2 & 0x80) == 0) {
        uVar5 = daif;
        daif = uVar5 | 0x80;
      }
      uVar5 = ttbr1_el1;
      ttbr0_el1 = (uVar5 & 0xffffffffffff) - 0x1000;
      InstructionSynchronizationBarrier();
      ttbr1_el1 = uVar5 & 0xffffffffffff;
      InstructionSynchronizationBarrier();
      daif = uVar2;
    }
  }
  return param_3;
}

