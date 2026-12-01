// cont_drv_lvl_store  entry=0010a8a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cont_drv_lvl_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined8 *in_x18;
  long lVar4;
  undefined8 unaff_x30;
  uint local_50 [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar4 = *(long *)(param_1 + 0x98);
  local_50[0] = 0;
  local_50[1] = 0;
  mutex_lock(lVar4 + 0x210);
  iVar2 = sscanf(param_3,"%x %x",local_50,(uint *)((ulong)local_50 | 4));
  if (iVar2 == 2) {
    *(uint *)(lVar4 + 0x4b8) = local_50[0];
    *(uint *)(lVar4 + 0x4bc) = local_50[1];
    haptic_nv_i2c_write_bits(lVar4 + -0xb0,0x1d,0xffffff80);
    uVar1 = *(undefined4 *)(lVar4 + 0x4bc);
    puVar3 = (undefined1 *)__kmalloc(2,0xcc0);
    *puVar3 = 0x1e;
    puVar3[1] = (char)uVar1;
    iVar2 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar4 + 0x2c0),puVar3,2,0);
    if (iVar2 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1e);
    }
    kfree(puVar3);
  }
  mutex_unlock(lVar4 + 0x210);
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

