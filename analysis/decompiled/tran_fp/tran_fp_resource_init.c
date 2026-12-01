// tran_fp_resource_init  entry=001093a8

int tran_fp_resource_init(long param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  iVar1 = tran_init_eint();
  if (iVar1 < 0) {
    printk(&DAT_00111e6d,"tran_fp_resource_init",0x28d);
    iVar1 = -0x16;
  }
  else {
    *(undefined4 *)(param_1 + 0xe0) = 0;
    __mutex_init(param_1 + 0x148,"&tran_fp_dev->buf_lock",&tran_fp_resource_init___key_210);
    __mutex_init(param_1 + 0x178,"&tran_fp_dev->release_lock",&tran_fp_resource_init___key_210);
    *(long *)(param_1 + 0xe8) = param_1 + 0xe8;
    *(long *)(param_1 + 0xf0) = param_1 + 0xe8;
    uVar2 = wakeup_source_register(0,"tran_wakelock");
    *(undefined8 *)(param_1 + 0x240) = uVar2;
    __init_waitqueue_head
              (param_1 + 0x248,"&tran_fp_dev->wq_irq_return",&tran_fp_resource_init___key_210);
    uVar2 = alloc_workqueue(&DAT_00113244,0xe000a,1,"tran_fp_wq");
    *(undefined8 *)(param_1 + 0x2f8) = uVar2;
  }
  return iVar1;
}

