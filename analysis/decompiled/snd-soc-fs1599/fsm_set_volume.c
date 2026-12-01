// fsm_set_volume  entry=00104804

void fsm_set_volume(uint param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined8 *in_x18;
  undefined4 uVar4;
  undefined **ppuVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  if (0xfe < param_1) {
    param_1 = 0xff;
  }
  DAT_00108bcc = (ushort)param_1;
  if (((DAT_00108be0._1_1_ >> 6 & 1) == 0) &&
     (ppuVar5 = (undefined **)fsm_dev_list, (undefined **)fsm_dev_list != &fsm_dev_list)) {
    do {
      if (((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) &&
         (((((*(ushort *)((long)ppuVar5 + 0x2da) & 0xff) == 0 ||
            (((ushort)DAT_00108bd4 & *(ushort *)((long)ppuVar5 + 0x2da)) != 0)) &&
           ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) ||
          ((*(byte *)((long)ppuVar5 + 0x2de) >> 2 & 1) != 0)))) {
        uVar3 = (uint)DAT_00108bcc;
        if (0xff < DAT_00108bcc) {
          uVar3 = 0xff;
          DAT_00108bcc = 0xff;
        }
        if ((*(byte *)((long)ppuVar5 + 0x2de) & 0xa0) == 0) {
          uVar4 = 6;
          uVar1 = uVar3 << 8;
          if ((*(byte *)((long)ppuVar5 + 0x2de) & 0x40) != 0) {
            uVar4 = 0x16;
            uVar1 = uVar3 << 8 | 0x80;
          }
          iVar2 = fsm_i2c_reg_write(ppuVar5 + -1,uVar4,uVar1);
          if (iVar2 != 0) {
            printk(&DAT_00109133,"fsm_reg_write",*(undefined1 *)((long)ppuVar5 + 0x2c1),uVar4,
                   uVar1 & 0xffff,iVar2);
          }
        }
      }
      ppuVar5 = (undefined **)*ppuVar5;
    } while (ppuVar5 != &fsm_dev_list);
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

