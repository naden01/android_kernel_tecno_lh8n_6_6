// gesture_data_write  entry=00102558

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 gesture_data_write(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined1 *puVar1;
  long lVar2;
  undefined1 *puVar3;
  long lVar4;
  ulong uVar5;
  uint uVar6;
  char cVar7;
  code *pcVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  int iVar25;
  int iVar26;
  int iVar27;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  char local_5c [4];
  long local_58;
  
  *in_x18 = unaff_x30;
  local_58 = ___stack_chk_guard;
  builtin_strncpy(local_5c,"000",4);
  iVar25 = _copy_from_user(local_5c);
  if (iVar25 == 0) {
    cVar7 = local_5c[2];
    iVar25 = (uint)(local_5c[2] != '2') << 1;
    if (local_5c[2] == '1') {
      iVar25 = 1;
    }
    iVar26 = strncmp(local_5c,&gesture_maps,2);
    puVar1 = &gesture_maps;
    if (iVar26 != 0) {
      puVar1 = (undefined1 *)0x0;
    }
    iVar27 = strncmp(local_5c,&DAT_00106b6c,2);
    bVar9 = iVar27 != 0;
    puVar3 = &DAT_00106b6c;
    if (bVar9) {
      puVar3 = puVar1;
    }
    lVar2 = 0xc;
    if (bVar9) {
      lVar2 = 0;
    }
    iVar27 = strncmp(local_5c,&DAT_00106b78,2);
    bVar10 = iVar27 != 0;
    puVar1 = &DAT_00106b78;
    if (bVar10) {
      puVar1 = puVar3;
    }
    lVar4 = 0x18;
    if (bVar10) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106b84,2);
    bVar11 = iVar27 != 0;
    puVar3 = &DAT_00106b84;
    if (bVar11) {
      puVar3 = puVar1;
    }
    lVar2 = 0x24;
    if (bVar11) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106b90,2);
    bVar12 = iVar27 != 0;
    puVar1 = &DAT_00106b90;
    if (bVar12) {
      puVar1 = puVar3;
    }
    lVar4 = 0x30;
    if (bVar12) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106b9c,2);
    bVar13 = iVar27 != 0;
    puVar3 = &DAT_00106b9c;
    if (bVar13) {
      puVar3 = puVar1;
    }
    lVar2 = 0x3c;
    if (bVar13) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106ba8,2);
    bVar14 = iVar27 != 0;
    puVar1 = &DAT_00106ba8;
    if (bVar14) {
      puVar1 = puVar3;
    }
    lVar4 = 0x48;
    if (bVar14) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bb4,2);
    bVar15 = iVar27 != 0;
    puVar3 = &DAT_00106bb4;
    if (bVar15) {
      puVar3 = puVar1;
    }
    lVar2 = 0x54;
    if (bVar15) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bc0,2);
    bVar16 = iVar27 != 0;
    puVar1 = &DAT_00106bc0;
    if (bVar16) {
      puVar1 = puVar3;
    }
    lVar4 = 0x60;
    if (bVar16) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bcc,2);
    bVar17 = iVar27 != 0;
    puVar3 = &DAT_00106bcc;
    if (bVar17) {
      puVar3 = puVar1;
    }
    lVar2 = 0x6c;
    if (bVar17) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bd8,2);
    bVar18 = iVar27 != 0;
    puVar1 = &DAT_00106bd8;
    if (bVar18) {
      puVar1 = puVar3;
    }
    lVar4 = 0x78;
    if (bVar18) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106be4,2);
    bVar19 = iVar27 != 0;
    puVar3 = &DAT_00106be4;
    if (bVar19) {
      puVar3 = puVar1;
    }
    lVar2 = 0x84;
    if (bVar19) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bf0,2);
    bVar20 = iVar27 != 0;
    puVar1 = &DAT_00106bf0;
    if (bVar20) {
      puVar1 = puVar3;
    }
    lVar4 = 0x90;
    if (bVar20) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106bfc,2);
    bVar21 = iVar27 != 0;
    puVar3 = &DAT_00106bfc;
    if (bVar21) {
      puVar3 = puVar1;
    }
    lVar2 = 0x9c;
    if (bVar21) {
      lVar2 = lVar4;
    }
    iVar27 = strncmp(local_5c,&DAT_00106c08,2);
    bVar22 = iVar27 != 0;
    puVar1 = &DAT_00106c08;
    if (bVar22) {
      puVar1 = puVar3;
    }
    lVar4 = 0xa8;
    if (bVar22) {
      lVar4 = lVar2;
    }
    iVar27 = strncmp(local_5c,&DAT_00106c14,2);
    bVar23 = iVar27 != 0;
    lVar2 = 0xb4;
    if (bVar23) {
      lVar2 = lVar4;
    }
    puVar3 = &DAT_00106c14;
    if (bVar23) {
      puVar3 = puVar1;
    }
    iVar27 = strncmp(local_5c,&DAT_00106c20,2);
    bVar24 = iVar27 != 0;
    lVar4 = 0xc0;
    if (bVar24) {
      lVar4 = lVar2;
    }
    puVar1 = &DAT_00106c20;
    if (bVar24) {
      puVar1 = puVar3;
    }
    uVar5 = 0xcc;
    if (bVar24 && (bVar23 &&
                  (bVar22 &&
                  (bVar21 &&
                  (bVar20 &&
                  (bVar19 &&
                  (bVar18 &&
                  (bVar17 &&
                  (bVar16 &&
                  (bVar15 &&
                  (bVar14 && (bVar13 && (bVar12 && (bVar11 && (bVar10 && (bVar9 && iVar26 != 0))))))
                  )))))))))) {
      uVar5 = 0;
    }
    if ((puVar1 != (undefined1 *)0x0) && (iVar25 != 2)) {
      if (uVar5 <= lVar4 + 4U) goto LAB_001029c0;
      if (puVar1[4] != '\0') {
        printk("[tran_touch-INFO]%s %d:gesture_data_write code1[%x] enable[%d]\n",
               "gesture_data_write",0xdd,puVar1[4],iVar25);
        if ((uVar5 < lVar4 + 8U) || (uVar5 - (lVar4 + 8U) < 4)) {
LAB_001029c0:
                    /* WARNING: Does not return */
          pcVar8 = (code *)SoftwareBreakpoint(1,0x1029c4);
          (*pcVar8)();
        }
        uVar6 = *(uint *)(puVar1 + 8);
        if ((uVar6 < 5) && ((0x1bU >> (ulong)(uVar6 & 0x1f) & 1) != 0)) {
          *(int *)(&PTR_gesturedouble_enabled_00109ca0)[(int)uVar6] = iVar25;
        }
        if (uVar5 <= lVar4 + 3U) goto LAB_001029c0;
        puVar1[3] = iVar25 != 0;
        goto LAB_00102910;
      }
    }
    printk(&DAT_001075fd,"gesture_data_write",0xd9,local_5c[0],local_5c[1],cVar7);
  }
  else {
    printk(&DAT_00108554,"gesture_data_write",0xd2);
  }
  param_3 = 0xffffffffffffffff;
LAB_00102910:
  if (___stack_chk_guard != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return param_3;
}

