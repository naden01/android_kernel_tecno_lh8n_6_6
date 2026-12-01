// tran_fp_open  entry=00106094

undefined8 tran_fp_open(long param_1,long param_2)

{
  undefined *puVar1;
  undefined8 *in_x18;
  undefined8 uVar2;
  undefined **ppuVar3;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_001142df,"tran_fp_open",0x752);
  mutex_lock(&device_list_lock);
  ppuVar3 = (undefined **)device_list;
  do {
    if (ppuVar3 == &device_list) {
      printk(&DAT_001128ff,"tran_fp_open",0x76c,*(uint *)(param_1 + 0x4c) & 0xfffff);
      uVar2 = 0xfffffffa;
LAB_00106178:
      mutex_unlock(&device_list_lock);
      return uVar2;
    }
    if (*(uint *)(ppuVar3 + -0x1d) == *(uint *)(param_1 + 0x4c)) {
      if (ppuVar3[0xb] == (undefined *)0x0) {
        puVar1 = (undefined *)__kmalloc(bufsiz,0xcc0);
        ppuVar3[0xb] = puVar1;
        if (puVar1 == (undefined *)0x0) {
          printk(&DAT_0011499e,"tran_fp_open",0x760);
          uVar2 = 0xfffffff4;
          goto LAB_00106178;
        }
      }
      *(undefined1 *)((long)ppuVar3 + 0x14c) = 1;
      *(int *)(ppuVar3 + 0x29) = *(int *)(ppuVar3 + 0x29) + 1;
      *(undefined ***)(param_2 + 0xd8) = ppuVar3 + -0x1d;
      nonseekable_open(param_1,param_2);
      uVar2 = 0;
      goto LAB_00106178;
    }
    ppuVar3 = (undefined **)*ppuVar3;
  } while( true );
}

