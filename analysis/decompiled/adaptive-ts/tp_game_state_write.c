// tp_game_state_write  entry=001047c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tp_game_state_write(undefined8 param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  int iVar2;
  uint uVar3;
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
    iVar2 = _copy_from_user_137(local_40,param_2,1);
    if (iVar2 == 0) {
      iVar2 = sscanf(local_40,"%d",&local_3c);
      if (iVar2 != 1) {
        printk(&DAT_001091d0,"tp_game_state_write",0x24f,iVar2);
      }
      uVar3 = local_3c;
      if (1 < (int)local_3c) {
        printk(&DAT_001084e1,"tp_game_state_write",0x253);
        uVar3 = local_3c & 0xff;
      }
      DAT_001067fc = (undefined1)uVar3;
      printk("[tran_touch-INFO]%s %d:tp_game_state_write val = %d\n","tp_game_state_write",0x259,
             uVar3 & 0xff);
      pcVar4 = *(code **)(*(long *)(lVar1 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar4);
      (*pcVar4)(0x66,uVar3 & 0xff);
    }
    else {
      printk(&DAT_001084b1,"tp_game_state_write",0x249);
      param_3 = -1;
    }
  }
  else {
    printk(&DAT_0010847b,"tp_game_state_write",0x243,param_3);
    param_3 = -0x16;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

