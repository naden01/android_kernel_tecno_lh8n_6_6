// show_fg_coulomb  entry=00102fbc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long show_fg_coulomb(undefined8 param_1,undefined8 param_2,char *param_3)

{
  int iVar1;
  long lVar2;
  undefined *puVar3;
  undefined8 *in_x18;
  long lVar4;
  code *pcVar5;
  undefined8 unaff_x30;
  uint local_4c;
  long local_48;
  
  *in_x18 = unaff_x30;
  local_48 = ___stack_chk_guard;
  local_4c = 0;
  lVar2 = power_supply_get_by_name("mtk-gauge");
  if (lVar2 != 0) {
    lVar2 = power_supply_get_drvdata();
    tran_get_gauge_property_gm = *(long *)(lVar2 + 0xf0);
    if ((tran_get_gauge_property_gm == 0) || (*(char *)(tran_get_gauge_property_gm + 0x3e3) == '\0')
       ) {
      lVar4 = *(long *)(lVar2 + 0x218);
      if (lVar4 != 0) {
        if (*(int *)(lVar4 + 0x90) == 2) {
          mutex_lock(lVar2 + 0x18);
          pcVar5 = *(code **)(lVar4 + 0xa0);
          __cfi_slowpath(0xf2e0eedf66276436,pcVar5);
          (*pcVar5)(lVar2,lVar4 + 0x70,&local_4c);
          mutex_unlock(lVar2 + 0x18);
        }
        else {
          printk(&DAT_001044a9,"tran_get_gauge_property",2);
        }
        goto LAB_00103078;
      }
      puVar3 = &DAT_00103f9f;
    }
    else {
      puVar3 = &DAT_001047db;
    }
    printk(puVar3,"tran_get_gauge_property");
  }
LAB_00103078:
  if (1 < TRAN_THERMAL_LOG) {
    printk(&DAT_00103f52,local_4c);
  }
  iVar1 = sprintf(param_3,"%d\n",(ulong)local_4c);
  if (___stack_chk_guard != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (long)iVar1;
}

