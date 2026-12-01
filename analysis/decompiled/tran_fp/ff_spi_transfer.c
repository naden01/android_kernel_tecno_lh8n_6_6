// ff_spi_transfer  entry=0010caac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 ff_spi_transfer(ushort *param_1)

{
  ushort uVar1;
  undefined8 extraout_x1;
  code *pcVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_38;
  undefined2 local_30;
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  pcVar2 = *(code **)(g_tran_fp_datap + 0x340);
  if (pcVar2 != __typeid__ZTSFiP12tran_fp_datajjE_global_addr) {
    __cfi_slowpath(0xe4a4acbb66f7559b,pcVar2);
  }
  (*pcVar2)(g_tran_fp_datap,5000,2000);
  local_30 = 0;
  local_38 = 0xfc;
  tran_fp_spi_transfer
            (&tran_chip_config,extraout_x1,&local_38,0,1,(ulong)&local_38 | 2,(ulong)&local_38 | 4,2
            );
  uVar1 = local_38._4_2_;
  printk(&DAT_00113d85,"ff_spi_transfer",0x49,local_38._4_2_ & 0xff,local_38._4_2_ >> 8);
  *param_1 = uVar1;
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}

