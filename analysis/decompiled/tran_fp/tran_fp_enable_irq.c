// tran_fp_enable_irq  entry=00109d94

void tran_fp_enable_irq(long param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  *(undefined4 *)(param_1 + 0x238) = 0;
  if (*(char *)(param_1 + 0x1d9) == '\x01') {
    puVar1 = &DAT_00115829;
    uVar2 = 0x23f;
  }
  else {
    enable_irq(*(undefined4 *)(param_1 + 0x1f0));
    puVar1 = &DAT_0011853c;
    uVar2 = 0x243;
    *(undefined1 *)(param_1 + 0x1d9) = 1;
  }
  printk(puVar1,"tran_fp_enable_irq",uVar2);
  return;
}

