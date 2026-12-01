// fsm_write_reg_tbl  entry=00100e3c

uint fsm_write_reg_tbl(long param_1,ushort param_2)

{
  ushort *puVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined *puVar4;
  long lVar5;
  ulong uVar6;
  short *psVar7;
  undefined8 *in_x18;
  uint uVar8;
  ulong uVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == 0) {
    uVar8 = 0xffffffea;
  }
  else {
    if (param_2 != 0) {
      if (param_2 == 0xffff) {
        lVar5 = *(long *)(param_1 + 0x2a0);
        if ((lVar5 != 0) && (uVar6 = (ulong)*(ushort *)(lVar5 + 0x1a), uVar6 != 0)) {
          psVar7 = (short *)(lVar5 + 0x2a);
          do {
            if (*psVar7 == 2) {
              puVar1 = (ushort *)(lVar5 + 0x28 + (ulong)(ushort)psVar7[-1]);
              if (puVar1 != (ushort *)0x0) {
                if (*puVar1 != 0) {
                  uVar6 = 0;
                  uVar8 = 0;
                  lVar5 = lVar5 + (ulong)(ushort)psVar7[-1] + 0x2a;
                  do {
                    uVar3 = fsm_reg_update_bits(param_1,lVar5);
                    uVar6 = uVar6 + 1;
                    uVar8 = uVar3 | uVar8;
                    lVar5 = lVar5 + 4;
                  } while (uVar6 < *puVar1);
LAB_00100f30:
                  if (uVar8 == 0) {
                    return 0;
                  }
                  printk(&DAT_00109b17,"fsm_write_reg_tbl",uVar8);
                  return uVar8;
                }
                goto LAB_00100fd4;
              }
              break;
            }
            uVar6 = uVar6 - 1;
            psVar7 = psVar7 + 2;
          } while (uVar6 != 0);
        }
        uVar2 = *(undefined1 *)(param_1 + 0x2c9);
        puVar4 = &DAT_00109542;
      }
      else {
        lVar5 = *(long *)(param_1 + 0x2a0);
        if ((lVar5 != 0) && (uVar6 = (ulong)*(ushort *)(lVar5 + 0x1a), uVar6 != 0)) {
          psVar7 = (short *)(lVar5 + 0x2a);
          do {
            if (*psVar7 == 3) {
              puVar1 = (ushort *)(lVar5 + 0x28 + (ulong)(ushort)psVar7[-1]);
              if (puVar1 != (ushort *)0x0) {
                uVar6 = (ulong)*puVar1;
                if (*puVar1 != 0) {
                  uVar9 = 0;
                  uVar8 = 0;
                  lVar5 = (ulong)(ushort)psVar7[-1] + lVar5 + 0x2c;
                  do {
                    if ((param_2 & *(ushort *)(lVar5 + -2)) != 0) {
                      uVar3 = fsm_reg_update_bits(param_1,lVar5);
                      uVar6 = (ulong)*puVar1;
                      uVar8 = uVar3 | uVar8;
                    }
                    uVar9 = uVar9 + 1;
                    lVar5 = lVar5 + 6;
                  } while (uVar9 < uVar6);
                  goto LAB_00100f30;
                }
                goto LAB_00100fd4;
              }
              break;
            }
            uVar6 = uVar6 - 1;
            psVar7 = psVar7 + 2;
          } while (uVar6 != 0);
        }
        uVar2 = *(undefined1 *)(param_1 + 0x2c9);
        puVar4 = &DAT_00109889;
      }
      printk(puVar4,"fsm_write_reg_tbl",uVar2);
    }
LAB_00100fd4:
    uVar8 = 0;
  }
  return uVar8;
}

