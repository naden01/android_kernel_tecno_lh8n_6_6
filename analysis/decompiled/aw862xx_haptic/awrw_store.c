// awrw_store  entry=00111788

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 awrw_store(long param_1,undefined8 param_2,char *param_3,undefined8 param_4)

{
  byte bVar1;
  undefined1 uVar2;
  code *pcVar3;
  int iVar4;
  int iVar5;
  size_t sVar6;
  undefined1 *puVar7;
  undefined *puVar8;
  undefined8 uVar9;
  char *pcVar10;
  undefined8 *in_x18;
  long lVar11;
  long lVar12;
  undefined8 unaff_x30;
  undefined4 local_8c;
  uint local_88 [4];
  ulong local_78;
  undefined4 *local_70;
  undefined1 local_68 [8];
  long local_60;
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  local_88[2] = 0;
  local_88[0] = 0;
  local_88[1] = 0;
  lVar12 = *(long *)(param_1 + 0x98);
  iVar4 = sscanf(param_3,"%x %x %x",local_88,(uint *)((ulong)local_88 | 4),local_88 + 2);
  if (iVar4 == 3) {
    if (local_88[1] != 0) {
      *(char *)(lVar12 + 0x2e0) = (char)local_88[0];
      *(char *)(lVar12 + 0x2e1) = (char)local_88[1];
      *(char *)(lVar12 + 0x2e2) = (char)local_88[2];
      mutex_lock(lVar12 + 0x210);
      if (*(char *)(lVar12 + 0x2e0) == '\x01') {
        local_8c = CONCAT31(local_8c._1_3_,*(undefined1 *)(lVar12 + 0x2e2));
        lVar11 = *(long *)(lVar12 + 0x2c0);
        local_70 = &local_8c;
        local_78 = CONCAT62(0x10000,*(undefined2 *)(lVar11 + 2));
        local_60 = lVar12 + 0x2e3;
        local_68[5] = 0;
        local_68[4] = *(byte *)(lVar12 + 0x2e1);
        local_68._0_4_ = 0x10000;
        local_68 = (undefined1  [8])
                   CONCAT62((uint6)local_68._0_6_ >> 0x10,*(undefined2 *)(lVar11 + 2));
        iVar4 = i2c_transfer(*(undefined8 *)(lVar11 + 0x18),&local_78,2);
        if (iVar4 < 0) {
          printk(&DAT_0011a4f1,"haptic_nv",0x6b,"haptic_nv_i2c_reads",(undefined1)local_8c);
        }
        else if (iVar4 != 2) {
          printk(&DAT_0011a298,"haptic_nv",0x6f,"haptic_nv_i2c_reads",(undefined1)local_8c);
        }
      }
      else {
        if (*(char *)(lVar12 + 0x2e0) == '\0') {
          bVar1 = *(byte *)(lVar12 + 0x2e1);
          local_78 = local_78 & 0xffffff0000000000;
          local_8c = 0;
          sVar6 = strlen(param_3);
          iVar4 = (int)sVar6 + -0xf;
          if (-1 < iVar4) {
            if (bVar1 != 0) {
              lVar11 = 0;
              puVar7 = (undefined1 *)(lVar12 + 0x2e3);
              do {
                if (iVar4 < (int)lVar11 + 5) {
                  puVar8 = &DAT_0011a6ea;
                  pcVar10 = "parse_awrw_data";
                  uVar9 = 0x4c4;
                  goto LAB_00111ae4;
                }
                local_78 = CONCAT44((int)(local_78 >> 0x20),*(undefined4 *)(param_3 + lVar11 + 0xf))
                           & 0xffffff00ffffffff;
                iVar5 = kstrtouint(&local_78,0,&local_8c);
                if (iVar5 < 0) {
                  puVar8 = &DAT_001185f7;
                  pcVar10 = "parse_awrw_data";
                  uVar9 = 0x4cb;
                  goto LAB_00111ae4;
                }
                if (lVar11 == 0x44c) {
                    /* WARNING: Does not return */
                  pcVar3 = (code *)SoftwareBreakpoint(0x5512,0x111af0);
                  (*pcVar3)();
                }
                lVar11 = lVar11 + 5;
                *puVar7 = (char)local_8c;
                puVar7 = puVar7 + 1;
              } while ((ulong)bVar1 * 5 != lVar11);
            }
            bVar1 = *(byte *)(lVar12 + 0x2e1);
            uVar2 = *(undefined1 *)(lVar12 + 0x2e2);
            lVar11 = (ulong)bVar1 + 1;
            puVar7 = (undefined1 *)__kmalloc(lVar11,0xcc0);
            *puVar7 = uVar2;
            memcpy(puVar7 + 1,(void *)(lVar12 + 0x2e3),(ulong)bVar1);
            iVar4 = i2c_transfer_buffer_flags(*(undefined8 *)(lVar12 + 0x2c0),puVar7,lVar11,0);
            if (iVar4 < 0) {
              printk(&DAT_00118375,"haptic_nv",0x81,"haptic_nv_i2c_writes",uVar2);
            }
            kfree(puVar7);
            goto LAB_00111968;
          }
          puVar8 = &DAT_0011a6ea;
          pcVar10 = "parse_awrw_data";
          uVar9 = 0x4be;
        }
        else {
          puVar8 = &DAT_001173be;
          pcVar10 = "awrw_store";
          uVar9 = 0x8aa;
        }
LAB_00111ae4:
        printk(puVar8,"haptic_nv",uVar9,pcVar10);
      }
LAB_00111968:
      mutex_unlock(lVar12 + 0x210);
      goto LAB_00111970;
    }
    puVar8 = &DAT_001185d1;
    uVar9 = 0x892;
  }
  else {
    puVar8 = &DAT_0011ad82;
    uVar9 = 0x8af;
  }
  printk(puVar8,"haptic_nv",uVar9,"awrw_store");
LAB_00111970:
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_4;
}

