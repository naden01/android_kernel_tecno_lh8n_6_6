// fsm_set_pdev  entry=00108418

bool fsm_set_pdev(long param_1)

{
  bool bVar1;
  
  bVar1 = g_fsm_pdev == 0;
  if (param_1 == 0 || bVar1) {
    g_fsm_pdev = param_1;
  }
  return param_1 == 0 || bVar1;
}

