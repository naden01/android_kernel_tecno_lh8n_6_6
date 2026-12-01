// tran_selftest_read  entry=00104e94

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long tran_selftest_read(undefined8 param_1,undefined8 param_2,undefined8 param_3,long *param_4)

{
  int iVar1;
  char *param0;
  char *param2;
  char *param3;
  undefined8 *in_x18;
  code *pcVar2;
  long lVar3;
  undefined8 unaff_x30;
  char local_78 [7];
  char cStack_71;
  char acStack_70 [8];
  char local_68 [8];
  char acStack_60 [8];
  char local_58 [7];
  char cStack_51;
  char acStack_50 [8];
  char local_48 [8];
  char acStack_40 [8];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48[0] = s_Short_Test_PASS_00108b68[0];
  local_48[1] = s_Short_Test_PASS_00108b68[1];
  local_48[2] = s_Short_Test_PASS_00108b68[2];
  local_48[3] = s_Short_Test_PASS_00108b68[3];
  local_48[4] = s_Short_Test_PASS_00108b68[4];
  local_48[5] = s_Short_Test_PASS_00108b68[5];
  local_48[6] = s_Short_Test_PASS_00108b68[6];
  local_48[7] = s_Short_Test_PASS_00108b68[7];
  acStack_40[0] = s_Short_Test_PASS_00108b68[8];
  acStack_40[1] = s_Short_Test_PASS_00108b68[9];
  acStack_40[2] = s_Short_Test_PASS_00108b68[10];
  acStack_40[3] = s_Short_Test_PASS_00108b68[0xb];
  acStack_40[4] = s_Short_Test_PASS_00108b68[0xc];
  acStack_40[5] = s_Short_Test_PASS_00108b68[0xd];
  acStack_40[6] = s_Short_Test_PASS_00108b68[0xe];
  acStack_40[7] = s_Short_Test_PASS_00108b68[0xf];
  local_58[0] = s_Open_Test_PASS_00106f0e[0];
  local_58[1] = s_Open_Test_PASS_00106f0e[1];
  local_58[2] = s_Open_Test_PASS_00106f0e[2];
  local_58[3] = s_Open_Test_PASS_00106f0e[3];
  local_58[4] = s_Open_Test_PASS_00106f0e[4];
  local_58[5] = s_Open_Test_PASS_00106f0e[5];
  local_58[6] = s_Open_Test_PASS_00106f0e[6];
  cStack_51 = s_Open_Test_PASS_00106f0e[7];
  acStack_50[0] = s_Open_Test_PASS_00106f0e[8];
  acStack_50[1] = s_Open_Test_PASS_00106f0e[9];
  acStack_50[2] = s_Open_Test_PASS_00106f0e[10];
  acStack_50[3] = s_Open_Test_PASS_00106f0e[0xb];
  acStack_50[4] = s_Open_Test_PASS_00106f0e[0xc];
  acStack_50[5] = s_Open_Test_PASS_00106f0e[0xd];
  acStack_50[6] = s_Open_Test_PASS_00106f0e[0xe];
  local_68[0] = s_Short_Test_FAIL_00107b9a[0];
  local_68[1] = s_Short_Test_FAIL_00107b9a[1];
  local_68[2] = s_Short_Test_FAIL_00107b9a[2];
  local_68[3] = s_Short_Test_FAIL_00107b9a[3];
  local_68[4] = s_Short_Test_FAIL_00107b9a[4];
  local_68[5] = s_Short_Test_FAIL_00107b9a[5];
  local_68[6] = s_Short_Test_FAIL_00107b9a[6];
  local_68[7] = s_Short_Test_FAIL_00107b9a[7];
  acStack_60[0] = s_Short_Test_FAIL_00107b9a[8];
  acStack_60[1] = s_Short_Test_FAIL_00107b9a[9];
  acStack_60[2] = s_Short_Test_FAIL_00107b9a[10];
  acStack_60[3] = s_Short_Test_FAIL_00107b9a[0xb];
  acStack_60[4] = s_Short_Test_FAIL_00107b9a[0xc];
  acStack_60[5] = s_Short_Test_FAIL_00107b9a[0xd];
  acStack_60[6] = s_Short_Test_FAIL_00107b9a[0xe];
  acStack_60[7] = s_Short_Test_FAIL_00107b9a[0xf];
  local_78[0] = s_Open_Test_FAIL_00108b78[0];
  local_78[1] = s_Open_Test_FAIL_00108b78[1];
  local_78[2] = s_Open_Test_FAIL_00108b78[2];
  local_78[3] = s_Open_Test_FAIL_00108b78[3];
  local_78[4] = s_Open_Test_FAIL_00108b78[4];
  local_78[5] = s_Open_Test_FAIL_00108b78[5];
  local_78[6] = s_Open_Test_FAIL_00108b78[6];
  cStack_71 = s_Open_Test_FAIL_00108b78[7];
  acStack_70[0] = s_Open_Test_FAIL_00108b78[8];
  acStack_70[1] = s_Open_Test_FAIL_00108b78[9];
  acStack_70[2] = s_Open_Test_FAIL_00108b78[10];
  acStack_70[3] = s_Open_Test_FAIL_00108b78[0xb];
  acStack_70[4] = s_Open_Test_FAIL_00108b78[0xc];
  acStack_70[5] = s_Open_Test_FAIL_00108b78[0xd];
  acStack_70[6] = s_Open_Test_FAIL_00108b78[0xe];
  if (*param_4 == 0) {
    pcVar2 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x38);
    if (2 < ((ulong)(pcVar2 + -0x106110) >> 3 | (long)pcVar2 << 0x3d)) {
      __cfi_slowpath(0x2b3a43e29242445,pcVar2);
    }
    iVar1 = (*pcVar2)();
    printk("[tran_touch-INFO]%s %d:selftest_result:%d.\n","tran_selftest_read",0x30e,iVar1);
    param0 = (char *)kmem_cache_alloc_trace(_sscanf,0xcc0,0x1000);
    if (param0 == (char *)0x0) {
      kfree();
      lVar3 = -0xc;
      goto LAB_00104f20;
    }
    if (iVar1 == 1) {
      param2 = local_48;
      param3 = local_58;
    }
    else {
      param2 = local_68;
      param3 = local_78;
    }
    iVar1 = sprintf(param0,"%s\n%s\n",param2,param3);
    lVar3 = (long)iVar1;
    if (*param_4 < lVar3) {
      if (iVar1 < 0) {
                    /* WARNING: Does not return */
        pcVar2 = (code *)SoftwareBreakpoint(0x800,0x105060);
        (*pcVar2)();
      }
      __check_object_size(param0,lVar3,1);
      iVar1 = _copy_to_user_145(param_2,param0,lVar3);
      *param_4 = *param_4 + lVar3;
      kfree(param0);
      if (iVar1 != 0) {
        lVar3 = (long)iVar1;
      }
      goto LAB_00104f20;
    }
    kfree(param0);
  }
  lVar3 = 0;
LAB_00104f20:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar3;
}

