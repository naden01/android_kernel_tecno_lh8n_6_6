// tp_vendor_show  entry=00105488

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tp_vendor_show(undefined8 param_1,undefined8 param_2,char *param_3)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  size_t __n;
  long lVar4;
  byte *pbVar5;
  undefined8 *in_x18;
  char *__s;
  undefined8 unaff_x30;
  byte local_48 [16];
  long local_38;
  
  *in_x18 = unaff_x30;
  local_38 = ___stack_chk_guard;
  local_48[0] = 0;
  local_48[1] = 0;
  local_48[2] = 0;
  local_48[3] = 0;
  local_48[4] = 0;
  local_48[5] = 0;
  local_48[6] = 0;
  local_48[7] = 0;
  local_48[8] = 0;
  local_48[9] = 0;
  local_48[10] = 0;
  local_48[0xb] = 0;
  local_48[0xc] = 0;
  local_48[0xd] = 0;
  local_48[0xe] = 0;
  local_48[0xf] = 0;
  if (DAT_001069c0 != (undefined8 *)0x0) {
    __s = (char *)*DAT_001069c0;
    __n = strlen(__s);
    if (0xf < __n) {
      __n = 0x10;
    }
    memcpy(local_48,__s,__n);
    if (__n != 0) {
      pbVar5 = local_48;
      do {
        bVar2 = *pbVar5;
        bVar1 = bVar2 - 0x20;
        if (0x19 < bVar2 - 0x61) {
          bVar1 = bVar2;
        }
        __n = __n - 1;
        *pbVar5 = bVar1;
        pbVar5 = pbVar5 + 1;
      } while (__n != 0);
    }
    if (*(long *)(DAT_001069b8 + 8) != 0) {
      printk("[tran_touch-INFO]%s %d:vendor_name:%s_%s_%02d\n","tp_vendor_show",0x48,
             *(long *)(DAT_001069b8 + 8),local_48,*DAT_001069b8);
      iVar3 = sprintf(param_3,"%s_%s_%02d",*(char **)(DAT_001069b8 + 8),(char *)local_48,
                      *DAT_001069b8);
      lVar4 = (long)iVar3;
      goto LAB_0010553c;
    }
  }
  lVar4 = 7;
  builtin_strncpy(param_3,"UNKNOWN",8);
LAB_0010553c:
  if (___stack_chk_guard != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(lVar4);
  }
  return;
}

