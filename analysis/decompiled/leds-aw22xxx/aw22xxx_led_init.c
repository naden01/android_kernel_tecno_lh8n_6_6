// aw22xxx_led_init  entry=00102e54

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw22xxx_led_init(long param_1)

{
  code *pcVar1;
  byte bVar2;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_30 [4];
  byte local_2c [4];
  long local_28;
  
  *in_x18 = unaff_x30;
  local_28 = ___stack_chk_guard;
  printk(&DAT_00105385,"aw22xxx_led_init");
  aw22xxx_i2c_write(param_1,1,0x55);
  msleep(2);
  local_30[0] = 0;
  aw22xxx_i2c_read(param_1,2,local_30);
  aw22xxx_i2c_write(param_1,2,local_30[0] | 1);
  msleep(2);
  if (0xc < *(uint *)(param_1 + 0x2fc)) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x102f90);
    (*pcVar1)();
  }
  bVar2 = (&aw22xxx_imax_code)[*(uint *)(param_1 + 0x2fc)];
  if (0xe < bVar2) {
    bVar2 = 0xf;
  }
  aw22xxx_i2c_write(param_1,0xff,0);
  aw22xxx_i2c_write(param_1,0xb,bVar2);
  local_2c[0] = 0;
  aw22xxx_i2c_read(param_1,2,local_2c);
  aw22xxx_i2c_write(param_1,2,local_2c[0] & 0xfe);
  msleep(2);
  printk(&DAT_00105361,"aw22xxx_led_init");
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

