// aw22xxx_cfg_work_routine  entry=001021e4

void aw22xxx_cfg_work_routine(long param_1)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  printk(&DAT_00105385,"aw22xxx_cfg_work_routine");
  printk(&DAT_00105385,"aw22xxx_cfg_update");
  if ((ulong)*(byte *)(param_1 + 0xbe) < 0x25) {
    printk(&DAT_001055ec,"aw22xxx_cfg_update",
           aw22xxx_cfg_name + (ulong)*(byte *)(param_1 + 0xbe) * 0x40);
    if (*(char *)(param_1 + 0xb3) == '\x02') {
      mutex_lock(param_1 + 0x78);
      if (0x25 < (ulong)*(byte *)(param_1 + 0xbe)) {
                    /* WARNING: Does not return */
        pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x1022e4);
        (*pcVar1)();
      }
      request_firmware_nowait
                (&__this_module,1,aw22xxx_cfg_name + (ulong)*(byte *)(param_1 + 0xbe) * 0x40,
                 *(undefined8 *)(param_1 + -0x240),0xcc0,param_1 + -0x248,aw22xxx_cfg_loaded_cfi_jt)
      ;
    }
    else {
      printk(&DAT_00105f39,"aw22xxx_cfg_update");
    }
  }
  else {
    printk(&DAT_001056b7,"aw22xxx_cfg_update");
  }
  return;
}

