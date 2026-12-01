// egisfp_interrupt_init  entry=0010f86c

int egisfp_interrupt_init(long param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  code *pcVar4;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00111f2b,"egisfp_interrupt_init",0x7e,param_2,param_3,param_4);
  printk(&DAT_00116748,"egisfp_interrupt_init",0x7f,*(undefined4 *)(param_1 + 0x1f0),
         *(undefined4 *)(param_1 + 0x1ec));
  *(undefined4 *)(param_1 + 0x4d4) = param_3;
  *(undefined4 *)(param_1 + 0x4d8) = param_4;
  *(undefined4 *)(param_1 + 0x490) = 0;
  *(undefined4 *)(param_1 + 0x4d0) = 0;
  *(undefined4 *)(param_1 + 0x4e0) = 0;
  if (g_tran_fp_req_irq_times != 0) goto LAB_0010fa70;
  printk(&DAT_00118a24,"egisfp_interrupt_init",0x89,*(undefined4 *)(param_1 + 0x4dc),0,1);
  switch(param_2) {
  case 0:
    printk(&DAT_001160d1,"egisfp_interrupt_init",0x92);
    uVar1 = *(undefined4 *)(param_1 + 0x1f0);
    pcVar4 = fp_eint_func_cfi_jt;
    uVar3 = 2;
    break;
  case 1:
    printk(&DAT_00118e69,"egisfp_interrupt_init",0x8d);
    uVar1 = *(undefined4 *)(param_1 + 0x1f0);
    pcVar4 = fp_eint_func_cfi_jt;
    uVar3 = 1;
    break;
  case 2:
    printk(&DAT_00115c9c,"egisfp_interrupt_init",0x97);
    uVar1 = *(undefined4 *)(param_1 + 0x1f0);
    pcVar4 = fp_eint_func_ll_cfi_jt;
    uVar3 = 8;
    break;
  case 3:
    printk(&DAT_00118e99,"egisfp_interrupt_init",0x9c);
    uVar1 = *(undefined4 *)(param_1 + 0x1f0);
    pcVar4 = fp_eint_func_ll_cfi_jt;
    uVar3 = 4;
    break;
  default:
    goto switchD_0010f944_default;
  }
  iVar2 = request_threaded_irq(uVar1,pcVar4,0,uVar3,"fp_detect-eint",param_1);
  if (iVar2 != 0) {
    printk(&DAT_00115cca,"egisfp_interrupt_init",0xa2,iVar2);
    return iVar2;
  }
switchD_0010f944_default:
  g_tran_fp_req_irq_times = 1;
  disable_irq_nosync(*(undefined4 *)(param_1 + 0x1f0));
  printk(&DAT_001121bb,"egisfp_interrupt_init",0xa8,0);
LAB_0010fa70:
  printk(&DAT_001150dc,"egisfp_interrupt_init",0xaa,*(undefined4 *)(param_1 + 0x4dc),0,1);
  uVar3 = _raw_spin_lock_irqsave(param_1 + 0x47c);
  if (*(int *)(param_1 + 0x4dc) == 0) {
    *(undefined4 *)(param_1 + 0x4dc) = 1;
    printk(&DAT_001192e8,"egisfp_interrupt_init",0xaf,param_2);
    irq_set_irq_wake(*(undefined4 *)(param_1 + 0x1f0),1);
    enable_irq(*(undefined4 *)(param_1 + 0x1f0));
  }
  _raw_spin_unlock_irqrestore(param_1 + 0x47c,uVar3);
  return 0;
}

