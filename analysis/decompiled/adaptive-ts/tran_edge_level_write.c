// tran_edge_level_write  entry=00103188

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tran_edge_level_write(undefined8 param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  undefined8 *in_x18;
  code *pcVar4;
  undefined8 unaff_x30;
  char local_40 [4];
  uint local_3c;
  long local_38;
  
  *in_x18 = unaff_x30;
  lVar1 = DAT_001069c0;
  local_38 = ___stack_chk_guard;
  local_3c = 0;
  local_40[0] = '0';
  local_40[1] = '\0';
  if (param_3 - 1U < 2) {
    iVar3 = _copy_from_user_137(local_40,param_2,1);
    if (iVar3 == 0) {
      iVar3 = sscanf(local_40,"%d",&local_3c);
      uVar2 = local_3c;
      if ((local_3c < 4) && (local_3c != 1)) {
        printk("[tran_touch-INFO]%s %d:tran_edge_level = %d\n","tran_edge_level_write",0x2a8,
               local_3c);
        DAT_0010673c = (undefined1)uVar2;
        if (DAT_00106748 == 10) {
          pcVar4 = *(code **)(*(long *)(lVar1 + 0x30) + 0x18);
          __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar4);
          (*pcVar4)(0x6b,uVar2);
        }
        else {
          printk(&DAT_0010895e,"tran_edge_level_write",0x2ac);
        }
      }
      else {
        printk(&DAT_001092f9,"tran_edge_level_write",0x2a3,iVar3,local_3c);
        param_3 = -0x16;
      }
    }
    else {
      printk(&DAT_001084b1,"tran_edge_level_write",0x29d);
      param_3 = -1;
    }
  }
  else {
    printk(&DAT_0010847b,"tran_edge_level_write",0x297,param_3);
    param_3 = -0x16;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

