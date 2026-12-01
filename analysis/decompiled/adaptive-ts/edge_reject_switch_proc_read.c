// edge_reject_switch_proc_read  entry=0010494c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long edge_reject_switch_proc_read
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  code *pcVar1;
  int iVar2;
  char *__s;
  long lVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk("[tran_touch-INFO]%s %d:++\n","edge_reject_switch_proc_read",0x36c);
  if (edge_reject_switch_proc_read_finished == '\x01') {
    printk("[tran_touch-INFO]%s %d:read END\n","edge_reject_switch_proc_read",0x373);
    lVar4 = 0;
    edge_reject_switch_proc_read_finished = 0;
  }
  else {
    edge_reject_switch_proc_read_finished = 1;
    __s = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
    if (__s == (char *)0x0) {
      lVar4 = -0xc;
    }
    else {
      iVar2 = sprintf(__s,"%d\n",(ulong)g_tran_ts);
      lVar4 = (long)iVar2;
      if (*param_4 < lVar4) {
        if (iVar2 < 0) {
                    /* WARNING: Does not return */
          pcVar1 = (code *)SoftwareBreakpoint(0x800,0x104a98);
          (*pcVar1)();
        }
        __check_object_size(__s,lVar4,1);
        lVar3 = _copy_to_user_145(param_2,__s,lVar4);
        if (lVar3 == 0) {
          *param_4 = *param_4 + lVar4;
          kfree(__s);
          printk("[tran_touch-INFO]%s %d:--\n","edge_reject_switch_proc_read",0x38c);
        }
        else {
          kfree(__s);
        }
      }
      else {
        kfree(__s);
        lVar4 = 0;
      }
    }
  }
  return lVar4;
}

