// aw22xxx_irq  entry=00101b4c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 aw22xxx_irq(undefined8 param_1,undefined8 param_2)

{
  byte bVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  byte local_48 [4];
  byte local_44 [4];
  byte local_40 [4];
  byte local_3c [4];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48[0] = 0;
  printk(&DAT_00105385,"aw22xxx_irq");
  aw22xxx_i2c_read(param_2,10,local_48);
  bVar1 = local_48[0];
  printk(&DAT_00105a28,"aw22xxx_irq",local_48[0]);
  if ((bVar1 & 1) != 0) {
    printk(&DAT_00105dfe,"aw22xxx_irq");
    aw22xxx_i2c_write(param_2,0xff,0);
    local_44[0] = 0;
    aw22xxx_i2c_read(param_2,4,local_44);
    aw22xxx_i2c_write(param_2,4,local_44[0] & 0xfd);
    local_40[0] = 0;
    aw22xxx_i2c_read(param_2,4,local_40);
    aw22xxx_i2c_write(param_2,4,local_40[0] & 0xfe);
    local_3c[0] = 0;
    aw22xxx_i2c_read(param_2,2,local_3c);
    aw22xxx_i2c_write(param_2,2,local_3c[0] & 0xfe);
    msleep(2);
    printk(&DAT_001054d4,"aw22xxx_irq");
  }
  printk(&DAT_00105493,"aw22xxx_irq");
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}

