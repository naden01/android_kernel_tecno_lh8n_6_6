// haptic_audio_store  entry=00110e14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 haptic_audio_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  long *plVar2;
  long *plVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  char cVar10;
  int iVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  ulong uVar14;
  undefined8 *in_x18;
  long lVar15;
  code *pcVar16;
  uint uVar17;
  long lVar18;
  long lVar19;
  long *plVar20;
  undefined8 unaff_x30;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  lVar18 = *(long *)(param_1 + 0x98);
  local_78 = 0;
  local_70 = 0;
  local_80 = 0;
  lVar15 = lVar18 + -0xb0;
  pcVar16 = *(code **)(*(long *)(lVar18 + 0x2d8) + 0x150);
  if (10 < ((ulong)(pcVar16 + -0x114b20) >> 3 | (long)pcVar16 << 0x3d)) {
    __cfi_slowpath(0xba4a49a8aa2ccb60,pcVar16);
  }
  cVar10 = (*pcVar16)(lVar15);
  if (cVar10 == '\0') {
    printk(&DAT_00119b64,"haptic_nv",0x95e,"haptic_audio_store");
  }
  else if (*(char *)(lVar18 + -0xaf) == '\0') {
    printk(&DAT_001177d2,"haptic_nv",0x963,"haptic_audio_store");
  }
  else {
    iVar11 = sscanf(param_3,"%d %d %d %d %d %d",(int *)&local_80,(int *)((ulong)&local_80 | 4),
                    (int *)&local_78,(int *)((long)&local_78 + 4),(int *)&local_70,
                    (int *)((long)&local_70 + 4));
    if ((iVar11 == 6) && ((int)local_78 != 0)) {
      printk(&DAT_00117dd4,"haptic_nv",0x96b,"haptic_audio_store",local_80 & 0xffffffff,
             local_80._4_4_);
      printk(&DAT_001187c1,"haptic_nv",0x96d,"haptic_audio_store",local_78._4_4_,
             local_70 & 0xffffffff,local_70._4_4_);
      iVar11 = *(int *)(lVar18 + 0x700);
      printk(&DAT_00117f6f,"haptic_nv",0x929,"haptic_audio_config");
      puVar12 = (undefined1 *)kmem_cache_alloc_trace(_memstart_addr,0xdc0,0x18);
      if (puVar12 != (undefined1 *)0x0) {
        mutex_lock();
        uVar17 = local_80._4_4_;
        uVar4 = (undefined1)local_80;
        *puVar12 = uVar4;
        uVar5 = (undefined1)(local_80 >> 0x20);
        puVar12[1] = uVar5;
        uVar6 = (undefined1)local_78;
        puVar12[2] = uVar6;
        uVar7 = (undefined1)((ulong)local_78 >> 0x20);
        puVar12[5] = uVar7;
        uVar8 = (undefined1)local_70;
        puVar12[3] = uVar8;
        uVar9 = (undefined1)(local_70 >> 0x20);
        puVar12[4] = uVar9;
        printk(&DAT_00117f6f,"haptic_nv",0x4d9,"haptic_audio_ctr_list_insert");
        puVar13 = (undefined1 *)kmem_cache_alloc_trace(_memstart_addr,0xdc0,0x18);
        if (puVar13 != (undefined1 *)0x0) {
          puVar13[1] = uVar5;
          puVar1 = puVar13 + 8;
          *puVar13 = uVar4;
          puVar13[5] = uVar7;
          puVar13[3] = uVar8;
          puVar13[4] = uVar9;
          puVar13[2] = uVar6;
          *(undefined1 **)(puVar13 + 8) = puVar1;
          *(undefined1 **)(puVar13 + 0x10) = puVar1;
          lVar19 = *(long *)(lVar18 + 0x7d8);
          plVar2 = (long *)(lVar18 + 0x7d8);
          uVar14 = __list_add_valid(puVar1,plVar2,lVar19);
          if ((uVar14 & 1) != 0) {
            *(undefined1 **)(lVar19 + 8) = puVar1;
            *(long *)(puVar13 + 8) = lVar19;
            *(long **)(puVar13 + 0x10) = plVar2;
            *plVar2 = (long)puVar1;
          }
          printk(&DAT_0011931e,"haptic_nv",0x4e7,"haptic_audio_ctr_list_insert");
          uVar17 = (uint)(byte)puVar12[1];
        }
        if ((~uVar17 & 0xff) == 0) {
          printk(&DAT_00119268,"haptic_nv",0x939,"haptic_audio_config");
          uVar14 = hrtimer_active(lVar18 + 0x738);
          if ((uVar14 & 1) != 0) {
            printk(&DAT_0011ad57,"haptic_nv",0x93b,"haptic_audio_config");
            hrtimer_cancel(lVar18 + 0x738);
            *(undefined1 *)(lVar18 + 0x7c0) = 0;
            printk(&DAT_00117f6f,"haptic_nv",0x500,"haptic_audio_off");
            mutex_lock(lVar18 + 0x210);
            pcVar16 = *(code **)(*(long *)(lVar18 + 0x2d8) + 0x98);
            if (9 < ((ulong)(pcVar16 + -0x114980) >> 3 | (long)pcVar16 << 0x3d)) {
              __cfi_slowpath(0x288d426c28175a36,pcVar16);
            }
            (*pcVar16)(lVar15,0x80);
            pcVar16 = *(code **)(*(long *)(lVar18 + 0x2d8) + 0x48);
            if (0x21 < ((ulong)(pcVar16 + -0x1149f0) >> 3 | (long)pcVar16 << 0x3d)) {
              __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar16);
            }
            (*pcVar16)(lVar15);
            plVar2 = *(long **)(lVar18 + 0x7e0);
            while ((long *)(lVar18 + 0x7d8) != plVar2) {
              plVar20 = (long *)plVar2[1];
              uVar14 = __list_del_entry_valid(plVar2);
              if ((uVar14 & 1) != 0) {
                lVar15 = *plVar2;
                plVar3 = (long *)plVar2[1];
                *(long **)(lVar15 + 8) = plVar3;
                *plVar3 = lVar15;
              }
              *plVar2 = -0x2152ffffffffff00;
              plVar2[1] = -0x2152fffffffffede;
              kfree(plVar2 + -1);
              plVar2 = plVar20;
            }
            mutex_unlock(lVar18 + 0x210);
          }
        }
        else {
          uVar14 = hrtimer_active(lVar18 + 0x738);
          if ((uVar14 & 1) == 0) {
            printk(&DAT_0011afb1,"haptic_nv",0x944,"haptic_audio_config");
            printk(&DAT_0011a3a0,"haptic_nv",0x4fa,"haptic_audio_init");
            pcVar16 = *(code **)(*(long *)(lVar18 + 0x2d8) + 0xa8);
            if (5 < ((ulong)(pcVar16 + -0x114900) >> 3 | (long)pcVar16 << 0x3d)) {
              __cfi_slowpath(0x280e06efeabacbd6,pcVar16);
            }
            (*pcVar16)(lVar15,1,0);
            hrtimer_start_range_ns
                      (lVar18 + 0x738,
                       (long)((iVar11 % 1000000) * 1000) + (long)(iVar11 / 1000000) * 1000000000,0,1
                      );
          }
        }
        kfree(puVar12);
        mutex_unlock(lVar18 + 0x708);
      }
    }
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

