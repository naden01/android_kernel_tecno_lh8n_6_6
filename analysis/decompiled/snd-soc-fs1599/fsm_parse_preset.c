// fsm_parse_preset  entry=001038b0

undefined8 fsm_parse_preset(void *param_1,uint param_2)

{
  ushort uVar1;
  void *__dest;
  uint uVar2;
  ushort *puVar3;
  undefined8 *in_x18;
  ulong uVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  uVar4 = (ulong)param_2;
  if ((param_1 == (void *)0x0) || (param_2 == 0)) {
    printk(&DAT_00109d3e,"fsm_parse_preset",uVar4);
    return 0xffffffea;
  }
  if (DAT_00108c30 == (void *)0x0) {
    __dest = (void *)__kmalloc((long)(int)param_2,0xdc0);
    if (__dest == (void *)0x0) {
      printk(&DAT_00109ce8,"fsm_parse_preset");
      return 0xfffffff4;
    }
    memcpy(__dest,param_1,uVar4);
    printk(&DAT_0010956f,"fsm_parse_preset",(long)__dest + 2);
    printk(&DAT_00109437,"fsm_parse_preset",(long)__dest + 10);
    uVar2 = *(uint *)((long)__dest + 0x12);
    printk(&DAT_00109eb5,"fsm_parse_preset",uVar2 >> 0x14,uVar2 >> 0x10 & 0xf,uVar2 >> 0xb & 0x1f,
           uVar2 >> 6 & 0x1f,uVar2 & 0x3f);
    uVar1 = *(ushort *)((long)__dest + 0x16);
    if ((uVar1 == 0) || (uVar1 != param_2)) {
      printk(&DAT_0010a18c,"fsm_parse_preset",uVar1,uVar4);
      return 0xffffffea;
    }
    if ((int)(uVar4 + 0x1ffffffe6 >> 1) < 1) {
      uVar2 = 0;
    }
    else {
      uVar2 = 0;
      uVar4 = uVar4 + 0x1ffffffe6 >> 1 & 0xffffffff;
      puVar3 = (ushort *)((long)__dest + 0x1a);
      do {
        uVar4 = uVar4 - 1;
        uVar2 = (uint)(ushort)(*(ushort *)
                                (&g_crc16table +
                                (ulong)(*(ushort *)
                                         (&g_crc16table + (ulong)((*puVar3 ^ uVar2) & 0xff) * 2) &
                                        0xff ^ (*puVar3 ^ uVar2) >> 8) * 2) ^
                              *(ushort *)(&g_crc16table + (ulong)((*puVar3 ^ uVar2) & 0xff) * 2) >>
                              8);
        puVar3 = puVar3 + 1;
      } while (uVar4 != 0);
    }
    if (*(ushort *)((long)__dest + 0x18) != uVar2) {
      printk(&DAT_00109fdb,"fsm_parse_preset",uVar2);
      if (DAT_00108c30 != (void *)0x0) {
        kfree();
      }
      DAT_00108c30 = (void *)0x0;
      return 0xffffffea;
    }
    printk(&DAT_00109a35,"fsm_parse_preset");
    if (DAT_00108c30 != (void *)0x0) {
      kfree();
    }
    DAT_00108c30 = __dest;
  }
  fsm_try_init();
  return 0;
}

