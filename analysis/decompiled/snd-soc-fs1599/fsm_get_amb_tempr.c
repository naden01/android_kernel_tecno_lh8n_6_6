// fsm_get_amb_tempr  entry=00108450

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_get_amb_tempr(int *param_1)

{
  undefined8 uVar1;
  long *plVar2;
  int iVar3;
  undefined8 *in_x18;
  int iVar4;
  code *pcVar5;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_40 = 0;
  if (param_1 == (int *)0x0) {
    uVar1 = 0xffffffea;
  }
  else {
    plVar2 = (long *)power_supply_get_by_name("battery");
    if (((plVar2 == (long *)0x0) || (*plVar2 == 0)) ||
       (pcVar5 = *(code **)(*plVar2 + 0x30), pcVar5 == (code *)0x0)) {
      iVar3 = 0xe5e;
      iVar4 = 0x19;
    }
    else {
      __cfi_slowpath(0x91799682a6098204,pcVar5);
      (*pcVar5)(plVar2,0x33,&local_40);
      pcVar5 = *(code **)(*plVar2 + 0x30);
      iVar3 = -5;
      if (0 < (int)local_40) {
        iVar3 = 5;
      }
      iVar4 = (iVar3 + (int)local_40) / 10;
      __cfi_slowpath(0x91799682a6098204,pcVar5);
      (*pcVar5)(plVar2,0xc,&local_40);
      iVar3 = -500;
      if (0 < (int)local_40) {
        iVar3 = 500;
      }
      iVar3 = (iVar3 + (int)local_40) / 1000;
    }
    printk(&DAT_00109107,"fsm_get_amb_tempr",iVar3,iVar4);
    uVar1 = 0;
    *param_1 = iVar4;
    param_1[1] = iVar3;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}

