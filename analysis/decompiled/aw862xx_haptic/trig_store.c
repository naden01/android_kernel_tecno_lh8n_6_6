// trig_store  entry=00105034

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 trig_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined1 uVar4;
  undefined8 *in_x18;
  long lVar5;
  undefined8 unaff_x30;
  uint local_50;
  uint uStack_4c;
  uint local_48 [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48[2] = 0;
  local_50 = 0;
  uStack_4c = 0;
  local_48[0] = 0;
  local_48[1] = 0;
  lVar5 = *(long *)(param_1 + 0x98);
  if (*(char *)(lVar5 + -0xaf) == '\0') {
    puVar2 = &DAT_001177d2;
    uVar3 = 0x51e;
  }
  else {
    iVar1 = sscanf(param_3,"%d %d %d %d %d",(int *)&local_50,(int *)((ulong)&local_50 | 4),
                   (int *)local_48,(int *)(local_48 + 1),(int *)(local_48 + 2));
    if (iVar1 == 5) {
      if (1 < local_50) {
        local_50 = 1;
      }
      uVar4 = (undefined1)local_50;
      if (1 < uStack_4c) {
        uVar4 = 1;
        local_50 = 1;
      }
      if (1 < local_48[0]) {
        uVar4 = 1;
        local_50 = 1;
      }
      if ((local_48[1] <= *(byte *)(lVar5 + 0x2c8)) && (local_48[2] <= *(byte *)(lVar5 + 0x2c8))) {
        *(undefined1 *)(lVar5 + 0x480) = uVar4;
        *(char *)(lVar5 + 0x481) = (char)uStack_4c;
        *(char *)(lVar5 + 0x484) = (char)local_48[0];
        *(char *)(lVar5 + 0x487) = (char)local_48[1];
        *(char *)(lVar5 + 0x488) = (char)local_48[2];
        mutex_lock(lVar5 + 0x210);
        aw8624_haptic_trig1_param_config(lVar5 + -0xb0);
        mutex_unlock(lVar5 + 0x210);
        goto LAB_00105140;
      }
      puVar2 = &DAT_0011a9ca;
      uVar3 = 0x532;
    }
    else {
      puVar2 = &DAT_0011a7c6;
      uVar3 = 0x53e;
    }
  }
  printk(puVar2,"haptic_nv",uVar3,"trig_store");
LAB_00105140:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

