// fsm_misc_write  entry=001065a4

ulong fsm_misc_write(long param_1,undefined8 param_2,ulong param_3)

{
  byte bVar1;
  code *pcVar2;
  bool bVar3;
  int iVar4;
  ulong uVar5;
  undefined *puVar6;
  undefined8 *in_x18;
  long *plVar7;
  long lVar8;
  uint uVar9;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (*(long *)(param_1 + 0xd8) == 0)) {
    puVar6 = &DAT_001096ad;
  }
  else {
    if (0x1fff < param_3) {
      param_3 = 0x2000;
    }
    uVar5 = memdup_user(param_2,param_3);
    if (0xfffffffffffff000 < uVar5) {
      return uVar5;
    }
    if ((DAT_00108be0 >> 0xd & 1) == 0) {
      DAT_00108be0 = DAT_00108be0 | 0x2000;
    }
    lVar8 = *(long *)(param_1 + 0xd8);
    bVar1 = *(byte *)(lVar8 + 0x21);
    if ((bVar1 < 4) && (*(char *)(lVar8 + 0x20) != '\0')) {
      uVar9 = 0xfffffffa;
      while ((plVar7 = *(long **)(lVar8 + (ulong)bVar1 * 8), plVar7 != (long *)0x0 && (*plVar7 != 0)
             )) {
        mutex_lock(plVar7 + 0x37);
        iVar4 = i2c_transfer_buffer_flags(*plVar7,uVar5,param_3 & 0xffffffff,0);
        mutex_unlock(plVar7 + 0x37);
        if (param_3 == (long)iVar4) goto LAB_0010669c;
        usleep_range(5000,0x1389);
        bVar3 = 0xfffffffe < uVar9;
        uVar9 = uVar9 + 1;
        if (bVar3) goto LAB_0010669c;
        bVar1 = *(byte *)(lVar8 + 0x21);
        if (3 < bVar1) {
                    /* WARNING: Does not return */
          pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x106698);
          (*pcVar2)();
        }
      }
      iVar4 = -0x16;
LAB_0010669c:
      if (param_3 != (long)iVar4) {
        printk(&DAT_00109829,"fsm_misc_write",*(undefined1 *)(lVar8 + 0x20),param_3,iVar4);
      }
      kfree(uVar5);
      return (long)iVar4;
    }
    puVar6 = &DAT_001096c6;
  }
  printk(puVar6,"fsm_misc_write");
  return 0xffffffffffffffea;
}

