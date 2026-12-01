// __cfi_check_fail  entry=00100204

void __cfi_check_fail(byte *param_1)

{
  code *pcVar1;
  
  if ((param_1 == (byte *)0x0) || (*param_1 < 5)) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(0x5502,0x100228);
    (*pcVar1)();
  }
  return;
}

