// fsm_i2c_bulkwrite  entry=001082bc

undefined8 fsm_i2c_bulkwrite(long *param_1,undefined1 param_2,void *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  undefined1 *puVar4;
  undefined8 *in_x18;
  byte bVar5;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  if (param_1 == (long *)0x0) {
    uVar3 = 0xffffffea;
  }
  else {
    uVar3 = 0xffffffea;
    if ((param_3 != (void *)0x0) && (*param_1 != 0)) {
      iVar1 = param_4 + 1;
      puVar4 = (undefined1 *)__kmalloc((long)iVar1,0xdc0);
      if (puVar4 == (undefined1 *)0x0) {
        printk(&DAT_00109ce8,"fsm_i2c_bulkwrite");
        uVar3 = 0xfffffff4;
      }
      else {
        *puVar4 = param_2;
        memcpy(puVar4 + 1,param_3,(long)param_4);
        bVar5 = 0;
        do {
          mutex_lock(param_1 + 0x37);
          iVar2 = i2c_transfer_buffer_flags(*param_1,puVar4,iVar1,0);
          mutex_unlock(param_1 + 0x37);
          if (iVar2 < 0) {
            usleep_range(5000,0x1389);
            bVar5 = bVar5 + 1;
          }
          else if (iVar2 == iVar1) {
            kfree(puVar4);
            goto LAB_001083d8;
          }
        } while ((iVar2 != iVar1) && (bVar5 < 5));
        kfree(puVar4);
        if (iVar2 == iVar1) {
LAB_001083d8:
          uVar3 = 0;
        }
        else {
          printk(&DAT_00109b8f,"fsm_i2c_bulkwrite",param_2,iVar2);
          uVar3 = 0xfffffffb;
        }
      }
    }
  }
  return uVar3;
}

