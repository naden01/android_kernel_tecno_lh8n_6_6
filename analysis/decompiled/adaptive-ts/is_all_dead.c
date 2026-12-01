// is_all_dead  entry=0010188c

bool is_all_dead(long param_1,uint param_2)

{
  ulong uVar1;
  long lVar2;
  ulong uVar3;
  byte *pbVar4;
  byte bVar5;
  byte bVar6;
  ulong uVar7;
  
  if ((int)param_2 < 1) {
    return true;
  }
  uVar1 = (ulong)param_2;
  if (param_2 == 1) {
    uVar3 = 0;
    bVar6 = 0;
  }
  else {
    uVar3 = uVar1 & 0xfffffffe;
    bVar5 = 0;
    bVar6 = 0;
    pbVar4 = (byte *)(param_1 + 1);
    uVar7 = uVar3;
    do {
      uVar7 = uVar7 - 2;
      bVar5 = pbVar4[-1] | bVar5;
      bVar6 = *pbVar4 | bVar6;
      pbVar4 = pbVar4 + 2;
    } while (uVar7 != 0);
    bVar6 = bVar6 | bVar5;
    if (uVar3 == uVar1) goto LAB_0010190c;
  }
  lVar2 = uVar1 - uVar3;
  pbVar4 = (byte *)(param_1 + uVar3);
  do {
    lVar2 = lVar2 + -1;
    bVar6 = *pbVar4 | bVar6;
    pbVar4 = pbVar4 + 1;
  } while (lVar2 != 0);
LAB_0010190c:
  return bVar6 == 0;
}

