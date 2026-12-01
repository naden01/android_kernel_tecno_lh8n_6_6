// custom_mistouch_read  entry=00103674

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long custom_mistouch_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  code *pcVar1;
  int iVar2;
  char *param0;
  long lVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (custom_mistouch_read_finished == '\x01') {
    printk("[tran_touch-INFO]%s %d:read END\n","custom_mistouch_read",0x1e3);
    lVar4 = 0;
    custom_mistouch_read_finished = 0;
  }
  else {
    custom_mistouch_read_finished = 1;
    param0 = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
    if (param0 == (char *)0x0) {
      lVar4 = -0xc;
    }
    else {
      iVar2 = sprintf(param0,
                      "First region(0x%x%x 0x%x%x) (0x%x%x 0x%x%x)\nSecond region(0x%x%x 0x%x%x) (0x%x%x 0x%x%x)\nThird region(0x%x%x 0x%x%x) (0x%x%x 0x%x%x)\nfour region(0x%x%x 0x%x%x) (0x%x%x 0x%x%x)\nfive region(0x%x%x 0x%x%x) (0x%x%x 0x%x%x)\n"
                      ,DAT_00106758,DAT_0010675c,DAT_00106760,DAT_00106764,DAT_00106768,DAT_0010676c
                      ,DAT_00106770,DAT_00106774,DAT_00106778,DAT_0010677c,DAT_00106780,DAT_00106784
                      ,DAT_00106788,DAT_0010678c,DAT_00106790,DAT_00106794,DAT_00106798,DAT_0010679c
                      ,DAT_001067a0,DAT_001067a4,DAT_001067a8,DAT_001067ac,DAT_001067b0,DAT_001067b4
                      ,DAT_001067b8,DAT_001067bc,DAT_001067c0,DAT_001067c4,DAT_001067c8,
                      _DAT_001067cc,DAT_001067d0,DAT_001067d4,DAT_001067d8,DAT_001067dc,DAT_001067e0
                      ,DAT_001067e4,DAT_001067e8,DAT_001067ec,DAT_001067f0,DAT_001067f4);
      lVar4 = (long)iVar2;
      if (*param_4 < lVar4) {
        if (iVar2 < 0) {
                    /* WARNING: Does not return */
          pcVar1 = (code *)SoftwareBreakpoint(0x800,0x1038fc);
          (*pcVar1)();
        }
        __check_object_size(param0,lVar4,1);
        lVar3 = _copy_to_user_145(param_2,param0,lVar4);
        if (lVar3 == 0) {
          *param_4 = *param_4 + lVar4;
          kfree(param0);
          printk("[tran_touch-INFO]%s %d:--\n","custom_mistouch_read",0x225);
        }
        else {
          kfree(param0);
        }
      }
      else {
        kfree(param0);
        lVar4 = 0;
      }
    }
  }
  return lVar4;
}

