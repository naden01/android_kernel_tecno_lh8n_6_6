// slf_write_reg  entry=0010e73c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int slf_write_reg(undefined8 param_1,undefined1 param_2,undefined8 param_3)

{
  int iVar1;
  ulong uVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 ****local_d0;
  undefined8 ****ppppuStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 ****local_b0;
  undefined8 ****local_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 ****local_58;
  undefined8 ****local_50;
  undefined8 uStack_48;
  undefined1 local_40;
  undefined1 local_3f;
  undefined1 local_3e;
  undefined1 local_3d;
  undefined1 local_3c;
  undefined1 local_3b;
  long local_38;
  
  *in_x18 = unaff_x30;
  local_3c = (undefined1)((ulong)param_3 >> 0x10);
  local_38 = ___stack_chk_guard;
  local_3d = (undefined1)((ulong)param_3 >> 8);
  local_3f = 0xff;
  local_3b = (undefined1)((ulong)param_3 >> 0x18);
  local_3e = (undefined1)param_3;
  local_c0 = 0;
  uStack_b8 = 0;
  local_d0 = (undefined8 ****)0x0;
  ppppuStack_c8 = (undefined8 ****)0x0;
  *(undefined8 *)(*(long *)(g_tran_fp_datap + 8) + 0x3a8) = param_1;
  local_58 = &local_58;
  uStack_48 = 0;
  local_60 = 0;
  local_70 = 0;
  uStack_68 = 0;
  local_80 = 0;
  uStack_78 = 0;
  local_90 = 0;
  uStack_88 = 0;
  local_a0 = 0;
  uStack_98 = 0;
  local_b0 = &local_b0;
  local_a8 = &local_b0;
  local_50 = local_58;
  local_40 = param_2;
  uVar2 = __list_add_valid(&local_d0,&local_b0,&local_b0);
  if ((uVar2 & 1) != 0) {
    local_d0 = &local_b0;
    ppppuStack_c8 = &local_b0;
    local_b0 = &local_d0;
    local_a8 = &local_d0;
  }
  iVar1 = spi_sync(*(undefined8 *)(g_tran_fp_datap + 8),&local_b0);
  if (iVar1 < 0) {
    printk(&DAT_00119249,"slf_write_reg",0x94,iVar1);
  }
  else {
    iVar1 = 6;
  }
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}

