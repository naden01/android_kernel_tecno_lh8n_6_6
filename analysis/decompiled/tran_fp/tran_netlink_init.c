// tran_netlink_init  entry=001089ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_netlink_init(long param_1)

{
  long lVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_88;
  code *pcStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  code *pcStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  local_48 = 0;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0;
  local_78 = 0;
  uStack_70 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_58 = 0;
  pcStack_50 = tran_netlink_recv_cfi_jt;
  local_88 = 0;
  pcStack_80 = tran_netlink_recv_cfi_jt;
  lVar1 = __netlink_kernel_create(&init_net,0x1e,&__this_module,&local_58);
  *(long *)(param_1 + 0x1b0) = lVar1;
  if (lVar1 == 0) {
    puVar2 = &DAT_00116a59;
    uVar3 = 0x4bf;
  }
  else {
    lVar1 = __netlink_kernel_create(&init_net,0x1d,&__this_module,&local_88);
    *(long *)(param_1 + 0x1b8) = lVar1;
    if (lVar1 != 0) {
      printk(&DAT_00119156,"tran_netlink_init",0x4c8);
      uVar3 = 0;
      goto LAB_00108ad0;
    }
    puVar2 = &DAT_001157a9;
    uVar3 = 0x4c4;
  }
  printk(puVar2,"tran_netlink_init",uVar3);
  uVar3 = 0xffffffff;
LAB_00108ad0:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

