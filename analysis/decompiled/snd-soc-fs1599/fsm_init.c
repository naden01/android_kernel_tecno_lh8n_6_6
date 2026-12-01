// fsm_init  entry=00104d3c

void fsm_init(void)

{
  int iVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  mutex_lock(&g_fsm_mutex);
  printk(&DAT_00109edb,"fsm_init","v4.0.7-a");
  printk(&DAT_00109eee,"fsm_init",&DAT_00109f68);
  printk(&DAT_001090e5,"fsm_init","20220706");
  iVar1 = fsm_try_init();
  if (iVar1 != 0) {
    printk(&DAT_00109e5e,"fsm_init",iVar1);
  }
  mutex_unlock(&g_fsm_mutex);
  return;
}

