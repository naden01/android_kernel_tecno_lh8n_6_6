// fsm_misc_init  entry=00107d90

int fsm_misc_init(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (DAT_00108c78 == 0) {
    iVar1 = misc_register(&g_fsm_misc);
    if (iVar1 != 0) {
      DAT_00108c78 = 0;
      printk(&DAT_00109b17,"fsm_misc_init",iVar1);
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

