// reg_store  entry=00112a7c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 reg_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  long lVar1;
  uint uVar2;
  uint auVar3 [2];
  uint auVar4 [2];
  int iVar5;
  undefined1 *puVar6;
  undefined8 *in_x18;
  long lVar7;
  undefined8 unaff_x30;
  uint local_50 [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar7 = *(long *)(param_1 + 0x98);
  local_50[0] = 0;
  local_50[1] = 0;
  iVar5 = sscanf(param_3,"%X %X",local_50,(uint *)((ulong)local_50 | 4));
  auVar3 = local_50;
  if (iVar5 == 2) {
    lVar1 = lVar7 + 0x210;
    mutex_lock(lVar1);
    auVar4 = local_50;
    uVar2 = local_50[0];
    puVar6 = (undefined1 *)kmem_cache_alloc_trace(_memstart_addr,0xcc0,2);
    *puVar6 = (char)auVar4[0];
    puVar6[1] = (char)auVar3[1];
    iVar5 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar7 + 0x2c0),puVar6,2,0);
    if (iVar5 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",uVar2 & 0xff);
    }
    kfree(puVar6);
    mutex_unlock(lVar1);
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

