// controller_match_work  entry=00100fc8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void controller_match_work(void)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  code *pcVar5;
  pointer_____offset_0x268___ puVar6;
  long *plVar7;
  pointer_____offset_0x258___ *ppuVar8;
  pointer_____offset_0x258___ puVar9;
  long *plVar10;
  char *__needle;
  pointer_____offset_0x268___ puVar11;
  pointer_____offset_0x258___ *ppuVar12;
  undefined8 unaff_x30;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  if (DAT_001069c0 == (pointer_____offset_0x268___)0x0) {
    local_78 = 0;
    uStack_70 = 0;
    local_88 = 0;
    uStack_80 = 0;
    local_98 = 0;
    uStack_90 = 0;
    local_a8 = 0;
    uStack_a0 = 0;
    if ((DAT_001069c8 != 0) &&
       (pcVar5 = *(code **)(*(long *)(DAT_001069c8 + 8) + 0x10), pcVar5 != (code *)0x0)) {
      if (pcVar5 != __typeid__ZTSFiPcE_global_addr) {
        __cfi_slowpath(0xf8ea10d0b8f3433,pcVar5);
      }
      (*pcVar5)(&local_a8);
      printk("[tran_touch-INFO]%s %d:get_lcm_name %s\n","match_tp_controller",0xde,&local_a8);
    }
    ppuVar12 = (pointer_____offset_0x258___ *)PTR_LOOP_00106990;
    if (PTR_LOOP_00106990 == (pointer_____offset_0x258___)&PTR_LOOP_00106990) {
      ppuVar12 = &PTR_LOOP_00106990;
joined_r0x0010132c:
      if (DAT_001069b8 != (pointer_____offset_0x258___ *)0x0) {
        mutex_lock(&DAT_00106840);
        puVar11 = PTR_LOOP_001069a0;
        if (PTR_LOOP_001069a0 != (pointer_____offset_0x268___)&PTR_LOOP_001069a0) {
          do {
            if (*(long *)(*(pointer_____offset_0x268___ *)(puVar11 + -8) + 8) == 0)
            goto LAB_00101390;
            printk("[tran_touch-INFO]%s %d:try to find %s controller\n","match_tp_controller",0xfc);
            puVar6 = *(pointer_____offset_0x268___ *)(puVar11 + -8);
            puVar9 = *(pointer_____offset_0x258___ *)((long)ppuVar12 + -0x20);
            pcVar3 = strstr(puVar9,*(char **)(puVar6 + 8));
            if (pcVar3 != (char *)0x0) {
              if (puVar6 != (pointer_____offset_0x268___)0x0) {
                plVar7 = *(long **)(puVar6 + 0x20);
                if (*plVar7 == 0) {
                  puVar6 = (pointer_____offset_0x268___)0x0;
                }
                else {
                  iVar2 = 1;
                  plVar10 = plVar7;
                  do {
                    printk("[tran_touch-INFO]%s %d:Check whether the supplier supports %s\n",
                           "check_support_ic",0xc5);
                    __needle = (char *)*plVar10;
                    pcVar3 = strstr(puVar9,__needle);
                    if (pcVar3 != (char *)0x0) {
                      *(char **)puVar6 = __needle;
                      *(undefined4 **)(puVar6 + 0x40) = &g_tran_ts;
                      goto LAB_0010113c;
                    }
                    plVar10 = plVar7 + iVar2;
                    iVar2 = iVar2 + 1;
                  } while (*plVar10 != 0);
                  puVar6 = (pointer_____offset_0x268___)0x0;
                }
              }
LAB_0010113c:
              DAT_001069c0 = puVar6;
            }
            puVar11 = *(pointer_____offset_0x268___ *)puVar11;
          } while (puVar11 != (pointer_____offset_0x268___)&PTR_LOOP_001069a0);
        }
        mutex_unlock(&DAT_00106840);
        if (DAT_001069c0 == (pointer_____offset_0x268___)0x0) {
          printk(&DAT_001086d4,"match_tp_controller",0x109,&local_a8);
        }
        else {
          printk("[tran_touch-INFO]%s %d:start load controller vendor:%s ic:%s\n",
                 "match_tp_controller",0x105,*(undefined8 *)(DAT_001069c0 + 8),
                 *(undefined8 *)DAT_001069c0);
          pcVar5 = (code *)**(undefined8 **)(DAT_001069c0 + 0x30);
          if (2 < ((ulong)(pcVar5 + -0x106110) >> 3 | (long)pcVar5 << 0x3d)) {
            __cfi_slowpath(0x2b3a43e29242445,pcVar5);
          }
          (*pcVar5)();
          iVar2 = wait_for_completion_timeout(&DAT_00106870,2000);
          if (iVar2 == 0) {
            printk(&DAT_00107d6e,"controller_match_work",0x1d9);
            DAT_001069c0 = (pointer_____offset_0x268___)0x0;
          }
          else {
            printk("[tran_touch-INFO]%s %d:load controller success!\n","controller_match_work",0x1de
                  );
            pcVar5 = (code *)**(undefined8 **)(DAT_001069c8 + 8);
            if (1 < ((ulong)(pcVar5 + -0x1060f8) >> 3 | (long)pcVar5 << 0x3d)) {
              __cfi_slowpath(0x4fc348806e209b62,pcVar5);
            }
            (*pcVar5)(&g_tran_ts);
            gesture_init(&g_tran_ts);
            tran_node_init(&g_tran_ts);
          }
        }
        goto LAB_00101390;
      }
    }
    else {
      do {
        ppuVar8 = (pointer_____offset_0x258___ *)((long)ppuVar12 + -0x28);
        printk("[tran_touch-INFO]%s %d:check supplier-%d %s\n","match_tp_controller",0xe3,
               *(undefined4 *)ppuVar8,*(pointer_____offset_0x258___ *)((long)ppuVar12 + -0x20));
        puVar9 = *(pointer_____offset_0x258___ *)((long)ppuVar12 + -0x20);
        pcVar3 = strstr(puVar9,(char *)&local_a8);
        if (pcVar3 != (char *)0x0) {
          uVar1 = *(undefined4 *)ppuVar8;
          uVar4 = 0xe6;
LAB_0010131c:
          printk("[tran_touch-INFO]%s %d:apply supplier-%d %s\n","match_tp_controller",uVar4,uVar1,
                 puVar9);
          DAT_001069b8 = ppuVar8;
          goto joined_r0x0010132c;
        }
        pcVar3 = strstr(puVar9,"any");
        if (pcVar3 != (char *)0x0) {
          uVar1 = *(undefined4 *)ppuVar8;
          uVar4 = 0xea;
          goto LAB_0010131c;
        }
        DAT_001069b8 = (pointer_____offset_0x258___ *)0x0;
        ppuVar12 = (pointer_____offset_0x258___ *)*ppuVar12;
      } while (ppuVar12 != &PTR_LOOP_00106990);
    }
    printk(&DAT_00108f63,"match_tp_controller",0xf3);
  }
  else {
    printk("[tran_touch-INFO]%s %d:Not allow to match controller\n","controller_match_work",0x1d1);
  }
LAB_00101390:
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

