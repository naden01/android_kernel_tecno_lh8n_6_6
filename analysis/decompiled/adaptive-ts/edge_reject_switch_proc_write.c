// edge_reject_switch_proc_write  entry=00104a9c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void edge_reject_switch_proc_write(undefined8 param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined8 *in_x18;
  code *pcVar6;
  undefined8 unaff_x30;
  char local_40 [4];
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c0;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  local_40[0] = '0';
  local_40[1] = '\0';
  printk("[tran_touch]++++++++++%s: In(%d)++++++++++\n","edge_reject_switch_proc_write",0x33f);
  if (param_3 - 1U < 2) {
    iVar2 = _copy_from_user_137(local_40,param_2,2);
    if (iVar2 == 0) {
      uVar3 = sscanf(local_40,"%d",&local_3c);
      if (uVar3 == 1) {
        if ((int)local_3c < 5) {
          uVar3 = local_3c & 0xff;
          g_tran_ts = uVar3;
          if (DAT_00106748 == 0xb) {
            printk("[tran_touch-INFO]%s %d:tp in sleep mode cancel this opration\n",
                   "edge_reject_switch_proc_write",0x35b);
          }
          else {
            pcVar6 = *(code **)(*(long *)(lVar1 + 0x30) + 0x18);
            __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar6);
            (*pcVar6)(0x67,uVar3);
          }
          uVar4 = 1;
          goto LAB_00104b8c;
        }
        puVar5 = &DAT_001084e1;
        uVar4 = 0x352;
        uVar3 = local_3c;
      }
      else {
        puVar5 = &DAT_001091d0;
        uVar4 = 0x34d;
      }
      printk(puVar5,"edge_reject_switch_proc_write",uVar4,uVar3);
      uVar4 = 0xffffffffffffffea;
    }
    else {
      printk(&DAT_001084b1,"edge_reject_switch_proc_write",0x347);
      uVar4 = 0xffffffffffffffff;
    }
  }
  else {
    printk(&DAT_0010847b,"edge_reject_switch_proc_write",0x341,param_3);
    uVar4 = 0xffffffffffffffea;
  }
LAB_00104b8c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

