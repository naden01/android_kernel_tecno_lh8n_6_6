// fsm_init_info  entry=001019e0

undefined8 fsm_init_info(long param_1)

{
  long lVar1;
  ushort *puVar2;
  byte bVar3;
  ushort uVar4;
  code *pcVar5;
  undefined8 uVar6;
  undefined2 uVar7;
  short sVar8;
  uint uVar9;
  long lVar10;
  short *psVar11;
  ushort uVar12;
  ulong uVar13;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (lVar10 = *(long *)(param_1 + 0x2a0), lVar10 == 0)) {
    uVar6 = 0xffffffea;
  }
  else {
    uVar12 = *(ushort *)(lVar10 + 0x1c);
    *(char *)(param_1 + 0x2c8) = (char)uVar12;
    uVar4 = *(ushort *)(lVar10 + 0x1e);
    *(ushort *)(param_1 + 0x2c8) = uVar12 & 0xff | uVar4 << 8;
    uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
    lVar1 = lVar10 + 0x28;
    if (uVar13 != 0) {
      psVar11 = (short *)(lVar10 + 0x2a);
      do {
        if (*psVar11 == 1) {
          if (lVar1 + (ulong)(ushort)psVar11[-1] != 0) {
            uVar7 = *(undefined2 *)(lVar1 + (ulong)(ushort)psVar11[-1] + 2);
            goto LAB_00101a6c;
          }
          break;
        }
        uVar13 = uVar13 - 1;
        psVar11 = psVar11 + 2;
      } while (uVar13 != 0);
    }
    uVar7 = 0xffea;
LAB_00101a6c:
    *(undefined2 *)(param_1 + 0x2d8) = uVar7;
    uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
    if (uVar13 != 0) {
      psVar11 = (short *)(lVar10 + 0x2a);
      do {
        if (*psVar11 == 1) {
          psVar11 = (short *)(lVar1 + (ulong)(ushort)psVar11[-1]);
          if ((psVar11 != (short *)0x0) && (*psVar11 != 0)) {
            sVar8 = psVar11[2];
            goto LAB_00101ab4;
          }
          break;
        }
        uVar13 = uVar13 - 1;
        psVar11 = psVar11 + 2;
      } while (uVar13 != 0);
    }
    sVar8 = -0x16;
LAB_00101ab4:
    *(short *)(param_1 + 0x2da) = sVar8;
    uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
    if (uVar13 != 0) {
      psVar11 = (short *)(lVar10 + 0x2a);
      do {
        if (*psVar11 == 1) {
          puVar2 = (ushort *)(lVar1 + (ulong)(ushort)psVar11[-1]);
          if ((puVar2 != (ushort *)0x0) && (1 < *puVar2)) {
            uVar12 = puVar2[3];
            goto LAB_00101afc;
          }
          break;
        }
        uVar13 = uVar13 - 1;
        psVar11 = psVar11 + 2;
      } while (uVar13 != 0);
    }
    uVar12 = 0xffea;
LAB_00101afc:
    *(ushort *)(param_1 + 0x2dc) = uVar12;
    printk(&DAT_001093ca,"fsm_init_info",uVar4 & 0xff,uVar7,sVar8,uVar12);
    lVar10 = *(long *)(param_1 + 0x2a0);
    if (lVar10 == 0) {
      *(undefined4 *)(param_1 + 0x2f4) = 0xffffffea;
      *(undefined2 *)(param_1 + 0x2de) = 0xffea;
                    /* WARNING: Does not return */
      pcVar5 = (code *)SoftwareBreakpoint(1,0x101d00);
      (*pcVar5)();
    }
    uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
    lVar1 = lVar10 + 0x28;
    if (uVar13 != 0) {
      psVar11 = (short *)(lVar10 + 0x2a);
      do {
        if (*psVar11 == 1) {
          puVar2 = (ushort *)(lVar1 + (ulong)(ushort)psVar11[-1]);
          if ((puVar2 != (ushort *)0x0) && (2 < *puVar2)) {
            uVar9 = (uint)puVar2[4];
            goto LAB_00101b68;
          }
          break;
        }
        uVar13 = uVar13 - 1;
        psVar11 = psVar11 + 2;
      } while (uVar13 != 0);
    }
    uVar9 = 0xffffffea;
LAB_00101b68:
    *(uint *)(param_1 + 0x2f4) = uVar9;
    uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
    if (uVar13 != 0) {
      psVar11 = (short *)(lVar10 + 0x2a);
      do {
        if (*psVar11 == 1) {
          puVar2 = (ushort *)(lVar1 + (ulong)(ushort)psVar11[-1]);
          if ((puVar2 != (ushort *)0x0) && (3 < *puVar2)) {
            uVar12 = puVar2[5];
            goto LAB_00101bb0;
          }
          break;
        }
        uVar13 = uVar13 - 1;
        psVar11 = psVar11 + 2;
      } while (uVar13 != 0);
    }
    uVar12 = 0xffea;
LAB_00101bb0:
    *(ushort *)(param_1 + 0x2de) = uVar12;
    if (*(byte *)(lVar10 + 1) < 0x93) {
      uVar12 = (ushort)*(byte *)(param_1 + 0x2e2);
      uVar9 = *(uint *)(param_1 + 0x2b8);
    }
    else {
      uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
      if (uVar13 != 0) {
        psVar11 = (short *)(lVar10 + 0x2a);
        do {
          if (*psVar11 == 1) {
            puVar2 = (ushort *)(lVar1 + (ulong)(ushort)psVar11[-1]);
            if ((puVar2 != (ushort *)0x0) && (0xf < *puVar2)) {
              uVar12 = (ushort)(byte)puVar2[0x11];
              bVar3 = *(byte *)(param_1 + 0x2e3);
              goto LAB_00101c20;
            }
            break;
          }
          uVar13 = uVar13 - 1;
          psVar11 = psVar11 + 2;
        } while (uVar13 != 0);
      }
      bVar3 = *(byte *)(param_1 + 0x2e3);
      uVar12 = 0xea;
LAB_00101c20:
      uVar12 = uVar12 | (ushort)bVar3 << 8;
      *(ushort *)(param_1 + 0x2e2) = uVar12;
      uVar13 = (ulong)*(ushort *)(lVar10 + 0x1a);
      if (uVar13 != 0) {
        psVar11 = (short *)(lVar10 + 0x2a);
        do {
          if (*psVar11 == 1) {
            puVar2 = (ushort *)(lVar1 + (ulong)(ushort)psVar11[-1]);
            if ((puVar2 != (ushort *)0x0) && (0xe < *puVar2)) {
              uVar9 = (uint)puVar2[0x10];
              goto LAB_00101c6c;
            }
            break;
          }
          uVar13 = uVar13 - 1;
          psVar11 = psVar11 + 2;
        } while (uVar13 != 0);
      }
      uVar9 = 0xffffffea;
LAB_00101c6c:
      *(uint *)(param_1 + 0x2b8) = uVar9;
    }
    printk(&DAT_00109e75,"fsm_init_info",*(undefined1 *)(param_1 + 0x2c9),uVar12 & 0xff,uVar9);
    printk(&DAT_00109268,"fsm_init_info",*(undefined1 *)(param_1 + 0x2c9),
           *(undefined4 *)(param_1 + 0x2f4),*(undefined2 *)(param_1 + 0x2de));
    uVar6 = 0;
  }
  return uVar6;
}

