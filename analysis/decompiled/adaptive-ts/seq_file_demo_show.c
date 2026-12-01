// seq_file_demo_show  entry=00104d30

undefined8 seq_file_demo_show(long param_1)

{
  long lVar1;
  size_t sVar2;
  undefined8 *in_x18;
  char *__s;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c0;
  __s = *(char **)(param_1 + 0x80);
  if (__s == (char *)0x0) {
    printk("[tran_touch-INFO]%s %d:selftest data is NULL;\n","seq_file_demo_show",0x3a4);
  }
  else {
    sVar2 = strlen(__s);
    seq_printf(param_1,&DAT_00109203,__s);
    if ((ulong)(long)(int)sVar2 <= *(ulong *)(param_1 + 8)) {
      printk("[tran_touch-INFO]%s %d:cp fac test data end free test buf\n","seq_file_demo_show",
             0x3ab);
      vfree(__s);
      *(undefined8 *)(lVar1 + 0x18) = 0;
    }
  }
  return 0;
}

