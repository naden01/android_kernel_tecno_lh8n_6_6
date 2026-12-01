// devm_prop_ta_classdev_register  entry=00101220

ulong devm_prop_ta_classdev_register(undefined8 param_1,undefined8 *param_2)

{
  long *plVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  plVar1 = (long *)devres_alloc_node(devm_prop_ta_classdev_release_cfi_jt,8,0xcc0,0xffffffff);
  if (plVar1 == (long *)0x0) {
    uVar2 = 0xfffffff4;
  }
  else {
    uVar2 = device_create_with_groups
                      (prop_ta_class,param_1,0,param_2,param_2[3],&DAT_00101708,*param_2);
    param_2[1] = uVar2;
    if ((uVar2 < 0xfffffffffffff001) || (-1 < (int)uVar2)) {
      *plVar1 = (long)param_2;
      devres_add(param_1,plVar1);
      uVar2 = 0;
    }
    else {
      devres_free(plVar1);
    }
  }
  return uVar2 & 0xffffffff;
}

