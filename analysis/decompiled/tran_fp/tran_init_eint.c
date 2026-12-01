// tran_init_eint  entry=00106c0c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong tran_init_eint(long param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  ulong uVar4;
  undefined *puVar5;
  undefined8 uVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_40 = 0;
  uVar4 = of_find_compatible_node(0,0,"tran_fp");
  if (uVar4 < 0xfffffffffffff001) {
    *(ulong *)(param_1 + 0x1f8) = uVar4;
    if (uVar4 == 0) {
      puVar5 = &DAT_001126b8;
      uVar6 = 0x1ec;
    }
    else {
      iVar2 = irq_of_parse_and_map(uVar4,0);
      printk(&DAT_00115a51,"tran_init_eint",0x1de,iVar2);
      if (-1 < iVar2) {
        uVar3 = of_property_read_variable_u32_array(uVar4,"debounce",&local_40,2,0);
        if ((int)uVar3 < 0) {
          uVar4 = (ulong)uVar3;
          printk(&DAT_001138a0,"tran_init_eint",0x1e4,uVar4);
        }
        else {
          printk(&DAT_00118498,"tran_init_eint",0x1e9,local_40 & 0xffffffff,local_40._4_4_);
          uVar1 = local_40._4_4_;
          uVar6 = gpio_to_desc(local_40 & 0xffffffff);
          gpiod_set_debounce(uVar6,uVar1);
          uVar4 = 0;
          *(int *)(param_1 + 0x1f0) = iVar2;
        }
        goto LAB_00106c5c;
      }
      puVar5 = &DAT_00114113;
      uVar6 = 0x1e0;
    }
    printk(puVar5,"tran_init_eint",uVar6);
    uVar4 = 0xffffffea;
  }
LAB_00106c5c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4 & 0xffffffff;
}

