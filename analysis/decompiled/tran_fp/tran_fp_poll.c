// tran_fp_poll  entry=001015e0

undefined8 tran_fp_poll(undefined8 param_1,undefined8 *param_2)

{
  long lVar1;
  int iVar2;
  undefined8 uVar3;
  undefined *puVar4;
  undefined8 *in_x18;
  code *pcVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (((param_2 != (undefined8 *)0x0) && (lVar1 = g_tran_fp_datap + 0x248, lVar1 != 0)) &&
     (pcVar5 = (code *)*param_2, pcVar5 != (code *)0x0)) {
    __cfi_slowpath(0x8990d6be6cd7b51f,pcVar5);
    (*pcVar5)(param_1,lVar1,param_2);
  }
  if (*(int *)(g_tran_fp_datap + 0x260) == 1) {
    printk(&DAT_0011383b,"tran_fp_poll",0x6d2);
    *(undefined4 *)(g_tran_fp_datap + 0x260) = 0;
    return 8;
  }
  if (*(int *)(g_tran_fp_datap + 0x238) == 0) {
    iVar2 = *(int *)(g_tran_fp_datap + 0x410);
    if (iVar2 != 0) {
      if (iVar2 == 2) {
        printk(&DAT_00112c44,"tran_fp_poll",0x6e5);
        uVar3 = 4;
      }
      else if (iVar2 == 1) {
        printk(&DAT_0011468f,"tran_fp_poll",0x6e2);
        uVar3 = 3;
      }
      else {
        uVar3 = 0;
      }
      *(undefined4 *)(g_tran_fp_datap + 0x410) = 0;
      return uVar3;
    }
    if (*(int *)(g_tran_fp_datap + 0x4d0) == 0) {
      if (*(int *)(g_tran_fp_datap + 0x4e0) == 1) {
        *(undefined4 *)(g_tran_fp_datap + 0x4e0) = 0;
        return 0x4000;
      }
      return 0;
    }
    puVar4 = &DAT_00116903;
    uVar3 = 0x6ea;
  }
  else {
    if (*(int *)(g_tran_fp_datap + 0x238) == 2) {
      printk(&DAT_00116d46,"tran_fp_poll",0x6d8);
      return 0x11;
    }
    puVar4 = &DAT_0011268d;
    uVar3 = 0x6dc;
  }
  printk(puVar4,"tran_fp_poll",uVar3);
  return 0x41;
}

