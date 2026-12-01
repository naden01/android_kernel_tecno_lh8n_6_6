// tran_netlink_send  entry=00108cdc

void tran_netlink_send(long param_1,uint param_2)

{
  int iVar1;
  long lVar2;
  long lVar3;
  undefined *puVar4;
  undefined8 uVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (*(long *)(param_1 + 0x1b0) == 0)) {
    puVar4 = &DAT_00112388;
    uVar5 = 0x4e1;
  }
  else {
    if (pid != 0) {
      lVar2 = __alloc_skb(0x10,0xa20,0,0xffffffff);
      if (lVar2 == 0) {
        return;
      }
      if (((*(int *)(lVar2 + 0x74) == 0) && (0x1f < *(int *)(lVar2 + 0xcc) - *(int *)(lVar2 + 200)))
         && (lVar3 = __nlmsg_put(lVar2,0,0,0,0x10,0), lVar3 != 0)) {
        *(undefined8 *)(lVar2 + 0x34) = 0;
        *(char *)(lVar3 + 0x10) = (char)param_2;
        if ((param_2 & 0xfffffffe) == 6) {
          if (*(long *)(param_1 + 0x1b8) == 0) {
            printk(&DAT_00116623,"tran_netlink_send",0x508);
            return;
          }
          iVar1 = netlink_unicast(*(long *)(param_1 + 0x1b8),lVar2,pid,0x40);
          if (iVar1 != 0) {
            return;
          }
          puVar4 = &DAT_0011807c;
          uVar5 = 0x502;
        }
        else {
          iVar1 = netlink_unicast(*(undefined8 *)(param_1 + 0x1b0),lVar2,pid,0x40);
          if (iVar1 != 0) {
            return;
          }
          puVar4 = &DAT_0011807c;
          uVar5 = 0x50d;
        }
      }
      else {
        puVar4 = &DAT_00118d4f;
        uVar5 = 0x4f3;
      }
      printk(puVar4,"tran_netlink_send",uVar5,"tran_netlink_send");
      kfree_skb(lVar2);
      return;
    }
    puVar4 = &DAT_00114813;
    uVar5 = 0x4e6;
  }
  printk(puVar4,"tran_netlink_send",uVar5,"tran_netlink_send");
  return;
}

