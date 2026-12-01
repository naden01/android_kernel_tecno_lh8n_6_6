// fsm_detect_device  entry=00104990

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fsm_detect_device(long param_1,char param_2)

{
  byte bVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined2 local_2c [2];
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  if (param_1 != 0) {
    bVar1 = *(byte *)(param_1 + 0x2e6) & 0xfd;
    *(undefined8 *)(param_1 + 0x1f0) = 0;
    *(undefined8 *)(param_1 + 0x1f8) = 0;
    *(undefined8 *)(param_1 + 0x200) = 0;
    *(undefined8 *)(param_1 + 0x208) = 0;
    *(undefined8 *)(param_1 + 0x210) = 0;
    *(undefined8 *)(param_1 + 0x218) = 0;
    *(undefined8 *)(param_1 + 0x220) = 0;
    *(undefined8 *)(param_1 + 0x228) = 0;
    *(undefined8 *)(param_1 + 0x230) = 0;
    *(undefined8 *)(param_1 + 0x238) = 0;
    *(undefined8 *)(param_1 + 0x240) = 0;
    *(undefined8 *)(param_1 + 0x248) = 0;
    *(undefined8 *)(param_1 + 0x250) = 0;
    *(undefined8 *)(param_1 + 600) = 0;
    *(undefined8 *)(param_1 + 0x260) = 0;
    *(undefined8 *)(param_1 + 0x268) = 0;
    *(undefined8 *)(param_1 + 0x270) = 0;
    *(undefined8 *)(param_1 + 0x278) = 0;
    *(undefined8 *)(param_1 + 0x280) = 0;
    *(undefined8 *)(param_1 + 0x288) = 0;
    *(byte *)(param_1 + 0x2e6) = bVar1;
    *(undefined8 *)(param_1 + 0x290) = 0;
    if (param_2 == '!') {
      *(byte *)(param_1 + 0x2e6) = bVar1 | 0x80;
      local_2c[0] = 0;
      iVar2 = fsm_i2c_reg_read(param_1,2,local_2c);
      if (iVar2 != 0) {
        local_2c[0] = 0;
        printk(&DAT_0010a0d9,"fsm_reg_read",*(undefined1 *)(param_1 + 0x2c9),2,0,iVar2);
      }
      if ((undefined2 *)(param_1 + 0x2cc) != (undefined2 *)0x0) {
        *(undefined2 *)(param_1 + 0x2cc) = local_2c[0];
      }
      PTR_s_fs15xx_fsm_00108c28 = s_fs1599_fsm_001097c2;
      *(code **)(param_1 + 0x238) = __typeid__ZTSFiP7fsm_deviE_global_addr;
      *(code **)(param_1 + 0x220) = fs15xx_start_up_cfi_jt;
      *(code **)(param_1 + 0x1f0) = __typeid__ZTSFiP7fsm_devE_global_addr;
      *(code **)(param_1 + 0x240) = fs15xx_shut_down_cfi_jt;
      uVar3 = 0;
      DAT_00108be0 = DAT_00108be0 & 0xffffff7f | 0x10000;
      goto LAB_00104ac4;
    }
    printk(&DAT_001091fa,"fsm_detect_device",*(undefined1 *)(param_1 + 0x2c9));
  }
  uVar3 = 0xffffffea;
LAB_00104ac4:
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

