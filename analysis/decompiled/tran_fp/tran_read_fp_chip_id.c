// tran_read_fp_chip_id  entry=001079a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void tran_read_fp_chip_id(long param_1)

{
  char *pcVar1;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  undefined8 uVar9;
  long lVar10;
  char cVar11;
  ulong uVar12;
  ulong uVar13;
  code *pcVar14;
  undefined8 *puVar15;
  char *pcVar16;
  undefined8 uVar17;
  uint uVar18;
  byte bVar19;
  char cVar20;
  char cVar21;
  undefined8 *in_x18;
  undefined8 unaff_x30;
  undefined8 local_78;
  undefined8 local_70;
  long local_68;
  
  *in_x18 = unaff_x30;
  local_68 = ___stack_chk_guard;
  local_78 = 0;
  local_70 = 0;
  uVar9 = of_find_compatible_node(0,0,"tran_fp");
  lVar10 = of_find_property(uVar9,"sunwave",0);
  bVar3 = lVar10 != 0;
  if (bVar3) {
    tran_spi_transfer_p_arr = sf_spi_transfer_cfi_jt;
  }
  uVar12 = (ulong)bVar3;
  lVar10 = of_find_property(uVar9,"chipone",0);
  if (lVar10 != 0) {
    uVar12 = (ulong)(bVar3 + 1);
    (&tran_spi_transfer_p_arr)[(uint)bVar3] = cf_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,"cdfinger",0);
  uVar13 = uVar12;
  if (lVar10 != 0) {
    uVar13 = (ulong)((int)uVar12 + 1);
    (&tran_spi_transfer_p_arr)[uVar12] = cdf_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,"silead",0);
  uVar12 = uVar13;
  if (lVar10 != 0) {
    uVar12 = (ulong)((int)uVar13 + 1);
    (&tran_spi_transfer_p_arr)[uVar13] = sif_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,"focaltech",0);
  uVar13 = uVar12;
  if (lVar10 != 0) {
    uVar13 = (ulong)((int)uVar12 + 1);
    (&tran_spi_transfer_p_arr)[uVar12] = ftf_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,&DAT_001165c0,0);
  uVar12 = uVar13;
  if (lVar10 != 0) {
    uVar12 = (ulong)((int)uVar13 + 1);
    (&tran_spi_transfer_p_arr)[uVar13] = ff_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,"goodix",0);
  uVar13 = uVar12;
  if (lVar10 != 0) {
    uVar13 = (ulong)((int)uVar12 + 1);
    (&tran_spi_transfer_p_arr)[uVar12] = __typeid__ZTSFiPhE_global_addr;
  }
  lVar10 = of_find_property(uVar9,&DAT_00118036,0);
  uVar12 = uVar13;
  if (lVar10 != 0) {
    uVar12 = (ulong)((int)uVar13 + 1);
    (&tran_spi_transfer_p_arr)[uVar13] = of_spi_transfer_cfi_jt;
  }
  lVar10 = of_find_property(uVar9,&DAT_00113b64,0);
  if (lVar10 != 0) {
    (&tran_spi_transfer_p_arr)[uVar12] = egf_spi_transfer_cfi_jt;
  }
  uVar18 = 2;
  if (DAT_00110970 == 0) {
    uVar18 = 1;
  }
  uVar2 = (uint)(DAT_00110970 != 0);
  if (tran_spi_transfer_p_arr != (code *)0x0) {
    uVar2 = uVar18;
  }
  if (DAT_00110978 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_00110980 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_00110988 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_00110990 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_00110998 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_001109a0 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (DAT_001109a8 != 0) {
    uVar2 = uVar2 + 1;
  }
  if (tran_spi_transfer_p_arr != (code *)0x0) {
    pcVar1 = (char *)(param_1 + 0x118);
    pcVar14 = tran_spi_transfer_p_arr;
    uVar12 = 0;
LAB_00107bec:
    if (8 < ((ulong)(pcVar14 + -0x110008) >> 3 | (long)pcVar14 << 0x3d)) {
      __cfi_slowpath(0x913123bfd37872b,pcVar14);
    }
    (*pcVar14)(&local_78);
    pcVar1[0] = '\0';
    pcVar1[1] = '\0';
    pcVar1[2] = '\0';
    pcVar1[3] = '\0';
    pcVar1[4] = '\0';
    pcVar1[5] = '\0';
    pcVar1[6] = '\0';
    pcVar1[7] = '\0';
    *(undefined8 *)(param_1 + 0x120) = 0;
    *(undefined8 *)(param_1 + 0x128) = 0;
    *(undefined8 *)(param_1 + 0x130) = 0;
    if (((byte)local_78 == 0x12) &&
       (((local_78._1_1_ == 0x12 || (local_78._1_1_ == 0x31)) || (local_78._1_1_ == 0x61)))) {
LAB_00108118:
      if (local_78._1_1_ == 0x61) {
        printk(&DAT_00118cbb,"tran_read_fp_chip_id",0x3ce);
        puVar15 = (undefined8 *)&DAT_001144c0;
      }
      else {
        if (local_78._1_1_ != 0x31) {
          if (local_78._1_1_ != 0x12) {
            bVar19 = 0x12;
            cVar20 = local_78._2_1_;
            goto LAB_0010813c;
          }
          printk(&DAT_00111cdf,"tran_read_fp_chip_id",0x3c7);
          goto code_r0x00107e9c;
        }
        printk(&DAT_001169c3,"tran_read_fp_chip_id",0x3ca);
        puVar15 = (undefined8 *)&DAT_00111d4e;
      }
    }
    else {
      if ((local_78._2_1_ == '\0') && (local_78._3_1_ == '&')) {
        cVar20 = '\0';
        bVar19 = (byte)local_78;
        if ((byte)local_78 != 0x12) goto LAB_0010813c;
        goto LAB_00108118;
      }
      uVar18 = (uint)(byte)local_78;
      if ((byte)local_78 != 5) {
        if (((byte)local_78 == 6) && (local_78._3_1_ == '%')) {
          bVar19 = 6;
          cVar20 = local_78._2_1_;
          goto LAB_0010813c;
        }
LAB_00107cb0:
        if (CONCAT11(local_78._6_1_,local_78._7_1_) == -0x6a58) goto code_r0x00107e9c;
        switch(CONCAT11(local_78._6_1_,local_78._7_1_)) {
        case -0x6c9e:
          printk(&DAT_0011475a,"tran_read_fp_chip_id",0x3e6);
          pcVar16 = "FOCALTECH_FT9362";
          break;
        default:
          if (local_78._1_1_ - 0x71 < 3) {
            if ((local_78._2_1_ == '\x12') && (local_78._1_1_ == 0x73)) {
              printk(&DAT_0011742e,"tran_read_fp_chip_id",0x3f9);
              uVar18 = 0x4232;
              uVar17 = s_CHIPONE_ICNF7312BL_00112375._8_8_;
              uVar9 = s_CHIPONE_ICNF7312BL_00112375._0_8_;
            }
            else if ((local_78._2_1_ == '2') && (local_78._1_1_ == 0x73)) {
              printk(&DAT_0011803a,"tran_read_fp_chip_id",0x3fd);
              uVar18 = 0x4132;
              uVar17 = s_CHIPONE_ICNF7332AL_001175eb._8_8_;
              uVar9 = s_CHIPONE_ICNF7332AL_001175eb._0_8_;
            }
            else {
              if ((local_78._2_1_ != '\x19') || (local_78._1_1_ != 0x73)) {
                if ((local_78._2_1_ == '\x16') && (local_78._1_1_ == 0x73)) {
                  printk(&DAT_00119128,"tran_read_fp_chip_id",0x405);
                  pcVar16 = "CHIPONE_ICNF7316";
                  break;
                }
                goto code_r0x00107e9c;
              }
              printk(&DAT_001141ce,"tran_read_fp_chip_id",0x401);
              uVar18 = 0x4139;
              uVar17 = s_CHIPONE_ICNF7319AL_001165d5._8_8_;
              uVar9 = s_CHIPONE_ICNF7319AL_001165d5._0_8_;
            }
            *(uint *)(param_1 + 0x127) = uVar18 | 0x4c0000;
            goto LAB_00108488;
          }
          if ((uVar18 < 0x1d) && ((1 << (ulong)(uVar18 & 0x1f) & 0x13000000U) != 0)) {
            printk(&DAT_00114786,"tran_read_fp_chip_id",0x40b);
            goto code_r0x00107e9c;
          }
          if (local_78._7_1_ == -0x6d) goto LAB_00108268;
          if ((local_78._7_1_ == -0x6b) || (local_78._7_1_ == -0x69)) {
LAB_001082c0:
            printk(&DAT_00117158,"tran_read_fp_chip_id",0x410);
            pcVar16 = "FORTSENSE_FS9722";
            break;
          }
          bVar3 = local_78._3_1_ == 'u';
          bVar4 = local_78._4_1_ == 'n';
          bVar5 = local_78._5_1_ == 'W';
          if ((local_78._2_1_ != 'S') ||
             (((local_78._3_1_ != 'u' || (local_78._4_1_ != 'n')) || (local_78._5_1_ != 'W')))) {
            cVar11 = local_78._2_1_;
            if ((local_78._4_1_ == -0x7e) && (local_78._5_1_ == '3')) {
              cVar20 = -0x7e;
              goto LAB_00108014;
            }
            cVar20 = local_78._4_1_;
            if (local_78._7_1_ == 'F') {
              if (((((char)local_70 != 't') || (local_70._1_1_ != 'S')) || (local_70._2_1_ != 's'))
                 || (local_70._3_1_ != -0x72)) goto LAB_00107de4;
              bVar8 = true;
              bVar7 = true;
              bVar6 = true;
LAB_00108204:
              cVar21 = 'F';
              if (((bVar6) && (bVar7)) && (bVar8)) goto LAB_001082c0;
              goto LAB_00108214;
            }
            if (((local_78._7_1_ == 'S') && ((char)local_70 == 'u')) &&
               ((local_70._1_1_ == 'n' && (local_70._2_1_ == 'W')))) {
              cVar21 = 'S';
              goto LAB_00108214;
            }
LAB_00107de4:
            if ((int)local_78 != 0x5e) {
              switch(local_78._3_1_) {
              case '5':
              case 'V':
              case -0x80:
              case -0x68:
                goto code_r0x00107e9c;
              case 'a':
              case 'p':
              case 'r':
                goto code_r0x00107ee8;
              case 'd':
              case -0x7a:
              case -0x78:
                printk(&DAT_00112731,"tran_read_fp_chip_id",0x431);
                goto code_r0x00107e9c;
              default:
                if (local_78._3_1_ == '\x16') goto code_r0x00107e9c;
              case '6':
              case '7':
              case '8':
              case '9':
              case ':':
              case ';':
              case '<':
              case '=':
              case '>':
              case '?':
              case '@':
              case 'A':
              case 'B':
              case 'C':
              case 'D':
              case 'E':
              case 'F':
              case 'G':
              case 'H':
              case 'I':
              case 'J':
              case 'K':
              case 'L':
              case 'M':
              case 'N':
              case 'O':
              case 'P':
              case 'Q':
              case 'R':
              case 'S':
              case 'T':
              case 'U':
              case 'W':
              case 'X':
              case 'Y':
              case 'Z':
              case '[':
              case '\\':
              case ']':
              case '^':
              case '_':
              case '`':
              case 'b':
              case 'c':
              case 'e':
              case 'f':
              case 'g':
              case 'h':
              case 'i':
              case 'j':
              case 'k':
              case 'l':
              case 'm':
              case 'n':
              case 'o':
              case 'q':
              case 's':
              case 't':
              case 'u':
              case 'v':
              case 'w':
              case 'x':
              case 'y':
              case 'z':
              case '{':
              case '|':
              case '}':
              case '~':
              case '\x7f':
              case -0x7f:
              case -0x7e:
              case -0x7d:
              case -0x7c:
              case -0x7b:
              case -0x79:
              case -0x77:
              case -0x76:
              case -0x75:
              case -0x74:
              case -0x73:
              case -0x72:
              case -0x71:
              case -0x70:
              case -0x6f:
              case -0x6e:
              case -0x6d:
              case -0x6c:
              case -0x6b:
              case -0x6a:
              case -0x69:
                if ((uVar18 == 0xaa) || (local_78._1_1_ == 0xaa)) {
                  printk(&DAT_00112d6e,"tran_read_fp_chip_id",0x436);
                }
                else {
                  uVar13 = uVar12 + 1;
                  printk(&DAT_001188ae,"tran_read_fp_chip_id",0x43b,uVar13 & 0xffffffff);
                  if (uVar12 != 8) goto code_r0x00107e5c;
                  uVar12 = 9;
                }
                goto code_r0x00107e9c;
              }
            }
            printk(&DAT_00112708,"tran_read_fp_chip_id",0x419);
            goto code_r0x00107e9c;
          }
          cVar20 = 'n';
          bVar3 = true;
          cVar11 = 'S';
          bVar4 = true;
          bVar5 = true;
LAB_00108014:
          if (local_78._7_1_ == 'F') {
            if ((char)local_70 == 't') {
              bVar6 = local_70._1_1_ == 'S';
              bVar7 = local_70._2_1_ == 's';
              bVar8 = local_70._3_1_ == -0x72;
              goto LAB_00108204;
            }
            cVar21 = 'F';
          }
          else if ((local_78._7_1_ == -0x6b) || (cVar21 = local_78._7_1_, local_78._7_1_ == -0x69))
          goto LAB_001082c0;
LAB_00108214:
          if (((cVar11 == 'S') && (bVar3)) && (bVar4)) {
            if (!bVar5) {
LAB_0010823c:
              if (((cVar21 != 'S') || ((char)local_70 != 'u')) ||
                 ((local_70._1_1_ != 'n' || (local_70._2_1_ != 'W')))) goto code_r0x00107e9c;
            }
          }
          else if ((cVar20 != -0x7e) || (local_78._5_1_ != '3')) goto LAB_0010823c;
LAB_00108268:
          printk(&DAT_00118865,"tran_read_fp_chip_id",0x414);
          goto code_r0x00107e9c;
        case -0x6c8f:
        case -0x6c8e:
          printk(&DAT_001120cc,"tran_read_fp_chip_id",0x3e9);
          pcVar16 = "FOCALTECH_FT9371";
          break;
        case -0x6c6f:
        case -0x6c6b:
          printk(&DAT_00115fe9,"tran_read_fp_chip_id",0x3ec);
          pcVar16 = "FOCALTECH_FT9391";
          break;
        case -0x6c6a:
          printk(&DAT_00113b69,"tran_read_fp_chip_id",0x3ef);
          pcVar16 = "FOCALTECH_FT9396";
          break;
        case -0x6c67:
          printk(&DAT_00115744,"tran_read_fp_chip_id",0x3f2);
          pcVar16 = "FOCALTECH_FT9399";
        }
        uVar9 = *(undefined8 *)pcVar16;
        uVar17 = *(undefined8 *)(pcVar16 + 8);
        *(undefined1 *)(param_1 + 0x128) = 0;
LAB_00108488:
        *(undefined8 *)pcVar1 = uVar9;
        *(undefined8 *)(param_1 + 0x120) = uVar17;
        goto code_r0x00107e9c;
      }
      if (((((local_78._2_1_ != '\x02') || (local_78._1_1_ != 1)) || (local_78._3_1_ != '\x01')) &&
          (((local_78._2_1_ != '\x02' || (local_78._1_1_ != 2)) || (local_78._3_1_ != '\x01')))) &&
         (((local_78._2_1_ != '\x02' || (local_78._1_1_ != 3)) || (local_78._3_1_ != '\x01'))))
      goto LAB_00107cb0;
      cVar20 = '\x02';
      bVar19 = 5;
LAB_0010813c:
      if ((cVar20 == '\0') && (local_78._3_1_ == '&')) {
        printk(&DAT_00115afe,"tran_read_fp_chip_id",0x3d2);
        goto code_r0x00107e9c;
      }
      if (bVar19 != 5) {
        if ((bVar19 == 6) && (local_78._3_1_ == '%')) {
          printk(&DAT_00113128,"tran_read_fp_chip_id",0x3d5);
        }
        goto code_r0x00107e9c;
      }
      if ((cVar20 == '\x02') && (local_78._1_1_ == 2)) {
        if (local_78._3_1_ == '\x01') {
          printk(&DAT_00114c57,"tran_read_fp_chip_id",0x3d8);
          puVar15 = (undefined8 *)&DAT_0011714a;
          goto LAB_0010838c;
        }
        goto code_r0x00107e9c;
      }
      if ((cVar20 == '\x02') && (local_78._1_1_ == 1)) {
        if (local_78._3_1_ == '\x01') {
          printk(&DAT_00114cac,"tran_read_fp_chip_id",0x3dc);
        }
        goto code_r0x00107e9c;
      }
      if (((cVar20 != '\x02') || (local_78._1_1_ != 3)) || (local_78._3_1_ != '\x01'))
      goto code_r0x00107e9c;
      printk(&DAT_0011317d,"tran_read_fp_chip_id",0x3df);
      puVar15 = (undefined8 *)&DAT_001162ac;
    }
LAB_0010838c:
    uVar9 = *(undefined8 *)((long)puVar15 + 6);
    *(undefined8 *)pcVar1 = *puVar15;
    *(undefined8 *)(param_1 + 0x11e) = uVar9;
    goto code_r0x00107e9c;
  }
  uVar12 = 0;
code_r0x00107e9c:
  if ((int)uVar12 < (int)uVar2) {
    uVar9 = 0;
  }
  else {
    printk(&DAT_001165e8,"tran_read_fp_chip_id",0x43f);
    uVar9 = 0xffffffff;
  }
  if (___stack_chk_guard != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar9);
  }
  return;
code_r0x00107ee8:
  if ((local_78._2_1_ == 'W') && (local_78._3_1_ == 'a')) {
    printk(&DAT_00115770,"tran_read_fp_chip_id",0x41e);
    pcVar16 = "SILEAD_GSL6157";
  }
  else if ((local_78._2_1_ == 'Y') && (local_78._3_1_ == 'a')) {
    printk(&DAT_001120f8,"tran_read_fp_chip_id",0x422);
    pcVar16 = "SILEAD_GSL6159";
  }
  else if ((local_78._2_1_ == -0x6d) && (local_78._3_1_ == 'a')) {
    printk(&DAT_001152d4,"tran_read_fp_chip_id",0x426);
    pcVar16 = "SILEAD_GSL6193";
  }
  else {
    if ((local_78._2_1_ != '\x15') || (local_78._3_1_ != 'p')) goto code_r0x00107e9c;
    printk(&DAT_00116dd1,"tran_read_fp_chip_id",0x42a);
    pcVar16 = "SILEAD_GSL7002";
  }
  uVar9 = *(undefined8 *)(pcVar16 + 7);
  *(undefined8 *)pcVar1 = *(undefined8 *)pcVar16;
  *(undefined8 *)(param_1 + 0x11f) = uVar9;
  goto code_r0x00107e9c;
code_r0x00107e5c:
  pcVar14 = (code *)(&DAT_00110970)[uVar12];
  uVar12 = uVar13;
  if (pcVar14 == (code *)0x0) goto LAB_00108340;
  goto LAB_00107bec;
LAB_00108340:
  uVar12 = uVar13 & 0xffffffff;
  goto code_r0x00107e9c;
}

