// fp_eint_func  entry=0010f654

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 fp_eint_func(undefined8 param_1,long param_2)

{
  int iVar1;
  long lVar2;
  long lVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar2 = _jiffies;
  iVar1 = *(int *)(param_2 + 0x490);
  if (iVar1 == 0) {
    lVar3 = __msecs_to_jiffies(*(undefined4 *)(param_2 + 0x4d4));
    mod_timer(param_2 + 0x498,lVar3 + lVar2);
    iVar1 = *(int *)(param_2 + 0x490);
  }
  *(int *)(param_2 + 0x490) = iVar1 + 1;
  printk(&DAT_00112ec3,"fp_eint_func",0x46);
  pm_wakeup_dev_event(*(undefined8 *)(param_2 + 8),2000,0);
  return 1;
}

