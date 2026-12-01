// tran_fp_input_init  entry=00108710

undefined8 tran_fp_input_init(void)

{
  long lVar1;
  int iVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  code *pcVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_0011530d,"tran_fp_input_init",0x477);
  puVar3 = (undefined8 *)input_allocate_device();
  *(undefined8 **)(g_tran_fp_datap + 0x138) = puVar3;
  if (puVar3 == (undefined8 *)0x0) {
    printk(&DAT_001147af,"tran_fp_input_init",0x47b);
    uVar4 = 0xfffffff4;
  }
  else {
    *puVar3 = "tran-keys";
    lVar1 = g_tran_fp_datap;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x28) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x28) | 2;
    *(ulong *)(*(long *)(lVar1 + 0x138) + 0x38) =
         *(ulong *)(*(long *)(lVar1 + 0x138) + 0x38) | 0x4000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) | 0x800;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) | 0x40000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) | 0x10000000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x48) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x48) | 0x4000000000000000;
    lVar1 = g_tran_fp_datap;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x30) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x30) | 0x10000000;
    *(ulong *)(*(long *)(lVar1 + 0x138) + 0x38) =
         *(ulong *)(*(long *)(lVar1 + 0x138) + 0x38) | 0x8000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) | 0x20000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) | 0x40000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x38) | 0x100000000000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x40) | 0x8000;
    *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x48) =
         *(ulong *)(*(long *)(g_tran_fp_datap + 0x138) + 0x48) | 0x100000;
    pcVar5 = *(code **)(g_tran_fp_datap + 0x378);
    if (pcVar5 != (code *)0x0) {
      if (0xd < ((ulong)(pcVar5 + -0x10ff00) >> 3 | (long)pcVar5 << 0x3d)) {
        __cfi_slowpath(0xcfccacfa0d26f3e4,pcVar5);
      }
      (*pcVar5)(g_tran_fp_datap);
    }
    iVar2 = input_register_device(*(undefined8 *)(g_tran_fp_datap + 0x138));
    if (iVar2 == 0) {
      printk(&DAT_00116a36,"tran_fp_input_init",0x4a3);
      uVar4 = 0;
    }
    else {
      printk(&DAT_00113a0b,"tran_fp_input_init",0x49d,iVar2);
      input_free_device(*(undefined8 *)(g_tran_fp_datap + 0x138));
      uVar4 = 0xffffffed;
      *(undefined8 *)(g_tran_fp_datap + 0x138) = 0;
    }
  }
  return uVar4;
}

