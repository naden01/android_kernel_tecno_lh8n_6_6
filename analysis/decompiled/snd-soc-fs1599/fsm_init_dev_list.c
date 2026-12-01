// fsm_init_dev_list  entry=00101794

undefined8 fsm_init_dev_list(long param_1)

{
  long lVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  long lVar6;
  undefined8 *in_x18;
  short *psVar7;
  ulong uVar8;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar6 = DAT_00108c30;
  if ((param_1 == 0) || (DAT_00108c30 == 0)) {
    printk(&DAT_001098b5,"fsm_init_dev_list",*(undefined1 *)(param_1 + 0x2c9));
    return 0xffffffea;
  }
  uVar3 = *(ushort *)(DAT_00108c30 + 0x1a);
  if ((ulong)uVar3 == 0) {
    if (uVar3 != 0) {
LAB_00101884:
      psVar7 = *(short **)(param_1 + 0x2a0);
      if (psVar7 == (short *)0x0) {
        printk(&DAT_001094e3,"fsm_check_dev_type");
      }
      else {
        uVar3 = psVar7[0x10];
        uVar4 = *(ushort *)(param_1 + 0x2ca);
        if ((*(byte *)(param_1 + 0x2e6) & 0xa0) == 0) {
          uVar5 = uVar4 >> 8;
          if ((uVar5 == 0xb) || (uVar5 == 6)) {
            if ((uVar3 >> 8 < 0xc) && ((1 << (ulong)(uVar3 >> 8 & 0x1f) & 0xc40U) != 0))
            goto LAB_00101930;
            printk(&DAT_001098de,"fsm_check_dev_type",*(undefined1 *)(param_1 + 0x2c9));
            goto LAB_00101984;
          }
          if (uVar5 == uVar3 >> 8) {
LAB_00101930:
            printk(&DAT_00109e98,"fsm_init_dev_list",*(undefined1 *)(param_1 + 0x2c9),*psVar7);
            if (*psVar7 < 0) {
              *(short *)(param_1 + 0x2d2) = psVar7[0x13] | psVar7[0x12];
              return 0;
            }
            printk(&DAT_00109bc6,"fsm_init_dev_list",*(undefined1 *)(param_1 + 0x2c9));
            return 0xffffffea;
          }
          uVar2 = *(undefined1 *)(param_1 + 0x2c9);
        }
        else {
          if (uVar3 >> 8 == (uVar4 & 0xff)) goto LAB_00101930;
          uVar2 = *(undefined1 *)(param_1 + 0x2c9);
        }
        printk(&DAT_00109c76,"fsm_check_dev_type",uVar2,uVar3 >> 8,uVar4 >> 8);
      }
LAB_00101984:
      printk(&DAT_00109405,"fsm_init_dev_list",*(undefined1 *)(param_1 + 0x2c9),psVar7[0x10],
             *(undefined2 *)(param_1 + 0x2ca));
      goto LAB_001019a4;
    }
  }
  else {
    uVar8 = 0;
    psVar7 = (short *)(DAT_00108c30 + 0x1e);
    do {
      if ((*psVar7 == 0) &&
         (lVar1 = DAT_00108c30 + (ulong)(ushort)psVar7[-1],
         *(ushort *)(param_1 + 0x2c8) >> 8 == *(ushort *)(lVar1 + 0x1e))) {
        printk(&DAT_00109f39,"fsm_search_list");
        *(long *)(param_1 + 0x2a0) = lVar1;
        if ((uint)uVar8 != (uint)*(ushort *)(lVar6 + 0x1a)) goto LAB_00101884;
        break;
      }
      uVar8 = uVar8 + 1;
      psVar7 = psVar7 + 2;
    } while (uVar3 != uVar8);
  }
  printk(&DAT_00109072,"fsm_search_list",*(undefined1 *)(param_1 + 0x2c9));
LAB_001019a4:
  *(undefined8 *)(param_1 + 0x2a0) = 0;
  return 0xffffffea;
}

