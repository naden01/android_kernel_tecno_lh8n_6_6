// ram_load  entry=0010f1e4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ram_load(ulong *param_1,long param_2)

{
  byte *pbVar1;
  long lVar2;
  size_t __n;
  void *__src;
  code *pcVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  ulong uVar7;
  undefined8 *in_x18;
  bool bVar8;
  uint uVar9;
  int iVar10;
  undefined8 unaff_x30;
  char local_470 [1024];
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  uVar9 = *(uint *)(param_2 + 0x8c);
  vibrator_init___key_144 = vibrator_init___key_144 + 1;
  if (param_1 == (ulong *)0x0) {
    if (3 < uVar9) {
LAB_0010f904:
                    /* WARNING: Does not return */
      pcVar3 = (code *)SoftwareBreakpoint(0x5512,0x10f908);
      (*pcVar3)();
    }
    printk(&DAT_00119ad2,"haptic_nv",0x2d0,"ram_load",aw_ram_name + (ulong)uVar9 * 0x40);
    release_firmware(0);
    if (vibrator_init___key_144 < 0x15) {
      queue_delayed_work_on(0x20,_system_wq,param_2 + 0x4a8,0xfa);
      printk(&DAT_0011897c,"haptic_nv",0x2d7,"ram_load",vibrator_init___key_144);
    }
  }
  else {
    if (3 < uVar9) goto LAB_0010f904;
    printk(&DAT_001189a7,"haptic_nv",0x2df,"ram_load",aw_ram_name + (ulong)uVar9 * 0x40,*param_1);
    if (*param_1 < 3) {
      uVar9 = 0;
    }
    else {
      uVar9 = 0;
      iVar6 = 3;
      uVar7 = 2;
      do {
        pbVar1 = (byte *)((long)param_1[1] + uVar7);
        uVar7 = (ulong)iVar6;
        iVar6 = iVar6 + 1;
        uVar9 = uVar9 + *pbVar1 & 0xffff;
      } while (uVar7 < *param_1);
    }
    uVar5 = (uint)*(ushort *)param_1[1];
    if (uVar9 == ((uVar5 & 0xff00) << 8 | uVar5 << 0x18) >> 0x10) {
      printk(&DAT_00117ad4,"haptic_nv",0x2e9,"ram_load",uVar9);
      *(uint *)(param_2 + 0x380) = uVar9;
      piVar4 = (int *)__kmalloc(*param_1 + 4,0xdc0);
      if (piVar4 == (int *)0x0) {
        release_firmware(param_1);
        printk(&DAT_0011a365,"haptic_nv",0x2f0,"ram_load");
      }
      else {
        __n = *param_1;
        __src = (void *)param_1[1];
        *piVar4 = (int)__n;
        memcpy(piVar4 + 1,__src,__n);
        release_firmware(param_1);
        printk(&DAT_00117f6f,"haptic_nv",0x29c,"container_update");
        lVar2 = param_2 + 0x2c0;
        mutex_lock(lVar2);
        *(undefined2 *)(param_2 + 0x37a) = 0x204;
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0x48);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0x68);
        if (3 < ((ulong)(pcVar3 + -0x1149d0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x79d8ee8be3446dc5,pcVar3);
        }
        (*pcVar3)(param_2,1);
        uVar9 = (uint)*(ushort *)((long)piVar4 + (ulong)*(byte *)(param_2 + 0x37b) + 4);
        *(uint *)(param_2 + 900) = ((uVar9 & 0xff00) << 8 | uVar9 << 0x18) >> 0x10;
        printk(&DAT_00119d94,"haptic_nv",0x2a6,"container_update");
        if (*(int *)(param_2 + 900) == 0) {
          *(undefined1 *)(param_2 + 4) = 0;
          printk(&DAT_00118538,"haptic_nv",0x2a9,"container_update");
        }
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0x100);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xd0);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xd8);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        printk(&DAT_00117f6f,"haptic_nv",0xf8,"write_ram_data");
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xf0);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        uVar9 = (uint)*(byte *)(param_2 + 0x37a);
        iVar6 = *piVar4;
        if ((int)(uint)*(byte *)(param_2 + 0x37a) < iVar6) {
          do {
            iVar10 = iVar6 - uVar9;
            if (0x7ff < iVar10) {
              iVar10 = 0x800;
            }
            pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xe0);
            if (3 < ((ulong)(pcVar3 + -0x114960) >> 3 | (long)pcVar3 << 0x3d)) {
              __cfi_slowpath(0xe61d4ccac280c9db,pcVar3);
            }
            (*pcVar3)(param_2,(long)piVar4 + (long)(int)uVar9 + 4,iVar10);
            iVar6 = *piVar4;
            uVar9 = iVar10 + uVar9;
          } while ((int)uVar9 < iVar6);
        }
        memset(local_470,0,0x400);
        printk(&DAT_00117f6f,"haptic_nv",0xdf,"check_ram_data");
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xf0);
        if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
        }
        (*pcVar3)(param_2);
        uVar9 = (uint)*(byte *)(param_2 + 0x37a);
        iVar6 = *piVar4;
        if ((int)(uint)*(byte *)(param_2 + 0x37a) < iVar6) {
          do {
            uVar5 = iVar6 - uVar9;
            if (0x3ff < (int)uVar5) {
              uVar5 = 0x400;
            }
            pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0xe8);
            if (3 < ((ulong)(pcVar3 + -0x114960) >> 3 | (long)pcVar3 << 0x3d)) {
              __cfi_slowpath(0xe61d4ccac280c9db,pcVar3);
            }
            (*pcVar3)(param_2,local_470,uVar5);
            printk(&DAT_00117f6f,"haptic_nv",0xcc,"parse_ram_data");
            if (uVar5 != 0) {
              uVar7 = 0;
              do {
                if (uVar7 == 0x400) {
                    /* WARNING: Does not return */
                  pcVar3 = (code *)SoftwareBreakpoint(1,0x10f904);
                  (*pcVar3)();
                }
                if (local_470[uVar7] != *(char *)((long)piVar4 + uVar7 + (long)(int)uVar9 + 4)) {
                  printk(&DAT_0011a893,"haptic_nv",0xd0,"parse_ram_data");
                  printk(&DAT_0011ad15,"haptic_nv",0x2b3,"container_update");
                  bVar8 = false;
                  goto LAB_0010f7bc;
                }
                uVar7 = uVar7 + 1;
              } while (uVar5 != uVar7);
            }
            iVar6 = *piVar4;
            uVar9 = uVar5 + uVar9;
          } while ((int)uVar9 < iVar6);
        }
        printk(&DAT_0011aae6,"haptic_nv",0x2b5,"container_update");
        bVar8 = true;
