// tran_fp_disable_irq  entry=00109e10

void tran_fp_disable_irq(long param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (*(char *)(param_1 + 0x1d9) == '\0') {
    puVar1 = &DAT_00111dcd;
    uVar2 = 0x24a;
  }
  else {
    disable_irq_nosync(*(undefined4 *)(param_1 + 0x1f0));
    puVar1 = &DAT_00113be1;
    uVar2 = 0x24e;
    *(undefined1 *)(param_1 + 0x1d9) = 0;
  }
  printk(puVar1,"tran_fp_disable_irq",uVar2);
  *(undefined4 *)(param_1 + 0x238) = 0;
  return;
}

