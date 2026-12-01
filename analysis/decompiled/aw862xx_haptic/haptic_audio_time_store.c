// haptic_audio_time_store  entry=00111404

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 haptic_audio_time_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  int local_30 [2];
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  lVar2 = *(long *)(param_1 + 0x98);
  local_30[0] = 0;
  local_30[1] = 0;
  iVar1 = sscanf(param_3,"%d %d",local_30,(int *)((ulong)local_30 | 4));
  if (iVar1 == 2) {
    *(int *)(lVar2 + 0x700) = local_30[0];
    *(int *)(lVar2 + 0x704) = local_30[1];
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