LAB_0010f7bc:
        pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0x68);
        if (3 < ((ulong)(pcVar3 + -0x1149d0) >> 3 | (long)pcVar3 << 0x3d)) {
          __cfi_slowpath(0x79d8ee8be3446dc5,pcVar3);
        }
        (*pcVar3)(param_2,0);
        mutex_unlock(lVar2);
        printk(&DAT_0011931e,"haptic_nv",699,"container_update");
        if (bVar8) {
          *(undefined1 *)(param_2 + 1) = 1;
          *(uint *)(param_2 + 0x37c) = *piVar4 - (uint)*(byte *)(param_2 + 0x37a);
          mutex_lock(lVar2);
          if (*(char *)(param_2 + 5) != '\0') {
            pcVar3 = *(code **)(*(long *)(param_2 + 0x388) + 0x30);
            if (0x21 < ((ulong)(pcVar3 + -0x1149f0) >> 3 | (long)pcVar3 << 0x3d)) {
              __cfi_slowpath(0x1eb60b6cdedc3d1a,pcVar3);
            }
            (*pcVar3)(param_2);
          }
          mutex_unlock(lVar2);
          printk(&DAT_001183da,"haptic_nv",0x302,"ram_load");
          get_ram_num(param_2);
        }
        else {
          printk(&DAT_00117f91,"haptic_nv",0x2f8,"ram_load");
        }
        kfree(piVar4);
      }
    }
    else {
      printk(&DAT_00118507,"haptic_nv",0x2e5,"ram_load",uVar9);
      release_firmware(param_1);
    }
  }
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

