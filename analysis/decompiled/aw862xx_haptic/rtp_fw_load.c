// rtp_fw_load  entry=0010fc3c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rtp_fw_load(long param_1,ulong param_2)

{
  long lVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  size_t *local_40;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_40 = (size_t *)0x0;
  lVar1 = *(long *)(param_1 + 0x20) + (param_2 & 0xffffffff) * 0x40;
  iVar2 = request_firmware(&local_40,lVar1,*(undefined8 *)(param_1 + 0x2f0));
  if (iVar2 < 0) {
    printk(&DAT_00119ad2,"haptic_nv",0x432,"rtp_fw_load",lVar1);
  }
  else {
    vfree(*(undefined8 *)(param_1 + 0x7a8));
    *(undefined8 *)(param_1 + 0x7a8) = 0;
    puVar3 = (undefined4 *)vmalloc(*local_40 + 4);
    *(undefined4 **)(param_1 + 0x7a8) = puVar3;
    if (puVar3 == (undefined4 *)0x0) {
      release_firmware(local_40);
      printk(&DAT_00117b3e,"haptic_nv",0x43b,"rtp_fw_load");
      iVar2 = -0xc;
    }
    else {
      *puVar3 = (int)*local_40;
      *(int *)(param_1 + 0x6c) = (int)*local_40;
      printk(&DAT_00117da6,"haptic_nv",0x441,"rtp_fw_load",lVar1,**(undefined4 **)(param_1 + 0x7a8))
      ;
      memcpy((void *)(*(long *)(param_1 + 0x7a8) + 4),(void *)local_40[1],*local_40);
      release_firmware(local_40);
      iVar2 = 0;
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}

