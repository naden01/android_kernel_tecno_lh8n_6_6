// gesture_status_read  entry=00102178

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong gesture_status_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  code *pcVar1;
  int iVar2;
  char *pcVar3;
  undefined8 *in_x18;
  char *param0;
  ulong uVar4;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  pcVar3 = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
  if (pcVar3 == (char *)0x0) {
    uVar4 = 0xfffffffffffffff4;
  }
  else {
    lVar5 = 0;
    param0 = pcVar3;
    do {
      iVar2 = sprintf(param0,"%c%c : %d\n",(&gesture_maps)[lVar5],(&DAT_00106b61)[lVar5],
                      (uint)(byte)(&DAT_00106b63)[lVar5]);
      lVar5 = lVar5 + 0xc;
      param0 = param0 + iVar2;
    } while (lVar5 != 0xcc);
    uVar4 = (ulong)((int)param0 - (int)pcVar3);
    if (*param_4 < (long)uVar4) {
      if (uVar4 >> 0x1f != 0) {
                    /* WARNING: Does not return */
        pcVar1 = (code *)SoftwareBreakpoint(0x800,0x1022a0);
        (*pcVar1)();
      }
      __check_object_size(pcVar3,uVar4,1);
      iVar2 = _copy_to_user(param_2,pcVar3,uVar4);
      *param_4 = *param_4 + uVar4;
      kfree(pcVar3);
      if (iVar2 != 0) {
        uVar4 = (ulong)iVar2;
      }
    }
    else {
      kfree(pcVar3);
      uVar4 = 0;
    }
  }
  return uVar4;
}

