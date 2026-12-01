// tran_netlink_recv  entry=00108b00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_netlink_recv(long param_1)

{
  uint *puVar1;
  uint uVar2;
  char cVar3;
  bool bVar4;
  undefined8 uVar5;
  long lVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  puVar1 = (uint *)(param_1 + 0xe4);
  local_38 = 0;
  uStack_30 = 0;
  local_48 = 0;
  uStack_40 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_78 = 0;
  uStack_70 = 0;
  local_88 = 0;
  uStack_80 = 0;
  local_98 = 0;
  uStack_90 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  Hint_Prefetch(puVar1,2,0,1);
  do {
    uVar2 = *puVar1;
    cVar3 = '\x01';
    bVar4 = (bool)ExclusiveMonitorPass(puVar1,0x10);
    if (bVar4) {
      *puVar1 = uVar2 + 1;
      cVar3 = ExclusiveMonitorsStatus();
    }
  } while (cVar3 != '\0');
  if (uVar2 == 0) {
    uVar5 = 2;
  }
  else {
    if (-1 < (int)(uVar2 + 1 | uVar2)) goto joined_r0x00108b6c;
    uVar5 = 1;
  }
  refcount_warn_saturate(puVar1,uVar5);
joined_r0x00108b6c:
  if (param_1 == 0) {
    printk(&DAT_00115b6e,"tran_netlink_recv",0x51f,"tran_netlink_recv");
  }
  else {
    if (0xf < *(uint *)(param_1 + 0x70)) {
      lVar6 = *(long *)(param_1 + 0xd8);
      local_98 = *(undefined8 *)(lVar6 + 0x20);
      uStack_90 = *(undefined8 *)(lVar6 + 0x28);
      local_a8 = *(undefined8 *)(lVar6 + 0x10);
      uStack_a0 = *(undefined8 *)(lVar6 + 0x18);
      local_78 = *(undefined8 *)(lVar6 + 0x40);
      uStack_70 = *(undefined8 *)(lVar6 + 0x48);
      local_88 = *(undefined8 *)(lVar6 + 0x30);
      uStack_80 = *(undefined8 *)(lVar6 + 0x38);
      local_58 = *(undefined8 *)(lVar6 + 0x60);
      uStack_50 = *(undefined8 *)(lVar6 + 0x68);
      local_68 = *(undefined8 *)(lVar6 + 0x50);
      uStack_60 = *(undefined8 *)(lVar6 + 0x58);
      local_38 = *(undefined8 *)(lVar6 + 0x80);
      uStack_30 = *(undefined8 *)(lVar6 + 0x88);
      local_48 = *(undefined8 *)(lVar6 + 0x70);
      uStack_40 = *(undefined8 *)(lVar6 + 0x78);
      pid = *(undefined4 *)(lVar6 + 0xc);
      printk(&DAT_001157e0,"tran_netlink_recv",0x533,"tran_netlink_recv",pid,pid,&local_a8);
    }
    kfree_skb(param_1);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

