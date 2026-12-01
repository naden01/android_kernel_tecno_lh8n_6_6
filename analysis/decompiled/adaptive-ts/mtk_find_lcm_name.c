// mtk_find_lcm_name  entry=00105b20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 mtk_find_lcm_name(char *param_1)

{
  long lVar1;
  int iVar2;
  long lVar3;
  char *pcVar4;
  size_t sVar5;
  char cVar6;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char *local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  if (param_1 != (char *)0x0) {
    local_30 = (char *)0x0;
    lVar3 = of_find_node_opts_by_path("/chosen",0);
    if (lVar3 == 0) {
      printk("[tran_touch-INFO]%s %d:Can\'t get the /chosen\n","get_bootargs",0xdc);
    }
    else {
      iVar2 = of_property_read_string(lVar3,"touch,lcm_name",&local_30);
      pcVar4 = local_30;
      if (iVar2 < 0) {
        printk("[tran_touch-INFO]%s %d:Can\'t get the touch,ret=%d\n","get_bootargs",0xe2,iVar2);
        iVar2 = of_property_read_string(lVar3,"bootargs",&local_30);
        if (iVar2 < 0) {
          printk("[tran_touch-INFO]%s %d:Can\'t get the bootargs\n","get_bootargs",0xeb);
        }
        else {
          pcVar4 = strstr(local_30,"lcm_name=");
          if (pcVar4 != (char *)0x0) {
            cVar6 = pcVar4[9];
            if (cVar6 != ' ') {
              lVar3 = 0;
              do {
                lVar1 = lVar3 + 1;
                param_1[lVar3] = cVar6;
                if (0x3e < (uint)lVar3) break;
                cVar6 = pcVar4[lVar3 + 10];
                lVar3 = lVar1;
              } while (cVar6 != ' ');
              param_1 = param_1 + lVar1;
            }
            *param_1 = '\0';
          }
        }
      }
      else {
        strcpy(param_1,local_30);
        sVar5 = strlen(pcVar4);
        printk("[tran_touch-INFO]%s %d:get lcm_name: %s  len:%d\n","get_bootargs",0xe5,pcVar4,sVar5)
        ;
      }
    }
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}

