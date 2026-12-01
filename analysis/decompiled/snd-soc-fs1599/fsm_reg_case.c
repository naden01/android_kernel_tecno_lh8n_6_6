// fsm_reg_case  entry=00101180

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_reg_case(long param_1,ushort *param_2)

{
  bool bVar1;
  ushort uVar2;
  uint uVar3;
  undefined8 uVar4;
  int iVar5;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  ushort local_3c [2];
  long local_38;
  
  *in_x18 = unaff_x30;
  uVar4 = 0xffffffea;
  local_38 = ___stack_chk_guard;
  local_3c[0] = 0;
  if ((param_1 != 0) && (param_2 != (ushort *)0x0)) {
    if (*param_2 >> 0xc == 2) {
      uVar2 = param_2[1];
      if ((short)uVar2 < 0) {
        printk(&DAT_001099fe,"fsm_reg_case",*(undefined1 *)(param_1 + 0x2c9),
               (uint)(int)(short)uVar2 >> 0xc & 0xf);
        uVar4 = 0xffffffea;
      }
      else {
        iVar5 = 0x22;
        do {
          usleep_range(1000,0x3e9);
          uVar4 = fsm_reg_multiread(param_1,(char)*param_2,local_3c);
          uVar3 = (uint)(local_3c[0] >> ((ulong)(param_2[1] >> 8) & 0xf)) &
                  -2 << (ulong)(uVar2 >> 0xc);
          local_3c[0] = (ushort)uVar3;
          if (uVar3 == (param_2[1] & 0xff)) break;
          bVar1 = iVar5 != 0;
          iVar5 = iVar5 + -1;
        } while (bVar1);
      }
    }
    else {
      if ((*param_2 >> 0xc == 1) && (param_2[1] != 0)) {
        uVar3 = (uint)param_2[1] * 1000;
        usleep_range(uVar3,uVar3 | 1);
      }
      uVar4 = 0;
    }
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}

