// tran_get_chg_type  entry=00101a94

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_get_chg_type(long param_1,long param_2,undefined4 *param_3)

{
  int iVar1;
  long lVar2;
  undefined4 uVar3;
  undefined8 *in_x18;
  long lVar4;
  long lVar5;
  undefined8 unaff_x30;
  int local_5c;
  undefined8 local_58;
  ulong local_50;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_58 = 0;
  local_50 = 0;
  local_5c = 0;
  iVar1 = power_supply_get_property(*(undefined8 *)(param_1 + 8),0x40,&local_50);
  if (iVar1 < 0) {
    printk(&DAT_00103087,iVar1);
  }
  power_supply_get_property(*(undefined8 *)(param_1 + 8),0x3f,&local_58);
  switch(local_50 & 0xffffffff) {
  case 0:
    *param_3 = 0;
    goto code_r0x00101b74;
  case 1:
    uVar3 = 1;
    break;
  case 2:
    *param_3 = 2;
    if ((int)local_58 == 4) goto switchD_00101b18_default;
    if ((int)local_58 != 0xc) {
      lVar5 = 0;
      do {
        lVar4 = *(long *)(param_2 + 0xb88 + lVar5);
        if (lVar4 != 0) {
          iVar1 = chg_alg_is_algo_running(lVar4);
          if ((iVar1 != 0) && (iVar1 != -0x5f)) {
            lVar5 = *(long *)(lVar4 + 0xb8);
            if (lVar5 == 0) {
              lVar5 = *(long *)(lVar4 + 0x48);
            }
            printk(&DAT_0010317d,"tran_get_chg_type",lVar5);
            switch(*(undefined4 *)(lVar4 + 0x6cc)) {
            case 1:
              uVar3 = 5;
              goto LAB_00101b6c;
            case 2:
              uVar3 = 6;
              goto LAB_00101b6c;
            case 4:
              uVar3 = 9;
              goto LAB_00101b6c;
            case 8:
              uVar3 = 7;
              goto LAB_00101b6c;
            case 0x10:
              chg_alg_get_prop(lVar4,0xd,&local_5c);
              if (local_5c == 3) {
                uVar3 = 0xe;
                goto LAB_00101b6c;
              }
              if (local_5c == 2) {
                uVar3 = 10;
                goto LAB_00101b6c;
              }
              if (local_5c == 1) {
                uVar3 = 0xb;
                goto LAB_00101b6c;
              }
              break;
            case 0x20:
              uVar3 = 4;
              goto LAB_00101b6c;
            case 0x40:
              uVar3 = 8;
              goto LAB_00101b6c;
            }
            break;
          }
          lVar2 = *(long *)(lVar4 + 0xb8);
          if (lVar2 == 0) {
            lVar2 = *(long *)(lVar4 + 0x48);
          }
          printk(&DAT_0010317d,"tran_get_chg_type",lVar2);
        }
        lVar5 = lVar5 + 8;
      } while (lVar5 != 0x50);
      goto code_r0x00101b74;
    }
    uVar3 = 0xd;
    break;
  case 3:
    uVar3 = 3;
    break;
  default:
switchD_00101b18_default:
    uVar3 = 0xc;
  }
LAB_00101b6c:
  *param_3 = uVar3;
code_r0x00101b74:
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

