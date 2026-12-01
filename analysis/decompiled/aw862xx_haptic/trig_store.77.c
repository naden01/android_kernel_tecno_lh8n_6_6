// trig_store.77  entry=0010a2c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 trig_store_77(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  long lVar1;
  code *pcVar2;
  int iVar3;
  undefined *puVar4;
  undefined8 uVar5;
  undefined8 *in_x18;
  long lVar6;
  undefined8 unaff_x30;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  uint local_48 [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  lVar6 = *(long *)(param_1 + 0x98);
  local_48[2] = 0;
  local_50 = 0;
  local_48[0] = 0;
  local_48[1] = 0;
  local_60 = 0;
  local_58 = 0;
  iVar3 = sscanf(param_3,"%d %d %d %d %d %d %d %d",(int *)&local_60,(int *)((ulong)&local_60 | 4),
                 (int *)&local_58,(int *)((long)&local_58 + 4),(int *)&local_50,
                 (int *)((long)&local_50 + 4),(int *)local_48,(int *)(local_48 + 1));
  if (iVar3 == 8) {
    printk(&DAT_0011a99a,"haptic_nv",0x5f2,"trig_store",local_60 & 0xffffffff,local_60._4_4_,
           local_58 & 0xffffffff,local_58._4_4_,local_50 & 0xffffffff,local_50 >> 0x20,local_48[0],
           local_48[1]);
    if (((*(uint *)(lVar6 + -0x88) & 0xfffffffe) == 2) && ((uint)local_60 != 0)) {
      puVar4 = &DAT_0011a9ca;
      uVar5 = 0x5f5;
    }
    else if ((uint)local_60 < 3) {
      if (*(char *)(lVar6 + -0xaf) == '\0') {
        puVar4 = &DAT_001177d2;
        uVar5 = 0x5fd;
      }
      else {
        if (((uint)local_50 <= *(byte *)(lVar6 + 0x2c8)) &&
           (local_48[0] <= *(byte *)(lVar6 + 0x2c8))) {
          lVar1 = lVar6 + 0x480;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 3) = (char)(local_60 >> 0x20);
          if (2 < (uint)local_60) {
LAB_0010a584:
                    /* WARNING: Does not return */
            pcVar2 = (code *)SoftwareBreakpoint(0x5512,0x10a588);
            (*pcVar2)();
          }
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 4) = (char)local_58;
          if (2 < (uint)local_60) goto LAB_0010a584;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 5) = (char)(local_58 >> 0x20);
          if (2 < (uint)local_60) goto LAB_0010a584;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 7) = (char)local_50;
          if (2 < (uint)local_60) goto LAB_0010a584;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 6) = (char)(local_50 >> 0x20);
          if (2 < (uint)local_60) goto LAB_0010a584;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 8) = (char)local_48[0];
          if (2 < (uint)local_60) goto LAB_0010a584;
          *(char *)(lVar1 + (local_60 & 0xffffffff) * 9 + 2) = (char)local_48[1];
          mutex_lock(lVar6 + 0x210);
          aw862xx_haptic_trig_param_config(lVar6 + -0xb0,local_60 & 0xffffffff);
          mutex_unlock(lVar6 + 0x210);
          goto LAB_0010a4d0;
        }
        puVar4 = &DAT_0011a9ca;
        uVar5 = 0x602;
      }
    }
    else {
      puVar4 = &DAT_0011a9ca;
      uVar5 = 0x5f9;
    }
  }
  else {
    puVar4 = &DAT_00119a2e;
    uVar5 = 0x610;
  }
  printk(puVar4,"haptic_nv",uVar5,"trig_store");
LAB_0010a4d0:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

