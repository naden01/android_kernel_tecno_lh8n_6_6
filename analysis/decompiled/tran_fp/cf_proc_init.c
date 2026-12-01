// cf_proc_init  entry=0010be1c

undefined8 cf_proc_init(long param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = proc_create("fpsensor",0,0,&fpsensordevinfo_proc_fops);
  if (lVar1 == 0) {
    printk(&DAT_00112e5a,"cf_proc_init",0xe1);
    uVar2 = 0xfffffffe;
  }
  else {
    uVar2 = 0;
    *(long *)(param_1 + 0x390) = lVar1;
  }
  return uVar2;
}

