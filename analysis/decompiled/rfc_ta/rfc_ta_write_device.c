// rfc_ta_write_device  entry=001023b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rfc_ta_write_device(long param_1,undefined1 param_2,uint param_3,void *param_4)

{
  undefined1 uVar1;
  uint uVar2;
  ulong uVar3;
  undefined8 uVar4;
  undefined8 *in_x18;
  int iVar5;
  undefined8 *puVar6;
  undefined8 unaff_x30;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  long local_70;
  
  *in_x18 = unaff_x30;
  local_70 = ___stack_chk_guard;
  puVar6 = *(undefined8 **)(param_1 + 0xb8);
  local_80 = 0;
  uStack_78 = 0;
  local_90 = 0;
  uStack_88 = 0;
  local_a0 = 0;
  uStack_98 = 0;
  local_b0 = 0;
  uStack_a8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  local_d0 = 0;
  uStack_c8 = 0;
  local_e0 = 0;
  uStack_d8 = 0;
  local_f0 = 0;
  uStack_e8 = 0;
  local_100 = 0;
  uStack_f8 = 0;
  local_110 = 0;
  uStack_108 = 0;
  local_120 = 0;
  uStack_118 = 0;
  local_130 = 0;
  uStack_128 = 0;
  local_140 = 0;
  uStack_138 = 0;
  local_150 = 0;
  uStack_148 = 0;
  local_160 = 0;
  uStack_158 = 0;
  local_170 = 0;
  uStack_168 = 0;
  if (*(int *)(puVar6 + 0x37) == 1) {
    uVar2 = 0;
  }
  else {
    pm_stay_awake(*puVar6);
    mutex_lock(puVar6 + 0xc);
    iVar5 = 0;
    while (uVar3 = rfc_ta_can_communicate(puVar6), (uVar3 & 1) != 0) {
      uVar4 = get_charger_by_name("primary_dvchg");
      charger_dev_i2c_trans(uVar4,1);
      local_170._0_2_ = CONCAT11((char)param_3,param_2);
      memcpy((void *)((ulong)&local_170 | 2),param_4,(ulong)param_3);
      uVar1 = crc8(&rfc_ta_i2c_probe___key_3,&local_170,(ulong)(param_3 + 2),0);
      *(undefined1 *)((long)&local_170 + (ulong)(param_3 + 2)) = uVar1;
      uVar2 = i2c_transfer_buffer_flags(param_1,&local_170,param_3 + 3,0);
      if ((int)uVar2 < 0) {
        iVar5 = iVar5 + 1;
        msleep(10);
        _dev_err(*puVar6,"%s ret=%d\n","rfc_ta_write_device",uVar2);
      }
      uVar4 = get_charger_by_name("primary_dvchg");
      charger_dev_i2c_trans(uVar4,0);
      if ((-1 < (int)uVar2) || (4 < iVar5)) goto LAB_0010256c;
    }
    _dev_err(*puVar6,"%s %d\n","rfc_ta_write_device",0xf2);
    uVar2 = 0xffffffea;
LAB_0010256c:
    usleep_range(800,800);
    mutex_unlock(puVar6 + 0xc);
    pm_relax(*puVar6);
    uVar2 = uVar2 & (int)uVar2 >> 0x1f;
  }
  if (___stack_chk_guard != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

