// tp_game_state_read  entry=001046ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tp_game_state_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  code *pcVar1;
  int iVar2;
  char *__s;
  long lVar3;
  undefined8 *in_x18;
  ulong uVar4;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar4 = (ulong)DAT_001067fc;
  __s = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
  if (__s == (char *)0x0) {
    lVar5 = -0xc;
  }
  else {
    iVar2 = sprintf(__s,"%d\n",uVar4);
    lVar5 = (long)iVar2;
    if (*param_4 < lVar5) {
      if (iVar2 < 0) {
                    /* WARNING: Does not return */
        pcVar1 = (code *)SoftwareBreakpoint(0x800,0x1047bc);
        (*pcVar1)();
      }
      __check_object_size(__s,lVar5,1);
      lVar3 = _copy_to_user_145(param_2,__s,lVar5);
      if (lVar3 == 0) {
        *param_4 = *param_4 + lVar5;
      }
    }
    else {
      lVar5 = 0;
    }
    kfree(__s);
  }
  return lVar5;
}

