// fsm_cal_threshold  entry=00103bd0

uint fsm_cal_threshold(long param_1,ushort param_2,uint param_3)

{
  ushort *puVar1;
  ushort uVar2;
  ulong uVar3;
  long lVar4;
  short *psVar5;
  undefined8 *in_x18;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar7 = 0xffea;
  }
  else {
    lVar4 = *(long *)(param_1 + 0x2a0);
    if ((lVar4 != 0) && (uVar3 = (ulong)*(ushort *)(lVar4 + 0x1a), uVar3 != 0)) {
      psVar5 = (short *)(lVar4 + 0x2a);
      do {
        if (*psVar5 == 1) {
          puVar1 = (ushort *)(lVar4 + 0x28 + (ulong)(ushort)psVar5[-1]);
          if ((puVar1 != (ushort *)0x0) && (param_2 <= *puVar1)) {
            uVar6 = (uint)puVar1[(ulong)param_2 + 1];
            if (uVar6 == 0) {
              printk(&DAT_001096fc,"fsm_cal_threshold",*(undefined1 *)(param_1 + 0x2c9));
              return 0;
            }
            goto LAB_00103c64;
          }
          break;
        }
        uVar3 = uVar3 - 1;
        psVar5 = psVar5 + 2;
      } while (uVar3 != 0);
    }
    uVar6 = 0xffea;
LAB_00103c64:
    uVar8 = ((int)(uVar6 * *(ushort *)(param_1 + 0x2d8)) / 100 -
            (uint)(*(ushort *)(param_1 + 0x2dc) >> 1)) * (uint)*(ushort *)(param_1 + 0x2da) + 0xffff
    ;
    uVar7 = 0;
    if (uVar8 != 0) {
      uVar7 = (param_3 * 0x10000 - (param_3 & 0xffff)) / uVar8;
    }
    if (*(int *)(param_1 + 0x2b8) == 0) {
      printk(&DAT_0010a001,"fsm_cal_spkr_zmimp",*(undefined1 *)(param_1 + 0x2c9));
      uVar8 = 0;
    }
    else if ((uVar7 & 0xffff) == 0) {
      uVar8 = 0xffff;
    }
    else {
      uVar8 = 0;
      if ((uVar7 & 0xffff) != 0) {
        uVar8 = (*(int *)(param_1 + 0x2b8) * (uint)*(byte *)(param_1 + 0x2e0) * 0x400) /
                (uVar7 & 0xffff);
      }
    }
    uVar2 = *(ushort *)(param_1 + 0x2de);
    if (uVar2 != 0) {
      uVar8 = uVar8 + uVar2;
      printk(&DAT_0010935b,"fsm_cal_threshold",*(undefined1 *)(param_1 + 0x2c9),uVar2,uVar7);
      if (*(int *)(param_1 + 0x2b8) == 0) {
        printk(&DAT_0010a001,"fsm_cal_spkr_zmimp",*(undefined1 *)(param_1 + 0x2c9));
        uVar7 = 0;
      }
      else if ((uVar8 & 0xffff) == 0) {
        uVar7 = 0xffff;
      }
      else {
        uVar7 = 0;
        if ((uVar8 & 0xffff) != 0) {
          uVar7 = (*(int *)(param_1 + 0x2b8) * (uint)*(byte *)(param_1 + 0x2e0) * 0x400) /
                  (uVar8 & 0xffff);
        }
      }
    }
    printk(&DAT_001090b9,"fsm_cal_threshold",*(undefined1 *)(param_1 + 0x2c9),uVar6,uVar7,uVar8);
  }
  return uVar7;
}

