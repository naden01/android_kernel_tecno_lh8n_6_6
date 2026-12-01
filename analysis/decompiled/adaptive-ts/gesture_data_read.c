// gesture_data_read  entry=00102438

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long gesture_data_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  uint uVar1;
  code *pcVar2;
  int iVar3;
  char *__s;
  long lVar4;
  undefined8 *in_x18;
  long lVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __s = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
  if (__s == (char *)0x0) {
    kfree();
    lVar5 = -0xc;
  }
  else {
    uVar1 = 0x66;
    if (DAT_001065aa != 0xcc) {
      uVar1 = (uint)DAT_001065aa;
    }
    iVar3 = sprintf(__s,"%c\n",(ulong)uVar1);
    lVar5 = (long)iVar3;
    if (*param_4 < lVar5) {
      if (iVar3 < 0) {
                    /* WARNING: Does not return */
        pcVar2 = (code *)SoftwareBreakpoint(0x800,0x102554);
        (*pcVar2)();
      }
      __check_object_size(__s,lVar5,1);
      iVar3 = _copy_to_user(param_2,__s,lVar5);
      lVar4 = *param_4;
      *param_4 = lVar4 + lVar5;
      printk("[tran_touch-INFO]%s %d:CTP gesture ret:%d ppos:%d ges:%x char:%c\n",
             "gesture_data_read",0xbe,iVar3,lVar4 + lVar5,DAT_001065aa,*__s);
      kfree(__s);
      if (iVar3 != 0) {
        lVar5 = (long)iVar3;
      }
    }
    else {
      kfree(__s);
      lVar5 = 0;
    }
  }
  return lVar5;
}

