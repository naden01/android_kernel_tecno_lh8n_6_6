// fsm_get_dev_info  entry=00107100

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_get_dev_info(long param_1)

{
  code *pcVar1;
  uint uVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined **ppuVar5;
  undefined8 unaff_x30;
  uint local_a8;
  uint uStack_a4;
  uint local_a0;
  uint uStack_9c;
  uint local_98 [12];
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_98[8] = 0;
  local_98[9] = 0;
  local_98[10] = 0;
  local_98[0xb] = 0;
  local_98[4] = 0;
  local_98[5] = 0;
  local_98[6] = 0;
  local_98[7] = 0;
  local_98[0] = 0;
  local_98[1] = 0;
  local_98[2] = 0;
  local_98[3] = 0;
  local_a8 = 0;
  uStack_a4 = 0;
  local_a0 = 0;
  uStack_9c = 0;
  if ((param_1 == 0) || (DAT_00108c30 == 0)) {
    printk(&DAT_001094e3,"fsm_get_dev_info");
    uVar4 = 0xffffffea;
  }
  else {
    local_98[0xb] = 0;
    local_98[9] = 0;
    local_98[10] = 0;
    local_98[7] = 0;
    local_98[8] = 0;
    local_98[5] = 0;
    local_98[6] = 0;
    local_98[3] = 0;
    local_98[4] = 0;
    local_98[1] = 0;
    local_98[2] = 0;
    local_98[0] = 0;
    local_a8 = DAT_00108be0 >> 0x11 & 1;
    uStack_9c = DAT_00108be0 >> 0x10 & 1;
    uStack_a4 = (uint)*(ushort *)(DAT_00108c30 + 0x1a);
    local_a0 = (uint)g_fsm_config;
    if (local_a0 != 0) {
      iVar3 = 0;
      do {
        for (ppuVar5 = (undefined **)fsm_dev_list; ppuVar5 != &fsm_dev_list;
            ppuVar5 = (undefined **)*ppuVar5) {
          if ((ppuVar5 != (undefined **)0x8) && (*(int *)(ppuVar5 + 0x5d) == iVar3)) {
            uVar2 = fsm_get_index_by_position(*(undefined1 *)((long)ppuVar5 + 0x2da));
            if ((int)uVar2 < 0) {
              printk(&DAT_0010923b,"fsm_get_dev_info",*(undefined1 *)((long)ppuVar5 + 0x2c1));
            }
            else {
              if (3 < uVar2) {
                    /* WARNING: Does not return */
                pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1072fc);
                (*pcVar1)();
              }
              local_98[uVar2] = (uint)*(byte *)((long)ppuVar5 + 0x2c1);
              local_98[(ulong)uVar2 + 4] = (uint)*(byte *)((long)ppuVar5 + 0x2da);
              local_98[(ulong)uVar2 + 8] = *(uint *)(ppuVar5 + 0x5e);
            }
            break;
          }
        }
        do {
          iVar3 = iVar3 + 1;
          if ((int)local_a0 <= iVar3) goto LAB_00107268;
        } while (g_fsm_config == 0);
      } while( true );
    }
LAB_00107268:
    iVar3 = _copy_to_user(param_1,&local_a8,0x40);
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    else {
      printk(&DAT_00109a87,"fsm_get_dev_info");
      uVar4 = 0xfffffff2;
    }
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

