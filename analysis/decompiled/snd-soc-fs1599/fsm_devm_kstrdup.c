// fsm_devm_kstrdup  entry=001085c4

void * fsm_devm_kstrdup(undefined8 param_1,void *param_2,size_t param_3)

{
  void *__dest;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  __dest = (void *)devm_kmalloc(param_1,param_3 + 1,0xdc0);
  if (__dest != (void *)0x0) {
    memcpy(__dest,param_2,param_3);
  }
  return __dest;
}

