// fsm_stereo_rotation  entry=00104df0

void fsm_stereo_rotation(uint param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined8 *in_x18;
  uint uVar4;
  undefined **ppuVar5;
  undefined4 uVar6;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar4 = (int)param_1 % 0x168;
  if ((int)param_1 < 0x168) {
    uVar4 = param_1;
  }
  if (uVar4 != DAT_00108bba) {
    mutex_lock(&g_fsm_mutex);
    printk(&DAT_001092c9,"fsm_stereo_rotation",DAT_00108bbe,uVar4);
    DAT_00108bbc = (ushort)uVar4;
    if (((DAT_00108be0._1_1_ >> 6 & 1) == 0) && ((DAT_00108bbe & 1) != 0)) {
      ppuVar5 = (undefined **)fsm_dev_list;
      if ((undefined **)fsm_dev_list != &fsm_dev_list) {
        do {
          if ((ppuVar5 + -1 != (undefined **)0x0) && (((ulong)ppuVar5[0x54] & 1) != 0)) {
            uVar2 = *(ushort *)((long)ppuVar5 + 0x2da);
            if ((((uVar2 & 0xff) == 0) || ((DAT_00108bd4 & uVar2) != 0)) &&
               ((DAT_00108bbe & *(ushort *)((long)ppuVar5 + 0x2ca)) != 0)) {
              bVar1 = *(byte *)((long)ppuVar5 + 0x2de);
            }
            else {
              bVar1 = *(byte *)((long)ppuVar5 + 0x2de);
              if ((bVar1 >> 2 & 1) == 0) goto LAB_00104ee8;
            }
            if (bVar1 < 0x20) {
              if (DAT_00108bbc == 0x5a) {
                uVar3 = 5;
              }
              else if (DAT_00108bbc == 0x10e) {
                uVar3 = 10;
              }
              else if (DAT_00108bbc == 0xb4) {
                uVar3 = 3;
              }
              else {
                uVar3 = 0xc;
              }
              if (g_fsm_config == '\x01') {
LAB_00104edc:
                uVar6 = 3;
              }
              else {
                uVar6 = 1;
                if ((uVar2 & uVar3) == 0) {
                  uVar6 = 2;
                }
                if ((uVar2 & 0xff) == 0) goto LAB_00104edc;
              }
              fsm_set_bf(ppuVar5 + -1,0x1304,uVar6);
            }
          }
LAB_00104ee8:
          ppuVar5 = (undefined **)*ppuVar5;
        } while (ppuVar5 != &fsm_dev_list);
        uVar4 = (uint)DAT_00108bbc;
      }
      DAT_00108bba = (ushort)uVar4;
    }
    mutex_unlock(&g_fsm_mutex);
  }
  return;
}

