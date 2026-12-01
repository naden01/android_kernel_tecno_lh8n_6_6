// fsm_misc_read  entry=001063f8

ulong fsm_misc_read(long param_1,undefined8 param_2,ulong param_3)

{
  byte bVar1;
  code *pcVar2;
  bool bVar3;
  int iVar4;
  long lVar5;
  undefined *puVar6;
  undefined8 *in_x18;
  long *plVar7;
  ulong uVar8;
  long lVar9;
  uint uVar10;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if ((param_1 == 0) || (*(long *)(param_1 + 0xd8) == 0)) {
    puVar6 = &DAT_001096ad;
  }
  else {
    if (0x1fff < param_3) {
      param_3 = 0x2000;
    }
    lVar5 = __kmalloc(param_3,0xdc0);
    if (lVar5 == 0) {
      return 0xfffffffffffffff4;
    }
    if ((DAT_00108be0 >> 0xd & 1) == 0) {
      DAT_00108be0 = DAT_00108be0 | 0x2000;
    }
    lVar9 = *(long *)(param_1 + 0xd8);
    bVar1 = *(byte *)(lVar9 + 0x21);
    if ((bVar1 < 4) && (*(char *)(lVar9 + 0x20) != '\0')) {
      uVar10 = 0xfffffffa;
      while ((plVar7 = *(long **)(lVar9 + (ulong)bVar1 * 8), plVar7 != (long *)0x0 && (*plVar7 != 0)
             )) {
        mutex_lock(plVar7 + 0x37);
        iVar4 = i2c_transfer_buffer_flags(*plVar7,lVar5,param_3 & 0xffffffff,1);
        mutex_unlock(plVar7 + 0x37);
        if (param_3 == (long)iVar4) goto LAB_001064f4;
        usleep_range(5000,0x1389);
        bVar3 = 0xfffffffe < uVar10;
        uVar10 = uVar10 + 1;
        if (bVar3) goto LAB_001064f4;
        bVar1 = *(byte *)(lVar9 + 0x21);
        if (3 < bVar1) {
                    /* WARNING: Does not return */
          pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x1064e8);
          (*pcVar2)();
        }
      }
      iVar4 = -0x16;
LAB_001064f4:
      uVar8 = (ulong)iVar4;
      if (param_3 == uVar8) {
        __check_object_size(lVar5,param_3,1);
        lVar9 = _copy_to_user(param_2,lVar5,param_3);
        if (lVar9 != 0) {
          param_3 = 0xfffffffffffffff2;
        }
        uVar8 = param_3;
      }
      else {
        printk(&DAT_00109383,"fsm_misc_read",*(undefined1 *)(lVar9 + 0x20),param_3,iVar4);
      }
      kfree(lVar5);
      return uVar8;
    }
    puVar6 = &DAT_001096c6;
  }
  printk(puVar6,"fsm_misc_read");
  return 0xffffffffffffffea;
}

