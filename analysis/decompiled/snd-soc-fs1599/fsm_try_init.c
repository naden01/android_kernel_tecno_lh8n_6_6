// fsm_try_init  entry=00100810

undefined8 fsm_try_init(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  undefined **ppuVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (g_fsm_config == '\0') {
    printk(&DAT_0010a165,"fsm_try_init");
    uVar4 = 0xffffffea;
  }
  else {
    DAT_00108be0 = DAT_00108be0 & 0xffffffc0 | DAT_00108be0 & 0x1f | (DAT_00108be0 >> 4 & 1) << 5;
    uVar3 = fsm_firmware_init_sync(PTR_s_fs15xx_fsm_00108c28);
    uVar2 = DAT_00108bd4;
    uVar1 = DAT_00108bbe;
    if (DAT_00108c30 == 0) {
      printk(&DAT_00109dde,"fsm_try_init",uVar3);
      uVar4 = 0xffffffea;
    }
    else {
      DAT_00108bbe = 1;
      DAT_00108bd4 = 0xf;
      for (ppuVar5 = (undefined **)fsm_dev_list; ppuVar5 != &fsm_dev_list;
          ppuVar5 = (undefined **)*ppuVar5) {
        fsm_stub_dev_init(ppuVar5 + -1);
      }
      uVar4 = 0;
      DAT_00108be0 = DAT_00108be0 & 0xffffffcf;
      DAT_00108bbe = uVar1;
      DAT_00108bd4 = uVar2;
    }
  }
  return uVar4;
}

