// cont_zc_thr_store  entry=0010521c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 cont_zc_thr_store(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 *in_x18;
  long lVar3;
  undefined8 unaff_x30;
  int local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  lVar3 = *(long *)(param_1 + 0x98);
  iVar1 = kstrtoint(param_3,0,&local_4c);
  if (iVar1 == 0) {
    mutex_lock(lVar3 + 0x210);
    *(int *)(lVar3 + 0x528) = local_4c;
    printk(&DAT_00119c19,"haptic_nv",0x4f5,"cont_zc_thr_store",local_4c);
    iVar1 = local_4c;
    if (0 < local_4c) {
      puVar2 = (undefined1 *)__kmalloc(3,0xcc0);
      *puVar2 = 0x72;
      *(ushort *)(puVar2 + 1) = (ushort)((uint)iVar1 >> 8) & 0xff | (ushort)(iVar1 << 8);
      iVar1 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar3 + 0x2c0),puVar2,3,0);
      if (iVar1 < 0) {
        printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",0x72);
      }
      kfree(puVar2);
    }
    mutex_unlock(lVar3 + 0x210);
  }
  else {
    printk(&DAT_0011b087,"haptic_nv",0x4f0,"cont_zc_thr_store");
  }
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

