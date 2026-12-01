// aw22xxx_task_work  entry=00101eb8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aw22xxx_task_work(long param_1)

{
  byte bVar1;
  undefined8 *in_x18;
  long lVar2;
  undefined8 unaff_x30;
  byte local_3c [4];
  byte local_38 [4];
  byte local_34 [4];
  byte local_30 [4];
  byte local_2c [4];
  long local_28;
  
  *in_x18 = unaff_x30;
  lVar2 = param_1 + -0x1e8;
  local_28 = ___stack_chk_guard;
  printk(&DAT_00105385,"aw22xxx_task_work");
  aw22xxx_i2c_write(lVar2,5,0xff);
  local_3c[0] = 0;
  aw22xxx_i2c_read(lVar2,4,local_3c);
  aw22xxx_i2c_write(lVar2,4,local_3c[0] & 0xfd);
  local_38[0] = 0;
  aw22xxx_i2c_read(lVar2,2,local_38);
  aw22xxx_i2c_write(lVar2,2,local_38[0] & 0xfe);
  msleep(2);
  if (*(char *)(param_1 + 0x11c) != '\0') {
    local_34[0] = 0;
    aw22xxx_i2c_read(lVar2,2,local_34);
    aw22xxx_i2c_write(lVar2,2,local_34[0] | 1);
    msleep(2);
    local_30[0] = 0;
    aw22xxx_i2c_read(lVar2,4,local_30);
    aw22xxx_i2c_write(lVar2,4,local_30[0] | 1);
    bVar1 = *(byte *)(param_1 + 0x114);
    if (0xe < bVar1) {
      bVar1 = 0xf;
    }
    aw22xxx_i2c_write(lVar2,0xff,0);
    aw22xxx_i2c_write(lVar2,0xb,bVar1);
    aw22xxx_i2c_write(lVar2,0x21,0xe1);
    aw22xxx_i2c_write(lVar2,0x22,0);
    aw22xxx_i2c_write(lVar2,0x20,2);
    aw22xxx_i2c_write(lVar2,0x23,0x3d);
    aw22xxx_i2c_write(lVar2,0x20,0);
    aw22xxx_i2c_write(lVar2,5,*(undefined1 *)(param_1 + 0x11c));
    aw22xxx_i2c_write(lVar2,6,*(undefined1 *)(param_1 + 0x11d));
    local_2c[0] = 0;
    aw22xxx_i2c_read(lVar2,4,local_2c);
    aw22xxx_i2c_write(lVar2,4,local_2c[0] | 2);
  }
  if (___stack_chk_guard != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

