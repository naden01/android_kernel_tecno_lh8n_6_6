// ram_work_routine  entry=0010e8b4

void ram_work_routine(long param_1)

{
  code *pcVar1;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  
  *in_x18 = unaff_x30;
  *(undefined2 *)(param_1 + -0x4a8) = 0;
  if (3 < *(uint *)(param_1 + -0x41c)) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5512,0x10e91c);
    (*pcVar1)();
  }
  request_firmware_nowait
            (&__this_module,1,aw_ram_name + (ulong)*(uint *)(param_1 + -0x41c) * 0x40,
             *(undefined8 *)(param_1 + -0x1b8),0xcc0,(undefined2 *)(param_1 + -0x4a8),
             ram_load_cfi_jt);
  return;
}

