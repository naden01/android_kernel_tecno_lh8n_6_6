// cont_drv_time_store  entry=0010a73c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cont_drv_time_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  uint auVar1 [2];
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined8 *in_x18;
  long lVar5;
  undefined8 unaff_x30;
  uint local_50 [2];
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  lVar5 = *(long *)(param_1 + 0x98);
  local_50[0] = 0;
  local_50[1] = 0;
  mutex_lock(lVar5 + 0x210);
  iVar3 = sscanf(param_3,"%x %x",local_50,(uint *)((ulong)local_50 | 4));
  auVar1 = local_50;
  if (iVar3 == 2) {
    *(uint *)(lVar5 + 0x62c) = local_50[0];
    uVar2 = local_50[1];
    *(uint *)(lVar5 + 0x630) = local_50[1];
    puVar4 = (undefined1 *)__kmalloc(3,0xcc0);
    *puVar4 = 0x1f;
    *(ushort *)(puVar4 + 1) = (ushort)auVar1[0] & 0xff | (ushort)(uVar2 << 8);
    iVar3 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar5 + 0x2c0),puVar4,3,0);
    if (iVar3 < 0) {
      printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x1f);
    }
    kfree(puVar4);
  }
  mutex_unlock(lVar5 + 0x210);
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

