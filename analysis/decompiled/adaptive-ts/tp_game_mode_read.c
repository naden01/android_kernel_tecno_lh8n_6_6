// tp_game_mode_read  entry=00103d18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tp_game_mode_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  int iVar1;
  char *param0;
  long lVar2;
  uint param3;
  undefined8 *in_x18;
  code *pcVar3;
  long lVar4;
  undefined8 unaff_x30;
  byte local_3c [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar4 = DAT_001069c0;
  local_38 = ___stack_chk_guard;
  local_3c[0] = 0;
  if (tp_game_mode_read_finished == '\x01') {
    printk("[tran_touch-INFO]%s %d:read END\n","tp_game_mode_read",0x122);
    lVar4 = 0;
    tp_game_mode_read_finished = 0;
  }
  else {
    tp_game_mode_read_finished = 1;
    param0 = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
    if (param0 == (char *)0x0) {
      lVar4 = -0xc;
    }
    else {
      pcVar3 = *(code **)(*(long *)(lVar4 + 0x30) + 0x58);
      if (pcVar3 == (code *)0x0) {
        param3 = 0;
      }
      else {
        __cfi_slowpath(0x913123bfd37872b,pcVar3);
        (*pcVar3)(local_3c);
        param3 = (uint)local_3c[0];
      }
      iVar1 = sprintf(param0,"Gear position:%d\nLock point distance:%d\n",(uint)DAT_001067ff,param3)
      ;
      lVar4 = (long)iVar1;
      if (*param_4 < lVar4) {
        if (iVar1 < 0) {
                    /* WARNING: Does not return */
          pcVar3 = (code *)SoftwareBreakpoint(0x800,0x103ebc);
          (*pcVar3)();
        }
        __check_object_size(param0,lVar4,1);
        lVar2 = _copy_to_user_145(param_2,param0,lVar4);
        if (lVar2 == 0) {
          *param_4 = *param_4 + lVar4;
          kfree(param0);
          printk("[tran_touch-INFO]%s %d:--\n","tp_game_mode_read",0x13d);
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
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar4;
}

