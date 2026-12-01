// usb_event_callback  entry=00101794

void usb_event_callback(void)

{
  char cVar1;
  char *pcVar2;
  undefined8 uVar3;
  undefined8 *in_x18;
  code *pcVar4;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  cVar1 = DAT_00106744;
  if (DAT_00106748 == 0xb) {
    pcVar2 = "[tran_touch-INFO]%s %d:in suspend cancel ops\n";
    uVar3 = 0x71;
  }
  else {
    if (DAT_00106745 != '\0') {
      pcVar4 = *(code **)(*(long *)(DAT_001069c0 + 0x30) + 0x18);
      __cfi_slowpath(0x9c2ff6c65e783d8c,pcVar4);
      (*pcVar4)(100,DAT_00106744);
      if (cVar1 == '\0') {
        printk("[tran_touch-INFO]%s %d:noise normal mode in state = %d\n","usb_event_callback",0x7b,
               DAT_00106744);
        return;
      }
      printk("[tran_touch-INFO]%s %d:noise high mode in state = %d\n","usb_event_callback",0x78,
             DAT_00106744);
      return;
    }
    pcVar2 = "[tran_touch-INFO]%s %d:controller probe is not finish!\n";
    uVar3 = 0x7e;
  }
  printk(pcVar2,"usb_event_callback",uVar3);
  return;
}

