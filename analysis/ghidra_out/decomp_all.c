
// ===== entry @ 1000:0000 (size=277) =====

/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */

void entry(void)

{
  int *piVar1;
  undefined1 *puVar2;
  code *pcVar3;
  code *pcVar4;
  int *piVar5;
  char cVar6;
  undefined2 uVar7;
  byte bVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  undefined2 extraout_DX;
  int iVar12;
  undefined2 *puVar13;
  undefined1 *puVar14;
  int *piVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  uint uVar20;
  byte *pbVar21;
  int *piVar22;
  int *piVar23;
  undefined1 *puVar24;
  undefined2 unaff_ES;
  undefined2 uVar25;
  undefined4 uVar26;
  
  puVar13 = (undefined2 *)&DAT_1db6_0080;
  uRam000101a3 = 0x1db6;
  pcVar4 = (code *)swi(0x21);
  uVar26 = (*pcVar4)();
  uVar25 = s_Turbo_C___Copyright__c__1987_Bor_1db6_0004._40_2_;
  iVar10 = DAT_1db6_0002;
  iVar11 = (int)((ulong)uVar26 >> 0x10);
  *(undefined2 *)&DAT_1db6_0086 = (int)uVar26;
  *(undefined2 *)&DAT_1db6_0084 = unaff_ES;
  *(undefined2 *)(char *)&DAT_1db6_0080 = uVar25;
  *(int *)&DAT_1db6_009c = iVar10;
  *(undefined2 *)&DAT_1db6_008a = 0xffff;
  *(undefined2 *)((int)puVar13 + -2) = 0x2f;
  FUN_1000_0155();
  piVar5 = (int *)*(undefined4 *)&DAT_1db6_007e;
  uVar25 = (undefined2)((ulong)piVar5 >> 0x10);
  piVar22 = (int *)piVar5;
  uVar9 = 0x7fff;
  piVar23 = piVar22;
  do {
    if (((*piVar23 == 0x3738) && (iVar12 = piVar23[1], (char)iVar12 == '=')) &&
       (*(int *)&DAT_1db6_008a = *(int *)&DAT_1db6_008a + 1,
       ((byte)((uint)iVar12 >> 8) & 0xdf) == 0x59)) {
      *(int *)&DAT_1db6_008a = *(int *)&DAT_1db6_008a + 1;
    }
    do {
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      piVar1 = piVar23;
      piVar23 = (int *)((int)piVar23 + 1);
    } while ((char)piVar5 != (char)*piVar1);
    if (uVar9 == 0) goto LAB_1000_00c5;
    piVar22 = (int *)((int)piVar22 + 1);
  } while ((char)*piVar23 != (char)piVar5);
  *(int *)&DAT_1db6_007e = -(uVar9 | 0x8000);
  *(uint *)&DAT_1db6_0082 = (int)piVar22 * 2 + 8U & 0xfff8;
  *(undefined2 *)((int)puVar13 + -2) = 0x1000;
  pcVar3 = (code *)*(undefined2 *)&DAT_1db6_6d96;
  puVar14 = (undefined1 *)((int)puVar13 + -4);
  *(undefined2 *)((int)puVar13 + -4) = 0x82;
  (*pcVar3)();
  uVar20 = iVar10 - iVar11;
  uVar9 = *(uint *)&DAT_1db6_6b68;
  if (uVar9 < 0x100) {
    uVar9 = 0x100;
    *(undefined2 *)&DAT_1db6_6b68 = 0x100;
  }
  if ((uVar9 < 0x8270) && (!CARRY2(uVar9 + 0x7d90,*(uint *)&DAT_1db6_6b5c))) {
    bVar8 = 4;
    uVar9 = (uVar9 + 0x7d90 + *(uint *)&DAT_1db6_6b5c >> 4) + 1;
    if (uVar9 <= uVar20) {
      if (((*(int *)&DAT_1db6_6b68 == 0) || (*(int *)&DAT_1db6_6b5c == 0)) &&
         (uVar9 = 0x1000, uVar20 < 0x1001)) {
        uVar9 = uVar20;
      }
      iVar12 = uVar9 + iVar11;
      *(int *)&DAT_1db6_0094 = iVar12;
      *(int *)&DAT_1db6_0098 = iVar12;
      iVar12 = iVar12 - *(int *)&DAT_1db6_0084;
      piVar15 = (int *)(puVar14 + -2);
      *(uint *)(puVar14 + -2) = uVar9;
      pcVar4 = (code *)swi(0x21);
      (*pcVar4)();
      puVar16 = (undefined1 *)((*piVar15 << (bVar8 & 0x1f)) + -2);
      *(undefined2 *)((*piVar15 << (bVar8 & 0x1f)) + -2) = 0xea;
      FUN_1000_c563();
      *(undefined2 *)(puVar16 + -2) = 0xed;
      FUN_1000_c674();
      uVar25 = uRam000101a3;
      puVar24 = (undefined1 *)&DAT_1db6_6da4;
      for (iVar10 = 0xfec; iVar10 != 0; iVar10 = iVar10 + -1) {
        puVar2 = puVar24;
        puVar24 = puVar24 + 1;
        *puVar2 = 0;
      }
      pcVar3 = (code *)*(undefined2 *)&DAT_1db6_6d9a;
      puVar17 = puVar16 + -2;
      *(undefined2 *)(puVar16 + -2) = 0x102;
      (*pcVar3)();
      *(undefined2 *)(puVar17 + -2) = *(undefined2 *)&DAT_1db6_007c;
      *(undefined2 *)(puVar17 + -4) = *(undefined2 *)&DAT_1db6_007a;
      *(undefined2 *)(puVar17 + -6) = *(undefined2 *)&DAT_1db6_0078;
      *(undefined2 *)(puVar17 + -8) = 0x111;
      uVar25 = main();
      *(undefined2 *)(puVar17 + -8) = uVar25;
      *(undefined2 *)(puVar17 + -10) = 0x115;
      FUN_1000_c0d0();
      uVar25 = uRam000101a3;
      *(undefined2 *)(puVar17 + -10) = 0x11d;
      FUN_1000_0171();
      *(undefined2 *)(puVar17 + -10) = 0x1000;
      pcVar3 = (code *)*(undefined2 *)0x6d98;
      puVar18 = puVar17 + -0xc;
      *(undefined2 *)(puVar17 + -0xc) = 0x122;
      (*pcVar3)();
      iVar10 = 0;
      pbVar21 = (byte *)0x0;
      iVar11 = 0x2f;
      do {
        iVar10 = CONCAT11((char)((uint)iVar10 >> 8) + CARRY1((byte)iVar10,*pbVar21),
                          (byte)iVar10 + *pbVar21);
        pbVar21 = pbVar21 + 1;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
      if (iVar10 != 0xd36) {
        *(undefined2 *)(puVar18 + -2) = 0x143;
        FUN_1000_0185();
      }
      pcVar4 = (code *)swi(0x21);
      puVar24 = puVar18;
      (*pcVar4)();
      uVar25 = uRam000101a3;
      *(undefined2 *)(puVar24 + -2) = 0x19c;
      FUN_1000_0185();
      *(undefined2 *)(puVar24 + -2) = 3;
      puVar19 = puVar24 + -4;
      *(undefined2 *)(puVar24 + -4) = 0x1a3;
      cVar6 = FUN_1000_0115();
      pbVar21[iVar12] = pbVar21[iVar12] + cVar6;
      *(undefined1 **)(puVar19 + -2) = puVar18;
      *(byte *)&g_frame4 = 0;
      *(byte *)&g_frame2 = 0;
      *(byte *)&g_frame = 0;
      *(undefined2 *)&DAT_1db6_127e = 0;
      if (*(int *)&DAT_1db6_009e == 0) {
        *(undefined2 *)(puVar19 + -4) = 0x1d1;
        FUN_1000_1951();
      }
      else {
        *(undefined2 *)(puVar19 + -4) = 0x1c3;
        FUN_1000_4a3f();
        *(undefined2 *)(puVar19 + -4) = 0x1c6;
        FUN_1000_1a28();
        *(undefined2 *)(puVar19 + -4) = 0x1c9;
        init_tables();
        *(undefined2 *)(puVar19 + -4) = 0x1cc;
        FUN_1000_4267();
      }
      *(undefined2 *)(puVar19 + -4) = 0;
      *(undefined2 *)(puVar19 + -6) = 0x1d7;
      uVar7 = time();
      *(undefined2 *)(puVar19 + -4) = uVar7;
      *(undefined2 *)(puVar19 + -6) = 0x1dd;
      srand();
      *(undefined2 *)(puVar19 + -4) = 0x1e2;
      FUN_1000_4c6b();
      *(undefined2 *)(puVar19 + -4) = 0x1e5;
      clrscr();
      *(undefined2 *)(puVar19 + -4) = 0x1ea;
      player_init();
      *(undefined2 *)(puVar19 + -4) = *(undefined2 *)(puVar19 + 2);
      *(undefined2 *)(puVar19 + -6) = 0x1f0;
      FUN_1000_36df();
      *(undefined2 *)(puVar19 + -4) = 499;
      FUN_1000_2dee();
      *(undefined2 *)(puVar19 + -4) = 0x1f6;
      FUN_1000_27e3();
      *(undefined2 *)(puVar19 + -4) = 0x1f9;
      FUN_1000_3adc();
      *(undefined2 *)(puVar19 + -4) = *(undefined2 *)(puVar19 + 2);
      *(undefined2 *)(puVar19 + -6) = 0x1ff;
      FUN_1000_3f41();
      *(undefined2 *)(puVar19 + -4) = 0x202;
      FUN_1000_249c();
      *(undefined2 *)(puVar19 + -4) = 0x205;
      FUN_1000_3299();
      *(undefined2 *)(puVar19 + -4) = 0x208;
      FUN_1000_45f9();
      *(undefined2 *)(puVar19 + -4) = 0x20b;
      FUN_1000_49f7();
      *(undefined2 *)&DAT_1db6_009e = 0;
      return;
    }
  }
LAB_1000_00c5:
  FUN_1000_018d();
  return;
}



// ===== FUN_1000_0115 @ 1000:0115 (size=64) =====

void FUN_1000_0115(undefined1 *param_1)

{
  code *pcVar1;
  undefined2 uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int in_BX;
  byte *pbVar6;
  
  uVar2 = uRam000101a3;
  FUN_1000_0171();
  (*(code *)*(undefined2 *)0x6d98)(0x1000);
  iVar4 = 0;
  pbVar6 = (byte *)0x0;
  iVar5 = 0x2f;
  do {
    iVar4 = CONCAT11((char)((uint)iVar4 >> 8) + CARRY1((byte)iVar4,*pbVar6),(byte)iVar4 + *pbVar6);
    pbVar6 = pbVar6 + 1;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  if (iVar4 != 0xd36) {
    FUN_1000_0185();
  }
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  uVar2 = uRam000101a3;
  param_1 = (undefined1 *)0x19c;
  FUN_1000_0185();
  param_1 = (undefined1 *)0x3;
  cVar3 = FUN_1000_0115();
  pbVar6[in_BX] = pbVar6[in_BX] + cVar3;
  *(byte *)&g_frame4 = 0;
  *(byte *)&g_frame2 = 0;
  *(byte *)&g_frame = 0;
  *(undefined2 *)&DAT_1db6_127e = 0;
  param_1 = (undefined1 *)register0x00000010;
  if (*(int *)&DAT_1db6_009e == 0) {
    FUN_1000_1951();
  }
  else {
    FUN_1000_4a3f();
    FUN_1000_1a28();
    init_tables();
    FUN_1000_4267();
  }
  time();
  srand();
  FUN_1000_4c6b();
  clrscr();
  player_init();
  FUN_1000_36df();
  FUN_1000_2dee();
  FUN_1000_27e3();
  FUN_1000_3adc();
  FUN_1000_3f41();
  FUN_1000_249c();
  FUN_1000_3299();
  FUN_1000_45f9();
  FUN_1000_49f7();
  *(undefined2 *)&DAT_1db6_009e = 0;
  return;
}



// ===== FUN_1000_0155 @ 1000:0155 (size=28) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16near FUN_1000_0155(void)

{
  code *pcVar1;
  undefined2 in_BX;
  undefined2 unaff_ES;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  unique0x10000010 = in_BX;
  _DAT_1db6_0076 = unaff_ES;
  (*pcVar1)();
  return;
}



// ===== FUN_1000_0171 @ 1000:0171 (size=12) =====

void __cdecl16near FUN_1000_0171(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_017d @ 1000:017d (size=7) =====

void __cdecl16far FUN_1000_017d(void)

{
  DAT_1db6_008a = 0;
  return;
}



// ===== FUN_1000_0185 @ 1000:0185 (size=8) =====

void __cdecl16near FUN_1000_0185(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_018d @ 1000:018d (size=24) =====

void FUN_1000_018d(undefined2 param_1)

{
  undefined2 uVar1;
  char cVar2;
  undefined2 uVar3;
  int in_BX;
  int unaff_SI;
  
  uVar1 = uRam000101a3;
  FUN_1000_0185();
  cVar2 = FUN_1000_0115(3);
  *(char *)(in_BX + unaff_SI) = *(char *)(in_BX + unaff_SI) + cVar2;
  *(byte *)&g_frame4 = 0;
  *(byte *)&g_frame2 = 0;
  *(byte *)&g_frame = 0;
  *(undefined2 *)&DAT_1db6_127e = 0;
  if (*(int *)&DAT_1db6_009e == 0) {
    FUN_1000_1951();
  }
  else {
    FUN_1000_4a3f();
    FUN_1000_1a28();
    init_tables();
    FUN_1000_4267();
  }
  uVar3 = time(0);
  srand(uVar3);
  FUN_1000_4c6b();
  clrscr();
  player_init();
  FUN_1000_36df(param_1);
  FUN_1000_2dee();
  FUN_1000_27e3();
  FUN_1000_3adc();
  FUN_1000_3f41(param_1);
  FUN_1000_249c();
  FUN_1000_3299();
  FUN_1000_45f9();
  FUN_1000_49f7();
  *(undefined2 *)&DAT_1db6_009e = 0;
  return;
}



// ===== init_round @ 1000:01a5 (size=112) =====

void init_round(undefined2 param_1)

{
  undefined2 uVar1;
  
  g_frame4 = 0;
  g_frame2 = 0;
  g_frame = 0;
  DAT_1db6_127e = 0;
  if (DAT_1db6_009e == 0) {
    FUN_1000_1951();
  }
  else {
    FUN_1000_4a3f();
    FUN_1000_1a28();
    init_tables();
    FUN_1000_4267();
  }
  uVar1 = time(0);
  srand(uVar1);
  FUN_1000_4c6b();
  clrscr();
  player_init();
  FUN_1000_36df(param_1);
  FUN_1000_2dee();
  FUN_1000_27e3();
  FUN_1000_3adc();
  FUN_1000_3f41(param_1);
  FUN_1000_249c();
  FUN_1000_3299();
  FUN_1000_45f9();
  FUN_1000_49f7();
  DAT_1db6_009e = 0;
  return;
}



// ===== FUN_1000_0215 @ 1000:0215 (size=1) =====

void __cdecl16near FUN_1000_0215(void)

{
  return;
}



// ===== FUN_1000_0216 @ 1000:0216 (size=4) =====

short __cdecl16near FUN_1000_0216(void)

{
  return g_vsync_count;
}



// ===== game_loop @ 1000:021a (size=373) =====

/* returns 0=round clear?,1=player lost,2=to demo,3=quit */

undefined2 __cdecl16near game_loop(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined2 local_8;
  
  uVar7 = 1;
  local_8 = 0;
  do {
    g_vsync_count = 0;
    FUN_1000_1beb();
    FUN_1000_4878();
    if (g_demo == 0) {
      if (g_key == 0x1b) {
        FUN_1000_49f7();
        gotoxy(0x26,0x10);
        cprintf(0xa2);
        do {
          cVar1 = getch();
        } while (cVar1 == '\x1b');
        if (cVar1 == '\x12') {
          return 2;
        }
        if (cVar1 == '\x04') {
          return 3;
        }
        if (cVar1 == '\x03') {
          return 0;
        }
        if (cVar1 == '\x15') {
          DAT_1db6_6dc2 = 1;
        }
        else if (cVar1 == '\x01') {
          FUN_1000_19df();
        }
        gotoxy(0x26,0x10);
        cprintf(0xaa);
      }
    }
    else if (((g_input & 0x10) != 0) || ((g_input & 0x20) != 0)) {
      return 2;
    }
    g_phase = 0;
    iVar2 = player_update();
    iVar3 = FUN_1000_33ba(uVar7,local_8);
    FUN_1000_41f3();
    g_phase = 2;
    FUN_1000_242b();
    iVar6 = DAT_1db6_6db6;
    g_phase = 1;
    uVar4 = FUN_1000_2694();
    uVar5 = FUN_1000_2c79();
    uVar7 = FUN_1000_394c();
    uVar7 = uVar4 | uVar5 | uVar7;
    local_8 = FUN_1000_3d5f();
    g_phase = 3;
    FUN_1000_3179();
    if (iVar6 != 0) {
      DAT_1db6_6db6 = 0;
    }
    g_phase = 1;
    FUN_1000_432b();
    FUN_1000_218c(1);
    FUN_1000_47dd(0);
    g_frame = g_frame + 1;
    if (((g_frame & 1) != 0) && (g_frame2 = g_frame2 + 1, (g_frame2 & 1) != 0)) {
      g_frame4 = g_frame4 + 1;
    }
    if (iVar2 == 0) {
      return 1;
    }
    if (iVar3 != 0) {
      return 0;
    }
    do {
      iVar6 = FUN_1000_0216();
    } while (iVar6 < 5);
  } while( true );
}



// ===== demo_loop @ 1000:038f (size=131) =====

void __cdecl16near demo_loop(void)

{
  int iVar1;
  
  g_demo = 1;
  do {
    init_round(1);
    FUN_1000_4830();
    DAT_1db6_6daa = 0;
    DAT_1db6_6db6 = 0;
    DAT_1db6_6dc2 = 0;
    gotoxy(0x21,9);
    cprintf(0xb2);
    gotoxy(0x23,10);
    cprintf(0xc4);
    gotoxy(0x1f,0xc);
    cprintf(0xd1);
    g_lives = 3;
    FUN_1000_47dd(1);
    iVar1 = game_loop();
  } while (iVar1 != 2);
  g_demo = 0;
  return;
}



// ===== main @ 1000:0412 (size=233) =====

void __cdecl16near main(int param_1,int *param_2)

{
  int iVar1;
  
  while (iVar1 = param_1 + -1, 0 < param_1) {
    param_2 = param_2 + 1;
    param_1 = iVar1;
    if (*(char *)*param_2 == '-') {
      if ((*(char *)(*param_2 + 1) == 'a') || (*(char *)(*param_2 + 1) == 'A')) {
        DAT_1db6_00a0 = 1;
      }
      else if ((*(char *)(*param_2 + 1) == 's') || (*(char *)(*param_2 + 1) == 'S')) {
        DAT_1db6_654c = 1;
      }
      else if ((*(char *)(*param_2 + 1) == 'b') || (*(char *)(*param_2 + 1) == 'B')) {
        DAT_1db6_654e = 1;
      }
    }
  }
LAB_1000_0478:
  init_round(1);
  demo_loop();
  g_demo = 0;
  DAT_1db6_6daa = 0;
  DAT_1db6_6da6 = 0;
  DAT_1db6_6db6 = 0;
  DAT_1db6_6dc2 = 0;
  g_lives = 3;
  FUN_1000_4830();
  do {
    init_round(1);
    while( true ) {
      FUN_1000_47dd(1);
      iVar1 = game_loop();
      if (iVar1 == 0) break;
      if (iVar1 != 1) {
        if (iVar1 != 2) {
          FUN_1000_49f7();
          FUN_1000_1adc();
          clrscr();
          FUN_1000_04fb(0);
          return;
        }
        goto LAB_1000_0478;
      }
      if (g_lives == 0) {
        FUN_1000_0215();
        goto LAB_1000_0478;
      }
      init_round(0);
    }
    DAT_1db6_6da6 = DAT_1db6_6da6 + 1;
  } while( true );
}



// ===== FUN_1000_04fb @ 1000:04fb (size=21) =====

void FUN_1000_04fb(undefined2 param_1)

{
  FUN_1000_4a72();
  FUN_1000_4c5a();
  FUN_1000_c0d0(param_1);
  return;
}



// ===== player_move @ 1000:0510 (size=590) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hover physics */

void __cdecl16near player_move(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  short sVar5;
  
  if (pl_status != 0) {
    sVar5 = g_pl_speed;
    if (3 < g_pl_speed) {
      sVar5 = g_pl_speed + -4;
    }
    uVar3 = mul_cos(_g_pl_vel_angle,sVar5);
    _g_pl_vel_angle = CONCAT21(uVar3,g_pl_vel_angle);
    g_pl_vy = mul_sin(_g_pl_vel_angle,sVar5);
    g_pl_speed = sVar5;
    return;
  }
  sVar5 = g_pl_speed;
  if ((0 < g_pl_speed) && (sVar5 = g_pl_speed + -4, g_pl_speed < 4)) {
    sVar5 = 0;
  }
  uVar3 = mul_cos(_g_pl_vel_angle,sVar5);
  _g_pl_vel_angle = CONCAT21(uVar3,g_pl_vel_angle);
  g_pl_vy = mul_sin(_g_pl_vel_angle,sVar5);
  if ((g_input & 1) == 0) {
    if ((g_input & 2) == 0) {
      if (0 < sVar5) {
        uVar2 = atan2(g_pl_vy,g_pl_vx);
        _g_pl_vel_angle = CONCAT21(g_pl_vx,uVar2);
      }
      if ((byte)(g_pl_vel_angle - pl_angle) == -0x80) {
        g_pl_speed = sVar5;
        return;
      }
      if ((byte)((g_pl_vel_angle - pl_angle) + 0x80) < 0x80) goto LAB_1000_074a;
      goto LAB_1000_0750;
    }
    if (sVar5 <= g_pl_rev_max) {
      iVar4 = mul_cos(_pl_angle,0x20);
      g_pl_vx = g_pl_vx - iVar4;
      iVar4 = mul_sin(_pl_angle,0x20);
      g_pl_vy = g_pl_vy - iVar4;
      uVar2 = atan2(g_pl_vy,g_pl_vx);
      sVar5 = g_pl_rev_max;
      _g_pl_vel_angle = CONCAT21(g_pl_vx,uVar2);
      iVar4 = (g_pl_vx >> 3) * (g_pl_vx >> 3) + (g_pl_vy >> 3) * (g_pl_vy >> 3);
      if (g_pl_rev_max_sq < iVar4) {
        uVar3 = mul_cos(_g_pl_vel_angle,g_pl_rev_max);
        _g_pl_vel_angle = CONCAT21(uVar3,g_pl_vel_angle);
        g_pl_vy = mul_sin(_g_pl_vel_angle,g_pl_rev_max);
      }
      else {
        iVar4 = isqrt(iVar4);
        sVar5 = iVar4 << 3;
      }
    }
    if ((g_frame & 1) == 0) {
      g_pl_speed = sVar5;
      return;
    }
    if ((g_input & 8) != 0) {
      g_pl_speed = sVar5;
      return;
    }
    if ((g_input & 4) != 0) {
      g_pl_speed = sVar5;
      return;
    }
    bVar1 = (g_pl_vel_angle - pl_angle) + 0x80;
    if ((byte)(g_pl_vel_angle - pl_angle) == -0x80) {
      g_pl_speed = sVar5;
      return;
    }
  }
  else {
    iVar4 = mul_cos(_pl_angle,0x20);
    g_pl_vx = g_pl_vx + iVar4;
    iVar4 = mul_sin(_pl_angle,0x20);
    g_pl_vy = g_pl_vy + iVar4;
    uVar2 = atan2(g_pl_vy,g_pl_vx);
    sVar5 = g_pl_fwd_max;
    _g_pl_vel_angle = CONCAT21(g_pl_vx,uVar2);
    iVar4 = (g_pl_vx >> 3) * (g_pl_vx >> 3) + (g_pl_vy >> 3) * (g_pl_vy >> 3);
    if (iVar4 < g_pl_fwd_max_sq) {
      iVar4 = isqrt(iVar4);
      sVar5 = iVar4 << 3;
    }
    else {
      uVar3 = mul_cos(_g_pl_vel_angle,g_pl_fwd_max);
      _g_pl_vel_angle = CONCAT21(uVar3,g_pl_vel_angle);
      g_pl_vy = mul_sin(_g_pl_vel_angle,g_pl_fwd_max);
    }
    if ((g_frame & 1) == 0) {
      g_pl_speed = sVar5;
      return;
    }
    if ((g_input & 8) != 0) {
      g_pl_speed = sVar5;
      return;
    }
    if ((g_input & 4) != 0) {
      g_pl_speed = sVar5;
      return;
    }
    bVar1 = g_pl_vel_angle - pl_angle;
    if (g_pl_vel_angle == pl_angle) {
      g_pl_speed = sVar5;
      return;
    }
  }
  if (0xf < bVar1) {
    if (bVar1 < 0xf1) {
      g_pl_speed = sVar5;
      return;
    }
LAB_1000_074a:
    _g_pl_vel_angle = CONCAT21(g_pl_vx,g_pl_vel_angle + 1);
    g_pl_speed = sVar5;
    return;
  }
LAB_1000_0750:
  _g_pl_vel_angle = CONCAT21(g_pl_vx,g_pl_vel_angle - 1);
  g_pl_speed = sVar5;
  return;
}



// ===== player_turn @ 1000:075e (size=246) =====

/* hull and turret rotation */

void __cdecl16near player_turn(void)

{
  short sVar1;
  
  if (pl_status == 0) {
    if ((g_input & 8) == 0) {
      if ((g_input & 4) == 0) {
        if (g_pl_turn_rate < 1) {
          sVar1 = g_pl_turn_rate;
          if ((g_pl_turn_rate < 0) &&
             (sVar1 = g_pl_turn_rate + 2, sVar1 != 0 && -3 < g_pl_turn_rate)) goto LAB_1000_07e7;
        }
        else {
          sVar1 = g_pl_turn_rate + -2;
          if (g_pl_turn_rate < 2) {
LAB_1000_07e7:
            sVar1 = 0;
          }
        }
      }
      else {
        if (g_pl_turn_rate < 0) goto LAB_1000_07e7;
        sVar1 = g_pl_turn_rate + 1;
        if (g_pl_rudder < g_pl_turn_rate + 1) {
          sVar1 = g_pl_rudder;
        }
      }
    }
    else {
      if (0 < g_pl_turn_rate) goto LAB_1000_07e7;
      sVar1 = g_pl_turn_rate + -1;
      if (g_pl_turn_rate + -1 < -g_pl_rudder) {
        sVar1 = -g_pl_rudder;
      }
    }
    pl_angle = pl_angle + (char)sVar1;
    g_view_angle = g_view_angle + (char)sVar1;
    g_pl_turn_rate = sVar1;
    if (g_pl_turret_turning != 0) {
      if (g_pl_turret_dir == 0) {
        if (-1 < g_pl_turret_rate) {
          g_pl_turret_rate = g_pl_turret_rate + 1;
          if (g_pl_turret_rate_max < g_pl_turret_rate) {
            g_pl_turret_rate = g_pl_turret_rate_max;
          }
          goto LAB_1000_084b;
        }
      }
      else if (g_pl_turret_rate < 1) {
        g_pl_turret_rate = g_pl_turret_rate + -1;
        if (g_pl_turret_rate < -g_pl_turret_rate_max) {
          g_pl_turret_rate = -g_pl_turret_rate_max;
        }
        goto LAB_1000_084b;
      }
      g_pl_turret_rate = 0;
    }
    goto LAB_1000_084b;
  }
  if (g_pl_turn_rate < 1) {
    if ((g_pl_turn_rate < 0) && (g_pl_turn_rate = g_pl_turn_rate + 1, 0 < g_pl_turn_rate))
    goto LAB_1000_0782;
  }
  else {
    g_pl_turn_rate = g_pl_turn_rate + -1;
    if (g_pl_turn_rate < 0) {
LAB_1000_0782:
      g_pl_turn_rate = 0;
    }
  }
  pl_angle = pl_angle + (char)g_pl_turn_rate;
  g_view_angle = g_view_angle + (char)g_pl_turn_rate;
LAB_1000_084b:
  g_view_angle = g_view_angle + (char)g_pl_turret_rate;
  return;
}



// ===== player_collide @ 1000:0854 (size=153) =====

/* obstacles/HQ, MOVEMENT BLOCKED */

void __cdecl16near player_collide(void)

{
  int iVar1;
  
  if (((g_pl_collided == 0) && (iVar1 = cur_hits_obstacle(0x100), iVar1 == 0)) &&
     (iVar1 = cur_hits_hq(0x100), iVar1 == 0)) {
    return;
  }
  sound_trigger(4);
  g_pl_collided = 1;
  if (DAT_1db6_6e6c == 0) {
    g_pl_vel_angle = g_pl_vel_angle + 0x80;
    g_pl_vx = -g_pl_vx;
    g_pl_vy = -g_pl_vy;
  }
  g_blocked_msg_timer = 5;
  gotoxy(0x34,3);
  cprintf(0x168);
  gotoxy(0x34,4);
  cprintf(0x171);
  gotoxy(0x34,5);
  cprintf(0x179);
  return;
}



// ===== draw_cockpit_cracks @ 1000:08ed (size=108) =====

void __cdecl16near draw_cockpit_cracks(void)

{
  undefined2 *puVar1;
  int iVar2;
  uint local_8;
  
  sound_trigger(6);
  local_8 = (uint)g_pl_counter * 4;
  if (0xf < local_8) {
    local_8 = 0xf;
  }
  if (g_color16 == 0) {
    setcolor(2);
  }
  else {
    setcolor(1);
  }
  puVar1 = (undefined2 *)&DAT_1db6_00e8;
  for (iVar2 = 0; iVar2 <= (int)local_8; iVar2 = iVar2 + 1) {
    line(*puVar1,puVar1[1],puVar1[2],puVar1[3]);
    puVar1 = puVar1 + 4;
  }
  return;
}



// ===== cur_hits_player @ 1000:0959 (size=70) =====

/* (r) cur within box r+0xe0 of player */

undefined2 cur_hits_player(int param_1)

{
  undefined2 uVar1;
  
  if ((((pl_status == 0) && (param_1 = param_1 + 0xe0, -cur_x == param_1 || -param_1 < cur_x)) &&
      (cur_x <= param_1)) && ((-cur_y == param_1 || -param_1 < cur_y && (cur_y <= param_1)))) {
    g_pl_collided = 1;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



// ===== player_start_dock @ 1000:099f (size=44) =====

void player_start_dock(undefined2 param_1)

{
  pl_status = 3;
  pl_angle = (byte)param_1;
  g_pl_vx = mul_cos_big(param_1,0xa0);
  g_pl_vy = mul_sin_big(param_1,0xa0);
  return;
}



// ===== hud_lives @ 1000:09cb (size=55) =====

void __cdecl16near hud_lives(void)

{
  int iVar1;
  
  if (g_lives != 0) {
    gotoxy(0x46,3);
    iVar1 = g_lives + -1;
    if (2 < iVar1) {
      iVar1 = 3;
    }
    for (; 0 < iVar1; iVar1 = iVar1 + -1) {
      cprintf(0x183);
    }
  }
  return;
}



// ===== player_damage_parts @ 1000:0a02 (size=195) =====

/* (dmg) random part damage per 20 pts */

int player_damage_parts(int param_1)

{
  int iVar1;
  int iVar2;
  
  param_1 = param_1 / 0x14;
  for (iVar2 = param_1; 0 < iVar2; iVar2 = iVar2 + -1) {
    param_1 = rand();
    param_1 = param_1 % 4;
    switch(param_1) {
    case 0:
      iVar1 = rand();
      g_pl_fwd_max = g_pl_fwd_max - (iVar1 % 0x20 + 0x10);
      if (g_pl_fwd_max < 0x21) {
        g_pl_fwd_max = 0x20;
      }
      param_1 = g_pl_fwd_max >> 3;
      g_pl_fwd_max_sq = param_1 * param_1;
      g_pl_rev_max = (g_pl_fwd_max * 3) / 4;
      param_1 = (g_pl_rev_max >> 3) * param_1;
      g_pl_rev_max_sq = param_1;
      break;
    case 1:
      if (1 < g_pl_rudder) {
        g_pl_rudder = g_pl_rudder + -1;
      }
      break;
    case 2:
      if (0 < g_pl_turret_rate_max) {
        g_pl_turret_rate_max = g_pl_turret_rate_max + -1;
      }
      break;
    case 3:
      iVar1 = rand();
      param_1 = iVar1 / 4;
      g_pl_reload_time = g_pl_reload_time + iVar1 % 4 + 4;
      break;
    default:
      param_1 = cprintf(0x186);
    }
  }
  return param_1;
}



// ===== hud_damage_panel @ 1000:0acd (size=235) =====

void __cdecl16near hud_damage_panel(void)

{
  if (g_pl_armor != 100) {
    if (DAT_1db6_6dcc == 0) {
      if (g_pl_armor < 0x14) {
        DAT_1db6_6dcc = 0;
      }
      else {
        DAT_1db6_6dcc = (int)(g_pl_armor - 0x14) / 0x10;
      }
      gotoxy(0x16,2);
      if (DAT_1db6_6dc6 == 0) {
        cprintf(0x1b0);
      }
      else {
        cprintf(0x1a8);
      }
      DAT_1db6_6dc6 = (uint)(DAT_1db6_6dc6 == 0);
    }
    else {
      DAT_1db6_6dcc = DAT_1db6_6dcc + -1;
    }
    if (g_pl_fwd_max < 0x80) {
      gotoxy(0x16,3);
      cprintf(0x1b8);
    }
    if (g_pl_rudder < 3) {
      gotoxy(0x16,4);
      cprintf(0x1bf);
    }
    if (g_pl_turret_rate_max < 3) {
      gotoxy(0x16,5);
      cprintf(0x1c6);
    }
    if (10 < g_pl_reload_time) {
      gotoxy(0x16,6);
      cprintf(0x1cd);
    }
  }
  return;
}



// ===== player_check_hit @ 1000:0bb8 (size=178) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16near player_check_hit(void)

{
  int iVar1;
  undefined2 uVar2;
  
  if ((pl_status == 3) ||
     (iVar1 = FUN_1000_3032((undefined1 *)&DAT_1db6_6d00,(undefined2 *)&DAT_1db6_6dd6,0,0),
     iVar1 == 0)) {
    uVar2 = 0;
  }
  else {
    flash_start();
    if ((DAT_1db6_6dc2 == 0) && (pl_status == 0)) {
      iVar1 = FUN_1000_30e5(_pl_angle);
      if (iVar1 < (int)(uint)g_pl_armor) {
        g_pl_armor = g_pl_armor - (char)iVar1;
        spawn_explosion(0,0,0);
        player_damage_parts(iVar1);
      }
      else {
        pl_status = 1;
        DAT_1db6_6e62 = 0;
        g_pl_counter = 0;
        g_lives = g_lives + -1;
        spawn_explosion(0x140,0,0x140);
        spawn_explosion(0x140,0,0xfec0);
        spawn_explosion(0xfec0,0,0x140);
        spawn_explosion(0xfec0,0,0xfec0);
      }
    }
    uVar2 = 1;
  }
  return uVar2;
}



// ===== player_update @ 1000:0c6a (size=441) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* returns 0 when lost */

undefined2 __cdecl16near player_update(void)

{
  char cVar1;
  int iVar2;
  
  if (pl_status == 2) {
    g_pl_counter = g_pl_counter - 1;
    if (g_pl_counter == 0) {
      pl_status = 0;
    }
  }
  else if (pl_status == 3) {
    cur_angle = g_view_angle;
    cur_turn_toward(3,_pl_angle);
    g_view_angle = cur_angle;
  }
  else {
    hud_damage_panel();
    if (0 < g_pl_reload_cnt) {
      g_pl_reload_cnt = g_pl_reload_cnt + -1;
    }
    if (pl_status == 1) {
      draw_cockpit_cracks();
      g_pl_counter = g_pl_counter + 1;
      if ((g_pl_counter == 0x10) && (g_lives == 0)) {
        gotoxy(0x20,0xf);
        cprintf(0x1d1);
      }
      if (g_lives == 0) {
        cVar1 = '\x1e';
      }
      else {
        cVar1 = '\n';
      }
      if ((byte)(cVar1 + 0x10U) <= g_pl_counter) {
        return 0;
      }
    }
    movmem((byte *)&pl_status,(byte *)&cur_status,10);
    if (g_demo == 0) {
      player_move();
      player_turn();
      player_collide();
      if ((((g_input & 0x10) != 0) && (g_pl_reload_cnt == 0)) && (pl_status == 0)) {
        g_pl_reload_cnt = g_pl_reload_time;
        FUN_1000_2e12(0x240,0x1e,0xf);
      }
    }
    else if (pl_status == 0) {
      if (g_pl_reload_cnt == 0) {
        FUN_1000_2e12(0x240,0x1e,0xf);
        iVar2 = rand();
        g_pl_reload_cnt = iVar2 % 0x1e + 0x14;
        if (g_pl_turn_rate < 1) {
          g_pl_turn_rate = 1;
        }
        else {
          g_pl_turn_rate = -1;
        }
      }
      g_view_angle = g_view_angle + (char)g_pl_turn_rate;
    }
    movmem((byte *)&pl_status,(byte *)&cur_status,10);
    if ((0 < g_blocked_msg_timer) &&
       (g_blocked_msg_timer = g_blocked_msg_timer + -1, g_blocked_msg_timer == 0)) {
      gotoxy(0x34,3);
      cprintf(0x1e3);
      gotoxy(0x34,4);
      cprintf(0x1ec);
      gotoxy(0x34,5);
      cprintf(500);
    }
    DAT_1db6_6e6c = g_pl_collided;
    g_pl_collided = 0;
    hud_lives();
    DAT_1db6_6dca = 0;
  }
  return 1;
}



// ===== player_init @ 1000:0e23 (size=252) =====

void __cdecl16near player_init(void)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  
  pl_status = 2;
  g_pl_counter = 0x14;
  pl_angle = 0x40;
  g_pl_armor = 100;
  DAT_1db6_6e62 = 1;
  g_pl_vel_angle = 0x40;
  g_view_angle = 0x40;
  g_pl_vx = 0;
  g_pl_vy = 0x60;
  g_pl_speed = 0x60;
  DAT_1db6_6dcc = 0;
  g_blocked_msg_timer = 0;
  DAT_1db6_6dc6 = 0;
  g_pl_reload_cnt = 0;
  DAT_1db6_6dca = 0;
  if (g_demo == 0) {
    g_pl_turret_rate = 0;
    g_pl_turn_rate = 0;
  }
  else {
    uVar1 = rand();
    if ((uVar1 & 4) == 0) {
      g_pl_turn_rate = 1;
    }
    else {
      g_pl_turn_rate = -1;
    }
  }
  g_pl_fwd_max = 0x80;
  g_pl_rev_max = 0x60;
  g_pl_fwd_max_sq = 0x100;
  g_pl_rev_max_sq = 0x90;
  g_pl_rudder = 3;
  g_pl_turret_rate_max = 3;
  g_pl_reload_time = 10;
  g_pl_turret_dir = 1;
  g_pl_turret_turning = 0;
  g_pl_collided = 0;
  DAT_1db6_6e6c = 0;
  if (DAT_1db6_009e != 0) {
    for (iVar3 = 0; iVar3 < 0x40; iVar3 = iVar3 + 1) {
      ((undefined2 *)&DAT_1db6_6dd6)[iVar3] = 0xa0;
    }
    piVar2 = (int *)&DAT_1db6_00e8;
    for (iVar3 = 0; iVar3 < 0x10; iVar3 = iVar3 + 1) {
      *piVar2 = *piVar2 * 2 + 0x40;
      piVar2[1] = piVar2[1] * 2 + 0x80;
      piVar2[2] = piVar2[2] * 2 + 0x40;
      piVar2[3] = piVar2[3] * 2 + 0x80;
      piVar2 = piVar2 + 4;
    }
  }
  return;
}



// ===== atan_q1 @ 1000:0f1f (size=46) =====

/* (y,x) both >=0 -> angle via 64x64 table at DS:027e */

undefined1 atan_q1(uint param_1,uint param_2)

{
  for (; (0x3f < param_2 || (0x3f < param_1)); param_1 = param_1 >> 1) {
    param_2 = param_2 >> 1;
  }
  return *(undefined1 *)(param_2 * 0x40 + param_1 + 0x27e);
}



// ===== atan2 @ 1000:0f4d (size=81) =====

/* (y,x) -> byte angle (256/circle) */

char atan2(int param_1,int param_2)

{
  char cVar1;
  
  if (param_2 < 0) {
    if (param_1 < 0) {
      cVar1 = atan_q1(-param_1,-param_2);
      cVar1 = cVar1 + -0x80;
    }
    else {
      cVar1 = atan_q1(param_1,-param_2);
      cVar1 = -0x80 - cVar1;
    }
  }
  else if (param_1 < 0) {
    cVar1 = atan_q1(-param_1,param_2);
    cVar1 = -cVar1;
  }
  else {
    cVar1 = atan_q1(param_1,param_2);
  }
  return cVar1;
}



// ===== mul_sin @ 1000:0f9e (size=62) =====

/* (angle,v) -> v*sin(angle)>>8, sin table DS:01fe (128 entries) */

undefined2 mul_sin(byte param_1,int param_2)

{
  undefined2 uVar1;
  
  if (param_1 < 0x80) {
    uVar1 = (undefined2)((ulong)((long)param_2 * (long)(int)(uint)*(byte *)(param_1 + 0x1fe)) >> 8);
  }
  else {
    uVar1 = (undefined2)
            ((ulong)((long)-param_2 * (long)(int)(uint)*(byte *)((param_1 & 0x7f) + 0x1fe)) >> 8);
  }
  return uVar1;
}



// ===== mul_cos @ 1000:0fdc (size=19) =====

/* (angle,v) = mul_sin(angle+0x40,v) */

void mul_cos(char param_1,undefined2 param_2)

{
  mul_sin(param_1 + '@',param_2);
  return;
}



// ===== mul_sin_big @ 1000:0fef (size=74) =====

/* (angle,v) -> (v>>6)*sin >>2 (for large v) */

undefined4 mul_sin_big(byte param_1,int param_2)

{
  long lVar1;
  int iVar2;
  undefined2 uVar3;
  
  if (param_1 < 0x80) {
    lVar1 = (ulong)(uint)(param_2 >> 6) * (ulong)*(byte *)(param_1 + 0x1fe);
    uVar3 = (undefined2)((ulong)lVar1 >> 0x10);
    iVar2 = (int)lVar1 >> 2;
  }
  else {
    lVar1 = (ulong)(uint)(param_2 >> 6) * (ulong)*(byte *)((param_1 & 0x7f) + 0x1fe);
    uVar3 = (undefined2)((ulong)lVar1 >> 0x10);
    iVar2 = -((int)lVar1 >> 2);
  }
  return CONCAT22(uVar3,iVar2);
}



// ===== mul_cos_big @ 1000:1039 (size=19) =====

void mul_cos_big(char param_1,undefined2 param_2)

{
  mul_sin_big(param_1 + '@',param_2);
  return;
}



// ===== cur_rel_to_player @ 1000:104c (size=116) =====

/* cur.x-=pl.vx, cur.y-=pl.vy; wrap +-0x2000 when phase==2 */

undefined2 __cdecl16near cur_rel_to_player(void)

{
  undefined2 local_8;
  
  local_8 = 0;
  cur_x = cur_x - g_pl_vx;
  cur_y = cur_y - g_pl_vy;
  if (g_phase == 2) {
    if (cur_x < 0x2000) {
      if (cur_x < -0x2000) {
        local_8 = 1;
        cur_x = cur_x + 0x3fff;
      }
    }
    else {
      local_8 = 1;
      cur_x = cur_x + -0x3fff;
    }
    if (cur_y < 0x2000) {
      if (cur_y < -0x2000) {
        local_8 = 1;
        cur_y = cur_y + 0x3fff;
      }
    }
    else {
      local_8 = 1;
      cur_y = cur_y + -0x3fff;
    }
  }
  return local_8;
}



// ===== init_sqrt_table @ 1000:10c0 (size=31) =====

void __cdecl16near init_sqrt_table(void)

{
  uint uVar1;
  int *piVar2;
  
  piVar2 = (int *)&DAT_1db6_6e7c;
  for (uVar1 = 0; uVar1 < 0x100; uVar1 = uVar1 + 1) {
    *piVar2 = (uVar1 * uVar1 - uVar1) + 1;
    piVar2 = piVar2 + 1;
  }
  return;
}



// ===== isqrt @ 1000:10df (size=53) =====

int isqrt(uint param_1)

{
  int iVar1;
  int local_8;
  
  local_8 = 0;
  iVar1 = 0x80;
  do {
    if ((uint)((undefined2 *)&DAT_1db6_6e7c)[local_8 + iVar1] <= param_1) {
      local_8 = local_8 + iVar1;
    }
    iVar1 = iVar1 >> 1;
  } while (iVar1 != 0);
  return local_8;
}



// ===== init_tables @ 1000:1114 (size=4) =====

void __cdecl16near init_tables(void)

{
  init_sqrt_table();
  return;
}



// ===== set_depth_color @ 1000:1118 (size=113) =====

/* (depth) */

void set_depth_color(int param_1)

{
  int iVar1;
  
  if (g_color16 == 0) {
    if (g_phase != 3) {
      setcolor(2);
      return;
    }
  }
  else if (g_phase != 3) {
    if (param_1 < 0x11) {
      setcolor(1);
      return;
    }
    iVar1 = param_1 + -0x10 >> 5;
    if (iVar1 == 0) {
      iVar1 = 1;
    }
    else if (6 < iVar1) {
      iVar1 = 6;
    }
    setcolor(iVar1);
    return;
  }
  setcolor(0xf);
  return;
}



// ===== clip_near_and_draw @ 1000:1189 (size=100) =====

/* (p_far,p_near) clip at z=8 */

void clip_near_and_draw(int *param_1,int *param_2)

{
  if ((param_2[2] != 0) && (param_1[2] != 0)) {
    *param_1 = ((*param_1 - *param_2) * (8 - param_2[2])) / (param_1[2] - param_2[2]) + *param_2;
    param_1[1] = ((param_1[1] - param_2[1]) * (8 - param_2[2])) / (param_1[2] - param_2[2]) +
                 param_2[1];
    view_line_clip(param_1[1],*param_1,param_2[1],*param_2);
  }
  return;
}



// ===== project_model_front @ 1000:11ed (size=211) =====

void project_model_front(int param_1,int param_2,int param_3,byte *param_4)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint local_a;
  
  param_2 = param_2 + DAT_1db6_127e;
  if (param_2 == 0) {
    piVar2 = (int *)&DAT_1db6_707c;
    piVar3 = *(int **)(param_4 + 2);
    for (local_a = (uint)*param_4; 0 < (int)local_a; local_a = local_a - 1) {
      iVar1 = piVar3[2] + param_1;
      if ((iVar1 < 1) || (0xfe < iVar1)) {
        piVar2[2] = 0;
      }
      else {
        *piVar2 = (param_3 * 4 + *piVar3) / iVar1;
        piVar2[1] = piVar3[1] / iVar1;
        piVar2[2] = iVar1;
      }
      piVar2 = piVar2 + 3;
      piVar3 = piVar3 + 3;
    }
  }
  else {
    piVar2 = (int *)&DAT_1db6_707c;
    piVar3 = *(int **)(param_4 + 2);
    for (local_a = (uint)*param_4; 0 < (int)local_a; local_a = local_a - 1) {
      iVar1 = piVar3[2] + param_1;
      if ((iVar1 < 1) || (0xfe < iVar1)) {
        piVar2[2] = 0;
      }
      else {
        *piVar2 = (param_3 * 4 + *piVar3) / iVar1;
        piVar2[1] = (piVar3[1] + param_2) / iVar1;
        piVar2[2] = iVar1;
      }
      piVar2 = piVar2 + 3;
      piVar3 = piVar3 + 3;
    }
  }
  return;
}



// ===== project_model_back @ 1000:12c0 (size=215) =====

void project_model_back(int param_1,int param_2,int param_3,byte *param_4)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint local_a;
  
  param_2 = param_2 + DAT_1db6_127e;
  if (param_2 == 0) {
    piVar2 = (int *)&DAT_1db6_707c;
    piVar3 = *(int **)(param_4 + 2);
    for (local_a = (uint)*param_4; 0 < (int)local_a; local_a = local_a - 1) {
      iVar1 = param_1 - piVar3[2];
      if ((iVar1 < 1) || (0xfe < iVar1)) {
        piVar2[2] = 0;
      }
      else {
        *piVar2 = (param_3 * 4 - *piVar3) / iVar1;
        piVar2[1] = piVar3[1] / iVar1;
        piVar2[2] = iVar1;
      }
      piVar2 = piVar2 + 3;
      piVar3 = piVar3 + 3;
    }
  }
  else {
    piVar2 = (int *)&DAT_1db6_707c;
    piVar3 = *(int **)(param_4 + 2);
    for (local_a = (uint)*param_4; 0 < (int)local_a; local_a = local_a - 1) {
      iVar1 = param_1 - piVar3[2];
      if ((iVar1 < 1) || (0xfe < iVar1)) {
        piVar2[2] = 0;
      }
      else {
        *piVar2 = (param_3 * 4 - *piVar3) / iVar1;
        piVar2[1] = (piVar3[1] + param_2) / iVar1;
        piVar2[2] = iVar1;
      }
      piVar2 = piVar2 + 3;
      piVar3 = piVar3 + 3;
    }
  }
  return;
}



// ===== draw_model_at_cur @ 1000:1397 (size=313) =====

/* (yoff,facing,model) view-transform cur pos and draw wireframe */

undefined2 draw_model_at_cur(undefined2 param_1,byte param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined2 *puVar9;
  undefined2 *puVar10;
  uint local_12;
  undefined1 local_f [7];
  byte *local_8;
  
  sVar4 = cur_y;
  sVar3 = cur_x;
  cVar5 = g_view_angle - 0x40;
  local_f[0] = cVar5;
  iVar6 = mul_cos(local_f._0_2_,cur_x);
  iVar7 = mul_sin(local_f._0_2_,sVar4);
  iVar6 = iVar6 + iVar7;
  local_f._1_2_ = iVar6;
  iVar8 = mul_sin(local_f._0_2_,sVar3);
  iVar8 = -iVar8;
  iVar7 = mul_cos(local_f._0_2_,sVar4);
  iVar8 = iVar8 + iVar7;
  if (((0x7f < iVar8) && (iVar6 < 0x1d1f)) && (-0x1d20 < iVar6)) {
    if (iVar6 < 0) {
      if (-iVar8 <= iVar6 + 0x140) {
LAB_1000_1420:
        iVar8 = iVar8 / 0x20;
        set_depth_color(iVar8);
        if (param_2 < 0x80) {
          project_model_front(iVar8,param_1,iVar6,param_3);
        }
        else {
          project_model_back(iVar8,param_1,iVar6,param_3);
        }
        local_8 = (byte *)*(undefined2 *)(param_3 + 4);
        for (local_12 = (uint)*(byte *)(param_3 + 1); 0 < (int)local_12; local_12 = local_12 - 1) {
          uVar1 = (uint)*local_8;
          puVar10 = (undefined2 *)&DAT_1db6_707c + uVar1 * 3;
          uVar2 = (uint)local_8[1];
          puVar9 = (undefined2 *)&DAT_1db6_707c + uVar2 * 3;
          if ((int)((undefined2 *)&DAT_1db6_7080)[uVar1 * 3] < 8) {
            if (7 < (int)((undefined2 *)&DAT_1db6_7080)[uVar2 * 3]) {
              clip_near_and_draw(puVar10,puVar9);
            }
          }
          else if ((int)((undefined2 *)&DAT_1db6_7080)[uVar2 * 3] < 8) {
            clip_near_and_draw(puVar9,puVar10);
          }
          else {
            view_line_clip(((undefined2 *)&DAT_1db6_707e)[uVar2 * 3],*puVar9,
                           ((undefined2 *)&DAT_1db6_707e)[uVar1 * 3],*puVar10);
          }
          local_8 = local_8 + 2;
        }
        return 1;
      }
    }
    else if (iVar6 + -0x140 <= iVar8) goto LAB_1000_1420;
  }
  return 0;
}



// ===== project_vertex_far @ 1000:14d0 (size=124) =====

void project_vertex_far(byte param_1,int param_2,int param_3,int param_4,int *param_5,int *param_6)

{
  if (param_1 < 0x80) {
    param_2 = param_6[2] + param_2;
    if ((param_2 < 8) || (0xffe < param_2)) {
LAB_1000_151c:
      param_5[2] = 0;
      return;
    }
    *param_5 = (param_4 * 4 + *param_6) / param_2;
  }
  else {
    param_2 = param_2 - param_6[2];
    if ((param_2 < 8) || (0xffe < param_2)) goto LAB_1000_151c;
    *param_5 = (param_4 * 4 - *param_6) / param_2;
  }
  param_5[1] = (param_6[1] + param_3) / param_2;
  param_5[2] = param_2;
  return;
}



// ===== draw_model_far @ 1000:154c (size=372) =====

/* (facing,?,x,y,model) */

void draw_model_far(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                   byte *param_5)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  uint local_10;
  undefined1 local_d [3];
  byte *local_a;
  
  local_d._1_2_ = param_2;
  local_d[0] = g_view_angle - 0x40;
  iVar3 = mul_sin(local_d._0_2_,param_4);
  iVar3 = -iVar3;
  iVar4 = mul_cos(local_d._0_2_,param_2);
  iVar3 = iVar3 + iVar4;
  if (0x100 < iVar3) {
    iVar4 = mul_cos(local_d._0_2_,param_4);
    iVar5 = mul_sin(local_d._0_2_,param_2);
    iVar4 = iVar4 + iVar5;
    if ((iVar4 < 0x1ebf) && (-0x1ec0 < iVar4)) {
      if (iVar4 < 0) {
        if (iVar4 + 0x140 < -iVar3) {
          return;
        }
      }
      else if (iVar3 < iVar4 + -0x140) {
        return;
      }
      iVar3 = iVar3 / 0x20;
      set_depth_color(iVar3);
      puVar6 = (undefined2 *)&DAT_1db6_707c;
      for (local_10 = (uint)*param_5; 0 < (int)local_10; local_10 = local_10 - 1) {
        puVar6[2] = 0x7fff;
        puVar6 = puVar6 + 3;
      }
      iVar5 = *(int *)(param_5 + 2);
      local_a = *(byte **)(param_5 + 4);
      for (local_10 = (uint)param_5[1]; 0 < (int)local_10; local_10 = local_10 - 1) {
        uVar1 = (uint)*local_a;
        uVar2 = (uint)local_a[1];
        if (((undefined2 *)&DAT_1db6_7080)[uVar1 * 3] == 0x7fff) {
          project_vertex_far(param_1,iVar3,param_3,iVar4,(undefined2 *)&DAT_1db6_707c + uVar1 * 3,
                             (uint)*local_a * 6 + iVar5);
        }
        if (((undefined2 *)&DAT_1db6_7080)[uVar2 * 3] == 0x7fff) {
          project_vertex_far(param_1,iVar3,param_3,iVar4,(undefined2 *)&DAT_1db6_707c + uVar2 * 3,
                             (uint)local_a[1] * 6 + iVar5);
        }
        if ((((undefined2 *)&DAT_1db6_7080)[uVar1 * 3] != 0) &&
           (((undefined2 *)&DAT_1db6_7080)[uVar2 * 3] != 0)) {
          view_line_clip(((undefined2 *)&DAT_1db6_707e)[uVar2 * 3],
                         ((undefined2 *)&DAT_1db6_707c)[uVar2 * 3],
                         ((undefined2 *)&DAT_1db6_707e)[uVar1 * 3],
                         ((undefined2 *)&DAT_1db6_707c)[uVar1 * 3]);
        }
        local_a = local_a + 2;
      }
    }
  }
  return;
}



// ===== view_putpixel @ 1000:16c0 (size=65) =====

void view_putpixel(undefined2 param_1,int param_2,int param_3)

{
  if ((((-0x81 < param_3) && (param_3 < 0x80)) && (-0x41 < param_2)) && (param_2 < 0x40)) {
    radar_putpixel(param_1,(0x40 - param_2) * 2 + 0x80,(param_3 + 0x80) * 2 + 0x40);
  }
  return;
}



// ===== view_outcode @ 1000:1701 (size=53) =====

uint view_outcode(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_2 < -0x80) {
    uVar1 = 1;
  }
  else if (0x7f < param_2) {
    uVar1 = 2;
  }
  if (param_1 < -0x40) {
    uVar1 = uVar1 | 4;
  }
  else if (0x3f < param_1) {
    uVar1 = uVar1 | 8;
  }
  return uVar1;
}



// ===== screen_line_track @ 1000:1736 (size=76) =====

/* draws line, tracks min/max y */

void screen_line_track(int param_1,undefined2 param_2,int param_3,undefined2 param_4)

{
  if (param_3 < DAT_1db6_77bc) {
    DAT_1db6_77bc = param_3;
  }
  else if (DAT_1db6_77b6 < param_3) {
    DAT_1db6_77b6 = param_3;
  }
  if (param_1 < DAT_1db6_77bc) {
    DAT_1db6_77bc = param_1;
  }
  else if (DAT_1db6_77b6 < param_1) {
    DAT_1db6_77b6 = param_1;
  }
  line(param_4,param_3,param_2,param_1);
  return;
}



// ===== view_line_clip @ 1000:1782 (size=335) =====

/* Cohen-Sutherland in view coords (-128..127,-64..63) */

void view_line_clip(int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  uint local_e;
  uint local_c;
  int local_a;
  int local_8;
  
  local_e = view_outcode(param_3,param_4);
  local_c = view_outcode(param_1,param_2);
  while ((local_e != 0 || (local_c != 0))) {
    if ((local_e & local_c) != 0) {
      return;
    }
    uVar1 = local_c;
    if (local_e != 0) {
      uVar1 = local_e;
    }
    if ((uVar1 & 1) == 0) {
      if ((uVar1 & 2) == 0) {
        if ((uVar1 & 4) == 0) {
          if ((uVar1 & 8) != 0) {
            local_a = ((param_2 - param_4) * (0x3f - param_3)) / (param_1 - param_3) + param_4;
            local_8 = 0x3f;
          }
        }
        else {
          local_a = ((param_2 - param_4) * (-0x40 - param_3)) / (param_1 - param_3) + param_4;
          local_8 = -0x40;
        }
      }
      else {
        local_8 = ((param_1 - param_3) * (0x7f - param_4)) / (param_2 - param_4) + param_3;
        local_a = 0x7f;
      }
    }
    else {
      local_8 = ((param_1 - param_3) * (-0x80 - param_4)) / (param_2 - param_4) + param_3;
      local_a = -0x80;
    }
    if (uVar1 == local_e) {
      local_e = view_outcode(local_8,local_a);
      param_4 = local_a;
      param_3 = local_8;
    }
    else {
      param_2 = local_a;
      param_1 = local_8;
      local_c = view_outcode(local_8,local_a);
    }
  }
  screen_line_track((0x3f - param_1) * 2 + 0x80,(param_2 + 0x80) * 2 + 0x40,
                    (0x3f - param_3) * 2 + 0x80,(param_4 + 0x80) * 2 + 0x40);
  return;
}



// ===== flash_step @ 1000:18d2 (size=29) =====

void __cdecl16near flash_step(void)

{
  if (DAT_1db6_1280 != 0) {
    DAT_1db6_1280 = DAT_1db6_1280 + -1;
    FUN_1000_88aa(0,0,DAT_1db6_1280,0);
  }
  return;
}



// ===== flash_start @ 1000:18ef (size=17) =====

void __cdecl16near flash_start(void)

{
  if (g_color16 != 0) {
    DAT_1db6_1280 = 10;
    flash_step();
  }
  return;
}



// ===== FUN_1000_1900 @ 1000:1900 (size=81) =====

void FUN_1000_1900(undefined2 param_1)

{
  FUN_1000_84b5(param_1);
  FUN_1000_b3ba();
  FUN_1000_1f3e();
  if (g_color16 == 0) {
    setcolor(2);
  }
  else {
    setcolor(1);
  }
  rectangle(0x3f,0x7f,0x240,399);
  return;
}



// ===== FUN_1000_1951 @ 1000:1951 (size=109) =====

void __cdecl16near FUN_1000_1951(void)

{
  DAT_1db6_1280 = 0;
  DAT_1db6_77ba = 0xfe;
  DAT_1db6_77bc = 0xfe;
  DAT_1db6_77b8 = 0xfe;
  DAT_1db6_77b6 = 0xfe;
  FUN_1000_1900(0);
  FUN_1000_1900(1);
  if (g_color16 == 0) {
    setcolor(2);
  }
  else {
    setcolor(1);
    FUN_1000_88aa(0,0,0,0);
  }
  if ((g_frame & 1) == 0) {
    DAT_1db6_716c = (undefined2 *)&DAT_1db6_7170;
  }
  else {
    DAT_1db6_716c = (undefined2 *)&DAT_1db6_7496;
  }
  DAT_1db6_7494 = 0;
  DAT_1db6_7492 = 0;
  DAT_1db6_7490 = 0;
  return;
}



// ===== FUN_1000_19be @ 1000:19be (size=33) =====

byte FUN_1000_19be(byte param_1,byte param_2,byte param_3,undefined1 param_4)

{
  out(0xa8,param_4);
  out(0xaa,param_2 & 0xf);
  out(0xac,param_3 & 0xf);
  out(0xae,param_1 & 0xf);
  return param_1 & 0xf;
}



// ===== FUN_1000_19df @ 1000:19df (size=73) =====

void __cdecl16near FUN_1000_19df(void)

{
  int iVar1;
  
  g_color16 = 1;
  FUN_1000_88aa(7,0xf,0xf,0xf);
  FUN_1000_88aa(0,0,0,0);
  for (iVar1 = 1; iVar1 < 7; iVar1 = iVar1 + 1) {
    FUN_1000_88aa(iVar1,0,0x10 - iVar1,0);
  }
  return;
}



// ===== FUN_1000_1a28 @ 1000:1a28 (size=180) =====

void __cdecl16near FUN_1000_1a28(void)

{
  int iVar1;
  undefined2 local_6;
  undefined2 local_4;
  
  g_color16 = 1;
  local_6 = FUN_1000_b1f6(0x1282,0x1db6,0xa59c,0x1000);
  iVar1 = FUN_1000_c216(0x4c90);
  if (iVar1 < 0) {
    FUN_1000_04fb(1);
  }
  local_4 = 1;
  FUN_1000_afb3(&local_6);
  iVar1 = graphresult();
  if (iVar1 != 0) {
    local_4 = 0;
    FUN_1000_afb3(&local_6);
    if (DAT_1db6_00a0 == 0) {
      g_color16 = 0;
      goto LAB_1000_1ac3;
    }
    outportb(0x6a,1);
  }
  FUN_1000_19df();
LAB_1000_1ac3:
  setfillstyle(1,0);
  DAT_1db6_127e = 0;
  return;
}



// ===== FUN_1000_1adc @ 1000:1adc (size=51) =====

void __cdecl16near FUN_1000_1adc(void)

{
  FUN_1000_88aa(0,0,0,0);
  FUN_1000_84b5(0);
  FUN_1000_b3ba();
  FUN_1000_84b5(1);
  FUN_1000_b3ba();
  FUN_1000_b31b();
  return;
}



// ===== radar_putpixel @ 1000:1b0f (size=75) =====

/* buffered for erase */

void radar_putpixel(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  DAT_1db6_7490 = DAT_1db6_7490 + 1;
  if (199 < DAT_1db6_7490) {
    cprintf((char *)s_putpixel2_____Not_enouth_buffer__1db6_1289);
    FUN_1000_018d();
  }
  *DAT_1db6_716c = param_3;
  DAT_1db6_716c = DAT_1db6_716c + 1;
  *DAT_1db6_716c = param_2;
  DAT_1db6_716c = DAT_1db6_716c + 1;
  FUN_1000_8ac4(param_3,param_2,param_1);
  return;
}



// ===== FUN_1000_1b5a @ 1000:1b5a (size=145) =====

void __cdecl16near FUN_1000_1b5a(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int local_a;
  
  if ((g_frame & 1) == 0) {
    puVar2 = (undefined2 *)&DAT_1db6_7496;
    DAT_1db6_716c = (undefined2 *)&DAT_1db6_7496;
    DAT_1db6_7492 = DAT_1db6_7490;
    local_a = DAT_1db6_7494;
    while (local_a != 0) {
      puVar1 = puVar2;
      puVar3 = puVar2 + 1;
      puVar2 = puVar2 + 2;
      FUN_1000_8ac4(*puVar1,*puVar3,0);
      local_a = local_a + -1;
    }
  }
  else {
    puVar2 = (undefined2 *)&DAT_1db6_7170;
    DAT_1db6_716c = (undefined2 *)&DAT_1db6_7170;
    DAT_1db6_7494 = DAT_1db6_7490;
    local_a = DAT_1db6_7492;
    while (local_a != 0) {
      puVar1 = puVar2;
      puVar3 = puVar2 + 1;
      puVar2 = puVar2 + 2;
      FUN_1000_8ac4(*puVar1,*puVar3,0);
      local_a = local_a + -1;
    }
  }
  DAT_1db6_7490 = 0;
  return;
}



// ===== FUN_1000_1beb @ 1000:1beb (size=212) =====

void __cdecl16near FUN_1000_1beb(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  undefined2 *puVar5;
  
  flash_step();
  if ((g_frame & 1) == 0) {
    FUN_1000_8492(0);
    FUN_1000_84b5(1);
  }
  else {
    FUN_1000_8492(1);
    FUN_1000_84b5(0);
  }
  FUN_1000_1b5a();
  if ((DAT_0000_054c & 2) == 0) {
    FUN_1000_86ef(0x40,DAT_1db6_77ba,0x23f,DAT_1db6_77b8);
  }
  else {
    out(0x7c,0x80);
    out(0x7e,0);
    out(0x7e,0);
    out(0x7e,0);
    out(0x7e,0);
    puVar2 = (undefined2 *)(DAT_1db6_77ba * 0x50 + 8);
    iVar3 = (DAT_1db6_77b8 - DAT_1db6_77ba) + 1;
    do {
      puVar5 = puVar2;
      for (iVar4 = 0x20; iVar4 != 0; iVar4 = iVar4 + -1) {
        puVar1 = puVar5;
        puVar5 = puVar5 + 1;
        *puVar1 = 0xa800;
      }
      puVar2 = puVar2 + 0x28;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    out(0x7c,0);
  }
  DAT_1db6_77ba = DAT_1db6_77bc;
  DAT_1db6_77b8 = DAT_1db6_77b6;
  FUN_1000_1e97();
  DAT_1db6_77b6 = 0xfe;
  DAT_1db6_77bc = 0xfe;
  return;
}



// ===== radar_plot_cur @ 1000:1cc0 (size=172) =====

void __cdecl16near radar_plot_cur(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 unaff_BP;
  char local_7;
  
  _local_7 = CONCAT21(unaff_BP,pl_angle - 0x40);
  iVar1 = mul_cos(_local_7,cur_x);
  iVar2 = mul_sin(_local_7,cur_y);
  iVar3 = mul_sin(_local_7,cur_x);
  iVar3 = -iVar3;
  iVar4 = mul_cos(_local_7,cur_y);
  uVar5 = (iVar1 + iVar2 + 0x2000) / 0x80;
  uVar6 = (0x1fff - (iVar3 + iVar4)) / 0x80;
  if ((((0 < (int)uVar5) && (uVar5 < 0x7f)) && (0 < (int)uVar6)) && (uVar6 < 0x7f)) {
    radar_putpixel(0xf,uVar6,uVar5 + 0x100);
    radar_putpixel(0xf,uVar6 + 1,uVar5 + 0x100);
    radar_putpixel(0xf,uVar6,uVar5 + 0x101);
    radar_putpixel(0xf,uVar6 + 1,uVar5 + 0x101);
  }
  return;
}



// ===== FUN_1000_1d6c @ 1000:1d6c (size=299) =====

void FUN_1000_1d6c(int *param_1,int *param_2,byte param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (param_3 < 0x80) {
    if (param_3 < 0x40) {
      if (param_3 < 0x20) {
        iVar2 = 0x17f;
        iVar3 = 0x40 - (uint)*(byte *)(param_3 + 0x12df);
        goto LAB_1000_1e76;
      }
      uVar1 = (uint)*(byte *)(0x12fe - (uint)param_3);
    }
    else {
      if (0x5f < param_3) {
        iVar2 = 0x100;
        iVar3 = 0x40 - (uint)*(byte *)(0x135f - (uint)param_3);
        goto LAB_1000_1e76;
      }
      uVar1 = -(uint)*(byte *)((int)(undefined2 *)&DAT_1db6_127e + (uint)param_3);
    }
    iVar2 = uVar1 + 0x140;
    iVar3 = 0;
  }
  else {
    if (param_3 < 0xc0) {
      if (param_3 < 0xa0) {
        iVar2 = 0x100;
        iVar3 = *(byte *)(param_3 + 0x125f) + 0x40;
        goto LAB_1000_1e76;
      }
      uVar1 = -(uint)*(byte *)(0x137e - (uint)param_3);
    }
    else {
      if (0xdf < param_3) {
        iVar2 = 0x17f;
        iVar3 = *(byte *)(0x13df - (uint)param_3) + 0x40;
        goto LAB_1000_1e76;
      }
      uVar1 = (uint)*(byte *)(param_3 + 0x11fe);
    }
    iVar2 = uVar1 + 0x140;
    iVar3 = 0x7f;
  }
LAB_1000_1e76:
  line(iVar2,iVar3,0x140,0x40);
  *param_2 = iVar2;
  *param_1 = iVar3;
  return;
}



// ===== FUN_1000_1e97 @ 1000:1e97 (size=167) =====

void __cdecl16near FUN_1000_1e97(void)

{
  FUN_1000_218c(0);
  setcolor(0);
  line(DAT_1db6_12b2,DAT_1db6_12b4,0x140,0x40);
  line(DAT_1db6_12b6,DAT_1db6_12b8,0x140,0x40);
  DAT_1db6_12b2 = DAT_1db6_12aa;
  DAT_1db6_12b4 = DAT_1db6_12ac;
  DAT_1db6_12b6 = DAT_1db6_12ae;
  DAT_1db6_12b8 = DAT_1db6_12b0;
  setcolor(2);
  FUN_1000_1d6c((undefined2 *)&DAT_1db6_12ac,(undefined2 *)&DAT_1db6_12aa,
                (g_view_angle - pl_angle) + ' ');
  FUN_1000_1d6c((undefined2 *)&DAT_1db6_12b0,(undefined2 *)&DAT_1db6_12ae,
                (g_view_angle - pl_angle) + '`');
  rectangle(0x100,0,0x17f,0x7f);
  return;
}



// ===== FUN_1000_1f3e @ 1000:1f3e (size=55) =====

void __cdecl16near FUN_1000_1f3e(void)

{
  if (g_color16 == 0) {
    setcolor(2);
  }
  else {
    setcolor(1);
  }
  rectangle(0x100,0,0x17f,0x7f);
  return;
}



// ===== FUN_1000_1f75 @ 1000:1f75 (size=145) =====

void FUN_1000_1f75(int param_1,int param_2,int param_3,int param_4)

{
  if (param_4 < -0x80) {
    param_3 = ((param_1 - param_3) * (-0x80 - param_4)) / (param_2 - param_4) + param_3;
    param_4 = -0x80;
  }
  else if (0x7f < param_2) {
    if (0x7f < param_4) {
      return;
    }
    param_1 = ((param_1 - param_3) * (0x7f - param_4)) / (param_2 - param_4) + param_3;
    param_2 = 0x7f;
  }
  line((param_4 + 0x80) * 2 + 0x40,(0x3f - param_3) * 2 + 0x80,(param_2 + 0x80) * 2 + 0x40,
       (0x3f - param_1) * 2 + 0x80);
  return;
}



// ===== FUN_1000_2006 @ 1000:2006 (size=390) =====

void FUN_1000_2006(int param_1)

{
  uint uVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = DAT_1db6_77c0;
  iVar2 = DAT_1db6_77be;
  uVar4 = DAT_1db6_12bc;
  uVar1 = DAT_1db6_12ba;
  if (param_1 == 0) {
    setcolor(0);
    goto LAB_1000_2136;
  }
  bVar3 = g_pl_vel_angle - g_view_angle;
  if ((bVar3 < 0x40) || (0xc0 < bVar3)) {
    iVar5 = 1;
  }
  else {
    iVar5 = 0;
  }
  if (bVar3 < 0x20) {
    uVar4 = -(uint)*(byte *)(bVar3 + 0x1300);
  }
  else if (bVar3 < 0x40) {
LAB_1000_20b2:
    uVar4 = 0xff80;
  }
  else if (bVar3 < 0x60) {
LAB_1000_20c1:
    uVar4 = 0x7f;
  }
  else if (bVar3 < 0x80) {
    uVar4 = (uint)*(byte *)(0x1380 - (uint)bVar3);
  }
  else if (bVar3 < 0xa0) {
    uVar4 = -(uint)*(byte *)((int)(undefined2 *)&DAT_1db6_1280 + (uint)bVar3);
  }
  else {
    if (bVar3 < 0xc0) goto LAB_1000_20b2;
    if (bVar3 < 0xe1) goto LAB_1000_20c1;
    uVar4 = (uint)*(byte *)((-(uint)bVar3 & 0xff) + 0x1300);
  }
  DAT_1db6_12bc = DAT_1db6_12ba;
  DAT_1db6_77c0 = DAT_1db6_77be;
  if (((uVar4 == 0xff80) || (uVar4 == 0x7f)) && ((g_frame & 1) != 0)) {
    DAT_1db6_12ba = uVar4;
    DAT_1db6_12bc = uVar1;
    DAT_1db6_77be = iVar5;
    DAT_1db6_77c0 = iVar2;
    return;
  }
  DAT_1db6_12ba = uVar4;
  DAT_1db6_77be = iVar5;
  if (g_color16 == 0) {
    setcolor(0xf);
  }
  else {
    setcolor(1);
  }
LAB_1000_2136:
  if (iVar5 == 0) {
    FUN_1000_1f75(0x27,uVar4,0x2b,uVar4 - 2);
    FUN_1000_1f75(0x2b,uVar4 + 2,0x27,uVar4);
  }
  else {
    FUN_1000_1f75(0x2b,uVar4,0x27,uVar4 - 2);
    FUN_1000_1f75(0x27,uVar4 + 2,0x2b,uVar4);
  }
  return;
}



// ===== FUN_1000_218c @ 1000:218c (size=517) =====

void FUN_1000_218c(int param_1)

{
  short sVar1;
  short sVar2;
  
  FUN_1000_2006(param_1);
  sVar1 = DAT_1db6_77c2;
  if (param_1 == 0) {
    sVar2 = DAT_1db6_77c4;
  }
  else {
    DAT_1db6_77c4 = DAT_1db6_77c2;
    DAT_1db6_77c2 = g_pl_turret_dir;
    if (DAT_1db6_6e62 == 0) {
      DAT_1db6_77c2 = g_pl_turret_dir;
      DAT_1db6_77c4 = sVar1;
      return;
    }
    sVar2 = g_pl_turret_dir;
    if ((g_pl_reload_cnt & 1U) != 0) {
      DAT_1db6_77c2 = g_pl_turret_dir;
      DAT_1db6_77c4 = sVar1;
      return;
    }
  }
  if (param_1 == 0) {
    setcolor(0);
  }
  else if (g_color16 == 0) {
    if (g_pl_turret_turning == 0) {
      setcolor(2);
    }
    else {
      setcolor(0xf);
    }
  }
  else if (g_pl_turret_turning == 0) {
    setcolor(3);
  }
  else {
    setcolor(1);
  }
  if (sVar2 == 0) {
    line(0x128,0xd0,0x134,0xcc);
    line(0x128,0xd0,0x134,0xd4);
  }
  else {
    line(0x158,0xd0,0x14c,0xcc);
    line(0x158,0xd0,0x14c,0xd4);
  }
  if (param_1 == 0) {
    setcolor(0);
  }
  else if (g_color16 == 0) {
    if (DAT_1db6_6dca == 0) {
      setcolor(2);
    }
    else {
      setcolor(0xf);
    }
  }
  else if (DAT_1db6_6dca == 0) {
    setcolor(5);
  }
  else {
    setcolor(1);
  }
  line(0x128,0x11c,0x158,0x11c);
  line(0x128,0xd8,0x158,0xd8);
  line(0x140,0xc6,0x140,0xd8);
  line(0x140,0x12e,0x140,0x11c);
  line(0x128,0xd8,0x128,0xe0);
  line(0x158,0xd8,0x158,0xe0);
  line(0x128,0x11c,0x128,0x114);
  line(0x158,0x11c,0x158,0x114);
  return;
}



// ===== cur_hits_obstacle @ 1000:2391 (size=105) =====

/* (r) */

undefined2 cur_hits_obstacle(int param_1)

{
  int iVar1;
  int iVar2;
  int local_c;
  
  param_1 = param_1 + 0x80;
  local_c = DAT_1db6_7816;
  iVar2 = 0x77c6;
  while( true ) {
    if (local_c < 1) {
      return 0;
    }
    iVar1 = cur_x - *(int *)(iVar2 + 2);
    if ((((-iVar1 == param_1 || -param_1 < iVar1) && (iVar1 <= param_1)) &&
        (iVar1 = cur_y - *(int *)(iVar2 + 4), -iVar1 == param_1 || -param_1 < iVar1)) &&
       (iVar1 <= param_1)) break;
    local_c = local_c + -1;
    iVar2 = iVar2 + 10;
  }
  return 1;
}



// ===== FUN_1000_23fa @ 1000:23fa (size=49) =====

undefined2 __cdecl16near FUN_1000_23fa(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0x77c6;
  iVar3 = DAT_1db6_7816;
  while( true ) {
    if (iVar3 < 1) {
      return 0;
    }
    iVar1 = FUN_1000_3032(*(undefined2 *)(iVar2 + 1),0x1822,*(undefined2 *)(iVar2 + 4),
                          *(undefined2 *)(iVar2 + 2));
    if (iVar1 != 0) break;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 10;
  }
  return 1;
}



// ===== FUN_1000_242b @ 1000:242b (size=113) =====

void __cdecl16near FUN_1000_242b(void)

{
  uint3 uVar1;
  uint unaff_BP;
  int iVar2;
  int iVar3;
  byte local_7;
  
  _local_7 = (uint3)unaff_BP << 8;
  iVar2 = 0x77c6;
  for (iVar3 = DAT_1db6_7816; 0 < iVar3; iVar3 = iVar3 + -1) {
    movmem(iVar2,(byte *)&cur_status,10);
    cur_rel_to_player();
    uVar1 = (uint3)_local_7 >> 8;
    _local_7 = CONCAT21((int)uVar1,cur_angle - g_view_angle);
    draw_model_at_cur(0,_local_7,
                      ((int)((uint)(byte)(cur_angle - g_view_angle) % 0x80) >> 3) * 6 + 0x17c2);
    movmem((byte *)&cur_status,iVar2,10);
    iVar2 = iVar2 + 10;
  }
  return;
}



// ===== FUN_1000_249c @ 1000:249c (size=64) =====

void __cdecl16near FUN_1000_249c(void)

{
  int iVar1;
  int iVar2;
  
  DAT_1db6_7816 = 8;
  iVar1 = 0x77c6;
  for (iVar2 = 0; iVar2 < 8; iVar2 = iVar2 + 1) {
    *(undefined1 *)(iVar1 + 1) = 0;
    *(int *)(iVar1 + 2) = ((undefined2 *)&DAT_1db6_1322)[iVar2 * 2] << 5;
    *(int *)(iVar1 + 4) = ((undefined2 *)&DAT_1db6_1324)[iVar2 * 2] << 5;
    iVar1 = iVar1 + 10;
  }
  return;
}



// ===== FUN_1000_24dc @ 1000:24dc (size=79) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_24dc(char param_1,undefined2 param_2,undefined2 param_3)

{
  char *pcVar1;
  
  if (DAT_1db6_7824 < DAT_1db6_784e) {
    DAT_1db6_7824 = DAT_1db6_7824 + 1;
    for (pcVar1 = (char *)&DAT_1db6_7826; *pcVar1 != '\0'; pcVar1 = pcVar1 + 10) {
    }
    _DAT_1db6_7850 = *(undefined2 *)(DAT_1db6_6daa * 2 + 0x18a2);
    *pcVar1 = '\x01';
    pcVar1[6] = DAT_1db6_7850;
    *(undefined2 *)(pcVar1 + 2) = param_3;
    *(undefined2 *)(pcVar1 + 4) = param_2;
    pcVar1[1] = param_1;
    pcVar1[7] = '(';
  }
  return;
}



// ===== FUN_1000_252b @ 1000:252b (size=230) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_252b(char param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined2 unaff_BP;
  undefined1 local_3;
  
  if (DAT_1db6_6daa < 6) {
    uVar1 = 3;
  }
  else {
    uVar1 = 4;
  }
  _local_3 = CONCAT21(unaff_BP,uVar1);
  iVar2 = cur_hits_player(0xc0);
  if (iVar2 == 0) {
    if (DAT_1db6_7818 == 0) {
      iVar2 = mul_cos_big(_cur_angle,0xb0);
      _cur_angle = CONCAT21(cur_x + iVar2,cur_angle);
      iVar2 = mul_sin_big(_cur_angle,0xb0);
      cur_y = cur_y + iVar2;
    }
    else {
      iVar2 = mul_cos_big(_cur_angle,0x70);
      _cur_angle = CONCAT21(cur_x + iVar2,cur_angle);
      iVar2 = mul_sin_big(_cur_angle,0x70);
      cur_y = cur_y + iVar2;
    }
  }
  iVar2 = cur_hits_obstacle(0xa0);
  if ((iVar2 != 0) || (iVar2 = cur_hits_hq(0xa0), iVar2 != 0)) {
    iVar2 = rand();
    if ((iVar2 >> 1 & 1U) == 0) {
      cur_status = 3;
    }
    else {
      cur_status = 2;
    }
    DAT_1db6_6dbe = 0x28;
    iVar2 = mul_cos_big(_cur_angle,0x70);
    _cur_angle = CONCAT21(cur_x - iVar2,cur_angle);
    iVar2 = mul_sin_big(_cur_angle,0x70);
    cur_y = cur_y - iVar2;
    return;
  }
  iVar2 = cur_turn_toward(_local_3,param_1 + -0x80);
  if (iVar2 == 0) {
    return;
  }
  if (DAT_1db6_6dbe == '\0') {
    DAT_1db6_6dbe = DAT_1db6_7850;
    FUN_1000_2e12(0x200,0x14,0xe);
    return;
  }
  return;
}



// ===== FUN_1000_2611 @ 1000:2611 (size=121) =====

undefined2 __cdecl16near FUN_1000_2611(void)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  char local_8;
  
  puVar2 = (undefined1 *)&DAT_1db6_7826;
  iVar3 = DAT_1db6_7824;
  do {
    if (iVar3 < 1) {
      return 0;
    }
    switch(*puVar2) {
    case 0:
      break;
    default:
      iVar3 = iVar3 + -1;
      iVar1 = FUN_1000_3032(0x2100,0x2130,*(undefined2 *)(puVar2 + 4),*(undefined2 *)(puVar2 + 2));
      if (iVar1 != 0) {
        iVar3 = FUN_1000_30e5(*(undefined2 *)(puVar2 + 1));
        if (iVar3 < (int)(uint)(byte)puVar2[7]) {
          local_8 = (char)iVar3;
          puVar2[7] = puVar2[7] - local_8;
        }
        else {
          *puVar2 = 4;
          puVar2[6] = 0;
          FUN_1000_468c(1000);
          flash_start();
        }
        return 1;
      }
      break;
    case 4:
      iVar3 = iVar3 + -1;
    }
    puVar2 = puVar2 + 10;
  } while( true );
}



// ===== FUN_1000_2694 @ 1000:2694 (size=335) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool __cdecl16near FUN_1000_2694(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  uint unaff_BP;
  char *pcVar6;
  int local_a;
  byte local_7;
  undefined2 uVar7;
  
  _local_7 = (uint3)unaff_BP << 8;
  local_a = DAT_1db6_7824;
  pcVar6 = (char *)&DAT_1db6_7826;
  do {
    if (local_a < 1) {
      return 0 < DAT_1db6_7824;
    }
    if (*pcVar6 != '\0') {
      local_a = local_a + -1;
      movmem(pcVar6,(byte *)&cur_status,10);
      if (cur_status == 4) {
        cur_status = 0;
        DAT_1db6_7824 = DAT_1db6_7824 + -1;
        spawn_explosion(0,0,0);
      }
      else {
        uVar2 = atan2(cur_y,cur_x);
        uVar7 = (undefined2)((uint3)_local_7 >> 8);
        uVar1 = uVar7;
        _local_7 = CONCAT21(uVar7,uVar2);
        iVar3 = cur_dist_cheb();
        if (iVar3 < 0x2fff) {
          cur_check_in_sight(_local_7);
        }
        if (DAT_1db6_6dbe != 0) {
          DAT_1db6_6dbe = DAT_1db6_6dbe - 1;
        }
        if ((cur_status == 3) || (cur_status == 2)) {
          iVar4 = cur_hits_player(0xc0);
          if (iVar4 == 0) {
            if (DAT_1db6_6dbe < 0x15) {
              if (DAT_1db6_6dbe == 0) goto LAB_1000_2720;
              if (cur_status == 3) {
                _cur_angle = CONCAT21(cur_x,cur_angle - 3);
              }
              else {
                _cur_angle = CONCAT21(cur_x,cur_angle + 3);
              }
            }
            else {
              iVar4 = mul_cos_big(_cur_angle,0x70);
              _cur_angle = CONCAT21(cur_x - iVar4,cur_angle);
              iVar4 = mul_sin_big(_cur_angle,0x70);
              cur_y = cur_y - iVar4;
            }
          }
          else {
LAB_1000_2720:
            cur_status = 1;
          }
        }
        else {
          FUN_1000_252b(_local_7,iVar3);
        }
        cur_rel_to_player();
        if (iVar3 < 0x2d40) {
          bVar5 = cur_angle - (g_view_angle - 0x40);
          _local_7 = CONCAT21(uVar1,bVar5);
          radar_plot_cur();
          draw_model_at_cur(0,_local_7,((int)((uint)bVar5 % 0x80) >> 3) * 6 + 0x20d0);
        }
      }
      movmem((byte *)&cur_status,pcVar6,10);
    }
    pcVar6 = pcVar6 + 10;
  } while( true );
}



// ===== FUN_1000_27e3 @ 1000:27e3 (size=46) =====

void __cdecl16near FUN_1000_27e3(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  DAT_1db6_7824 = 0;
  DAT_1db6_784e = 1;
  DAT_1db6_7818 = 1;
  puVar1 = (undefined1 *)&DAT_1db6_7826;
  for (iVar2 = 0; iVar2 < 4; iVar2 = iVar2 + 1) {
    *puVar1 = 0;
    puVar1[6] = 0;
    puVar1 = puVar1 + 10;
  }
  return;
}



// ===== FUN_1000_2811 @ 1000:2811 (size=102) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_2811(char param_1,byte param_2,undefined2 param_3,undefined2 param_4)

{
  char *pcVar1;
  
  if (DAT_1db6_78a4 < DAT_1db6_7852) {
    DAT_1db6_78a4 = DAT_1db6_78a4 + 1;
    for (pcVar1 = (char *)&DAT_1db6_7854; *pcVar1 != '\0'; pcVar1 = pcVar1 + 10) {
    }
    _DAT_1db6_78a6 = *(undefined2 *)(DAT_1db6_6daa * 2 + 0x21b0);
    *pcVar1 = (param_2 & 3) + 1;
    pcVar1[6] = '\x14';
    *(undefined2 *)(pcVar1 + 2) = param_4;
    *(undefined2 *)(pcVar1 + 4) = param_3;
    pcVar1[1] = param_2 * '@' + ' ';
    pcVar1[7] = '\x1e';
    pcVar1[8] = param_1;
  }
  return;
}



// ===== FUN_1000_2877 @ 1000:2877 (size=108) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16near FUN_1000_2877(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = cur_hits_obstacle(0xa0);
  if ((iVar1 == 0) && (iVar1 = cur_hits_hq(0xa0), iVar1 == 0)) {
    return 0;
  }
  if (cur_status == 0xb) {
    uVar2 = rand();
    if ((uVar2 & 2) == 0) {
      cur_status = 10;
    }
    else {
      cur_status = 9;
    }
  }
  else {
    uVar2 = rand();
    if ((uVar2 & 2) == 0) {
      cur_status = 8;
    }
    else {
      cur_status = 7;
    }
  }
  DAT_1db6_6dbe = 0x28;
  iVar1 = mul_cos_big(_cur_angle,0x90);
  _cur_angle = CONCAT21(cur_x - iVar1,cur_angle);
  iVar1 = mul_sin_big(_cur_angle,0x90);
  cur_y = cur_y - iVar1;
  return 1;
}



// ===== FUN_1000_28e3 @ 1000:28e3 (size=163) =====

void FUN_1000_28e3(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    cur_status = 0xb;
    DAT_1db6_6dbe = 0;
    return;
  }
  if (DAT_1db6_6dbe == 0) {
    if (cur_status == 5) {
      cur_status = 6;
      DAT_1db6_6dbe = 0x28;
      return;
    }
    cur_status = 5;
    DAT_1db6_6dbe = 0x18;
switchD_1000_294c_caseD_5:
    cur_angle = cur_angle - 4;
    return;
  }
  if (((5 < (int)(0x14 - (uint)DAT_1db6_6dbe)) && ((DAT_1db6_6dc0 & 0x80) != 0)) &&
     (iVar1 = FUN_1000_2877(), iVar1 != 0)) {
    return;
  }
  switch(cur_status) {
  case 1:
    cur_x = cur_x + 0x90;
    break;
  case 2:
    cur_x = cur_x + -0x90;
    break;
  case 3:
    cur_x = cur_x + -0x90;
    goto LAB_1000_297f;
  case 4:
    cur_x = cur_x + 0x90;
LAB_1000_297f:
    cur_y = cur_y + -0x90;
    return;
  case 5:
    goto switchD_1000_294c_caseD_5;
  default:
    goto switchD_1000_294c_default;
  }
  cur_y = cur_y + 0x90;
switchD_1000_294c_default:
  return;
}



// ===== FUN_1000_2990 @ 1000:2990 (size=253) =====

void FUN_1000_2990(int param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = false;
  if (param_1 != 0) {
    cur_status = 0xb;
    DAT_1db6_6dbe = 0;
    return;
  }
  if (DAT_1db6_6dbe == '\0') {
    cur_angle = cur_angle - 4;
    if ((uint)cur_angle % 0x40 == 0) {
      DAT_1db6_6dbe = 0x28;
      return;
    }
    return;
  }
  if (cur_angle == 0x80) {
    cur_x = cur_x + -0x90;
    if (param_2 < 0x2000) {
      bVar1 = -1 < cur_x;
    }
    goto LAB_1000_2a52;
  }
  if (cur_angle < 0x81) {
    if (cur_angle == 0) {
      cur_x = cur_x + 0x90;
      if (param_2 < 0x2000) {
        bVar1 = cur_x < 1;
      }
      goto LAB_1000_2a52;
    }
    if (cur_angle == 0x40) {
      cur_y = cur_y + 0x90;
      if (param_2 < 0x2000) {
        bVar1 = cur_y < 1;
      }
      goto LAB_1000_2a52;
    }
  }
  else if (cur_angle == 0xc0) {
    cur_y = cur_y + -0x90;
    if (param_2 < 0x2000) {
      bVar1 = -1 < cur_y;
    }
    goto LAB_1000_2a52;
  }
  cprintf((char *)s_scout_____Bad_angle__1db6_21be);
LAB_1000_2a52:
  if (bVar1) {
    cur_status = 0xb;
    DAT_1db6_6dbe = '\0';
    FUN_1000_3bcb(DAT_1db6_6dc0 & 0x7f);
  }
  return;
}



// ===== FUN_1000_2a8d @ 1000:2a8d (size=68) =====

void FUN_1000_2a8d(uint param_1)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = (byte *)&DAT_1db6_7854;
  for (iVar2 = DAT_1db6_78a4; 0 < iVar2; iVar2 = iVar2 + -1) {
    if ((pbVar1[8] & 0x7f) == param_1) {
      if ((*pbVar1 != 0) && (*pbVar1 < 0xb)) {
        *pbVar1 = 0xb;
        pbVar1[6] = 0;
      }
    }
    pbVar1 = pbVar1 + 10;
  }
  return;
}



// ===== FUN_1000_2ad1 @ 1000:2ad1 (size=182) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_2ad1(int param_1,char param_2,int param_3)

{
  undefined2 in_AX;
  undefined1 uVar2;
  int iVar1;
  undefined2 unaff_BP;
  undefined1 local_3;
  
  uVar2 = (undefined1)((uint)in_AX >> 8);
  if (DAT_1db6_6daa < 5) {
    iVar1 = CONCAT11(uVar2,3);
  }
  else {
    iVar1 = CONCAT11(uVar2,4);
  }
  _local_3 = CONCAT21(unaff_BP,(char)iVar1);
  if (param_1 == 0) {
    iVar1 = mul_cos_big(_cur_angle,0x90);
    _cur_angle = CONCAT21(cur_x + iVar1,cur_angle);
    iVar1 = mul_sin_big(_cur_angle,0x90);
    cur_y = cur_y + iVar1;
  }
  uVar2 = (undefined1)((uint)iVar1 >> 8);
  if ((0x2d3f < param_3) || (iVar1 = FUN_1000_2877(), uVar2 = 0, iVar1 == 0)) {
    if (((DAT_1db6_6dc0 & 0x80) == 0) || (DAT_1db6_6dbe == '\0')) {
      iVar1 = cur_turn_toward(_local_3,CONCAT11(uVar2,param_2 + -0x80));
      if ((iVar1 != 0) && (DAT_1db6_6dbe == '\0')) {
        if ((DAT_1db6_6dc0 & 0x80) == 0) {
          DAT_1db6_6dbe = DAT_1db6_78a6 << 1;
        }
        else {
          DAT_1db6_6dbe = DAT_1db6_78a6;
        }
        FUN_1000_2e12(0x240,5,0xd);
      }
    }
    else {
      cur_turn_toward(_local_3,CONCAT11(uVar2,param_2));
    }
  }
  return;
}



// ===== FUN_1000_2b87 @ 1000:2b87 (size=118) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_2b87(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    if (0x14 < DAT_1db6_6dbe) {
      iVar1 = mul_cos_big(_cur_angle,0x90);
      _cur_angle = CONCAT21(cur_x - iVar1,cur_angle);
      iVar1 = mul_sin_big(_cur_angle,0x90);
      cur_y = cur_y - iVar1;
      return;
    }
    if (DAT_1db6_6dbe != 0) {
      if ((cur_status == 8) || (cur_status == 10)) {
        _cur_angle = CONCAT21(cur_x,cur_angle - 3);
        return;
      }
      _cur_angle = CONCAT21(cur_x,cur_angle + 3);
      return;
    }
    if ((cur_status == 8) || (cur_status == 7)) {
      cur_status = 6;
      DAT_1db6_6dbe = 0;
      return;
    }
  }
  cur_status = 0xb;
  return;
}



// ===== FUN_1000_2bfd @ 1000:2bfd (size=124) =====

undefined2 __cdecl16near FUN_1000_2bfd(void)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  char local_8;
  
  pcVar2 = (char *)&DAT_1db6_7854;
  iVar3 = DAT_1db6_78a4;
  do {
    if (iVar3 < 1) {
      return 0;
    }
    if (*pcVar2 != '\0') {
      if (*pcVar2 == '\f') {
        iVar3 = iVar3 + -1;
      }
      else {
        iVar3 = iVar3 + -1;
        if (((pcVar2[8] & 0x80U) != 0) &&
           (iVar1 = FUN_1000_3032(0x2b00,0x2baa,*(undefined2 *)(pcVar2 + 4),
                                  *(undefined2 *)(pcVar2 + 2)), iVar1 != 0)) {
          iVar3 = FUN_1000_30e5(*(undefined2 *)(pcVar2 + 1));
          if (iVar3 < (int)(uint)(byte)pcVar2[7]) {
            local_8 = (char)iVar3;
            pcVar2[7] = pcVar2[7] - local_8;
          }
          else {
            *pcVar2 = '\f';
            pcVar2[6] = '\0';
            FUN_1000_468c(500);
            flash_start();
          }
          return 1;
        }
      }
    }
    pcVar2 = pcVar2 + 10;
  } while( true );
}



// ===== FUN_1000_2c79 @ 1000:2c79 (size=351) =====

bool __cdecl16near FUN_1000_2c79(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  byte bVar4;
  char *pcVar5;
  int local_c;
  undefined1 local_9 [3];
  
  local_c = DAT_1db6_78a4;
  pcVar5 = (char *)&DAT_1db6_7854;
  while (0 < local_c) {
    if (*pcVar5 != '\0') {
      local_c = local_c + -1;
      movmem(pcVar5,(byte *)&cur_status,10);
      if (cur_status == 0xc) {
        cur_status = 0;
        DAT_1db6_78a4 = DAT_1db6_78a4 + -1;
        movmem((byte *)&cur_status,pcVar5,10);
        spawn_explosion(0,0,0);
      }
      else {
        if (DAT_1db6_6dbe != '\0') {
          DAT_1db6_6dbe = DAT_1db6_6dbe + -1;
        }
        iVar1 = cur_dist_cheb();
        local_9._1_2_ = iVar1;
        if (iVar1 < 0x2fff) {
          uVar2 = atan2(cur_y,cur_x);
          local_9[0] = (char)uVar2;
          cur_check_in_sight(uVar2);
        }
        else if (cur_status == 0xb) {
          local_9[0] = atan2(cur_y,cur_x);
        }
        uVar3 = cur_hits_player(0xc0);
        uVar2 = local_9._1_2_;
        switch(cur_status) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
          FUN_1000_28e3(uVar3);
          break;
        case 6:
          FUN_1000_2990(uVar3,local_9._1_2_);
          break;
        case 7:
        case 8:
        case 9:
        case 10:
          FUN_1000_2b87(uVar3);
          break;
        case 0xb:
          FUN_1000_2ad1(uVar3,local_9._0_2_,uVar2);
          break;
        default:
          cprintf((char *)s_linx_____Bad_status__1db6_21d4);
        }
        cur_rel_to_player();
        DAT_1db6_6dc0 = DAT_1db6_6dc0 & 0x7f;
        if ((int)uVar2 < 0x2d40) {
          bVar4 = cur_angle - (g_view_angle - 0x40);
          local_9[0] = bVar4;
          local_9 = (undefined1  [3])CONCAT21(uVar2,local_9[0]);
          radar_plot_cur();
          iVar1 = draw_model_at_cur(0,local_9._0_2_,((int)((uint)bVar4 % 0x80) >> 3) * 6 + 0x2b4a);
          if (iVar1 != 0) {
            DAT_1db6_6dc0 = DAT_1db6_6dc0 | 0x80;
          }
        }
        movmem((byte *)&cur_status,pcVar5,10);
      }
    }
    pcVar5 = pcVar5 + 10;
  }
  return 0 < DAT_1db6_78a4;
}



// ===== FUN_1000_2dee @ 1000:2dee (size=36) =====

void __cdecl16near FUN_1000_2dee(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  DAT_1db6_78a4 = 0;
  DAT_1db6_7852 = 8;
  puVar1 = (undefined1 *)&DAT_1db6_7854;
  for (iVar2 = 0; iVar2 < 8; iVar2 = iVar2 + 1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 10;
  }
  return;
}



// ===== FUN_1000_2e12 @ 1000:2e12 (size=184) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_2e12(uint param_1,char param_2,char param_3)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  char *pcVar4;
  
  if (DAT_1db6_78ba < 6) {
    DAT_1db6_78ba = DAT_1db6_78ba + 1;
    for (pcVar4 = (char *)&DAT_1db6_78bc; *pcVar4 != '\0'; pcVar4 = pcVar4 + 0xe) {
    }
    if (g_phase == 0) {
      cVar1 = '\x01';
    }
    else {
      cVar1 = '\x02';
    }
    *pcVar4 = cVar1;
    pcVar4[6] = param_3;
    pcVar4[8] = '\0';
    *(short *)(pcVar4 + 2) = cur_x;
    *(short *)(pcVar4 + 4) = cur_y;
    pcVar4[7] = param_2;
    param_1 = param_1 >> 1;
    if (g_phase == 0) {
      pcVar4[1] = g_view_angle;
      iVar2 = mul_cos_big(_g_view_angle,param_1);
      *(int *)(pcVar4 + 10) = iVar2 + g_pl_vx / 2;
      iVar2 = mul_sin_big(_g_view_angle,param_1);
      *(int *)(pcVar4 + 0xc) = iVar2 + g_pl_vy / 2;
    }
    else {
      pcVar4[1] = cur_angle;
      uVar3 = mul_cos_big(_cur_angle,param_1);
      *(undefined2 *)(pcVar4 + 10) = uVar3;
      uVar3 = mul_sin_big(_cur_angle,param_1);
      *(undefined2 *)(pcVar4 + 0xc) = uVar3;
    }
    sound_trigger(2);
  }
  return;
}



// ===== FUN_1000_2eca @ 1000:2eca (size=208) =====

void __cdecl16near FUN_1000_2eca(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_10;
  undefined2 local_d;
  int *local_8;
  
  _local_d = CONCAT21(stack0xfff4,g_view_angle - 0x40);
  iVar2 = mul_sin(local_d,cur_x);
  iVar2 = -iVar2;
  iVar3 = mul_cos(local_d,cur_y);
  iVar2 = (iVar2 + iVar3) / 0x20;
  if (0 < iVar2) {
    if (iVar2 < 8) {
      iVar2 = 8;
    }
    iVar3 = mul_cos(local_d,cur_x);
    iVar4 = mul_sin(local_d,cur_y);
    iVar3 = (iVar3 + iVar4) * 4;
    local_8 = (int *)((undefined2 *)&DAT_1db6_2c70)[(uint)DAT_1db6_6dbe * 2];
    for (local_10 = ((undefined2 *)&DAT_1db6_2c6e)[(uint)DAT_1db6_6dbe * 2]; 0 < local_10;
        local_10 = local_10 + -1) {
      iVar4 = *local_8;
      iVar1 = local_8[1];
      view_putpixel(0xf,iVar1 / iVar2,(iVar3 + iVar4) / iVar2);
      view_putpixel(0xf,iVar1 / iVar2,(iVar3 - iVar4) / iVar2);
      local_8 = local_8 + 2;
    }
  }
  return;
}



// ===== FUN_1000_2f9a @ 1000:2f9a (size=152) =====

undefined2 FUN_1000_2f9a(byte param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 local_b [5];
  
  param_3 = param_3 - cur_x;
  local_b._1_2_ = param_3;
  local_b[0] = cur_angle - 0x40;
  iVar1 = mul_cos(local_b._0_2_,param_3);
  param_2 = param_2 - cur_y;
  iVar2 = mul_sin(local_b._0_2_,param_2);
  iVar1 = iVar1 + iVar2;
  iVar2 = *(int *)((((uint)param_1 - (uint)cur_angle & 0xff) % 0x40) * 2 + 0x1822);
  if ((-iVar1 == iVar2 || -iVar2 < iVar1) && (iVar1 <= iVar2)) {
    iVar1 = mul_sin(local_b._0_2_,param_3);
    iVar1 = -iVar1;
    iVar3 = mul_cos(local_b._0_2_,param_2);
    iVar1 = iVar1 + iVar3;
    if ((-iVar1 == iVar2 || -iVar2 < iVar1) && (iVar1 <= iVar2)) {
      return 1;
    }
  }
  return 0;
}



// ===== FUN_1000_3032 @ 1000:3032 (size=179) =====

int FUN_1000_3032(undefined2 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (((DAT_1db6_78b8 != 0) && (DAT_1db6_6dc0 != '\0')) &&
     (iVar1 = FUN_1000_2f9a(param_1,param_3,param_4), iVar1 != 0)) {
    cur_status = 3;
    DAT_1db6_6dbe = 0;
    return 1;
  }
  iVar1 = *(int *)(((uint)cur_angle % 0x40) * 2 + param_2) + 0x20;
  param_4 = param_4 - cur_x;
  if ((-param_4 == iVar1 || -iVar1 < param_4) && (param_4 <= iVar1)) {
    iVar1 = *(int *)(((cur_angle + 0x40 & 0xff) % 0x40) * 2 + param_2) + 0x20;
    param_3 = param_3 - cur_y;
    if ((-param_3 == iVar1 || -iVar1 < param_3) && (param_3 <= iVar1)) {
      DAT_1db6_78b6 = (uint)DAT_1db6_6dbe * 2 + (uint)DAT_1db6_6dbf;
      cur_status = 3;
      DAT_1db6_6dbe = 0;
      return DAT_1db6_78b6;
    }
  }
  return 0;
}



// ===== FUN_1000_30e5 @ 1000:30e5 (size=77) =====

int FUN_1000_30e5(char param_1)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = cur_angle - param_1;
  if (bVar1 < 0x21) {
LAB_1000_3129:
    iVar2 = DAT_1db6_78b6 << 1;
  }
  else {
    if (0x5f < bVar1) {
      if (bVar1 < 0xa1) {
        return DAT_1db6_78b6;
      }
      if (0xdf < bVar1) goto LAB_1000_3129;
    }
    iVar2 = (DAT_1db6_78b6 >> 1) + DAT_1db6_78b6;
  }
  return iVar2;
}



// ===== FUN_1000_3132 @ 1000:3132 (size=71) =====

undefined2 __cdecl16near FUN_1000_3132(void)

{
  int iVar1;
  
  DAT_1db6_78b8 = 1;
  iVar1 = FUN_1000_23fa();
  if (iVar1 == 0) {
    DAT_1db6_78b8 = 0;
    iVar1 = FUN_1000_3c73();
    if (iVar1 == 0) {
      if (cur_status == 1) {
        iVar1 = FUN_1000_2bfd();
        if (iVar1 != 0) {
          return 1;
        }
        iVar1 = FUN_1000_2611();
        if (iVar1 != 0) {
          return 1;
        }
        iVar1 = FUN_1000_38c9();
      }
      else {
        iVar1 = player_check_hit();
      }
      if (iVar1 == 0) {
        return 0;
      }
    }
  }
  return 1;
}



// ===== FUN_1000_3179 @ 1000:3179 (size=288) =====

void __cdecl16near FUN_1000_3179(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  char *pcVar5;
  int iVar6;
  undefined1 local_d [7];
  
  iVar1 = *(int *)((g_frame & 3) * 2 + 0x2c2a);
  pcVar5 = (char *)&DAT_1db6_78bc;
  iVar6 = DAT_1db6_78ba;
  do {
    if (iVar6 < 1) {
      return;
    }
    if (*pcVar5 != '\0') {
      iVar6 = iVar6 + -1;
      movmem(pcVar5,(byte *)&cur_status,10);
      if (cur_status == 3) {
        cur_rel_to_player();
        FUN_1000_2eca();
        DAT_1db6_6dbe = DAT_1db6_6dbe + 1;
        if (3 < DAT_1db6_6dbe) {
LAB_1000_3232:
          cur_status = 0;
          DAT_1db6_78ba = DAT_1db6_78ba + -1;
        }
      }
      else {
        local_d._1_2_ = *(undefined2 *)(pcVar5 + 10);
        cur_x = cur_x + local_d._1_2_;
        iVar3 = *(int *)(pcVar5 + 0xc);
        cur_y = cur_y + iVar3;
        iVar2 = FUN_1000_3132();
        if (iVar2 == 0) {
          cur_x = cur_x + local_d._1_2_;
          cur_y = cur_y + iVar3;
          iVar3 = FUN_1000_3132();
          if (iVar3 != 0) goto LAB_1000_3207;
          DAT_1db6_6dbe = DAT_1db6_6dbe - 1;
          if (DAT_1db6_6dbe == 0) {
            cur_status = 0;
            DAT_1db6_78ba = DAT_1db6_78ba + -1;
          }
        }
        else {
LAB_1000_3207:
          sound_trigger(3);
        }
        if (cur_status != 3) {
          iVar3 = cur_rel_to_player();
          if (iVar3 != 0) goto LAB_1000_3232;
          bVar4 = cur_angle - (g_view_angle - 0x40);
          local_d[0] = bVar4;
          radar_plot_cur();
          DAT_1db6_6dc0 =
               draw_model_at_cur(0,local_d._0_2_,((int)((uint)bVar4 % 0x80) >> 3) * 6 + iVar1);
        }
      }
      movmem((byte *)&cur_status,pcVar5,10);
    }
    pcVar5 = pcVar5 + 0xe;
  } while( true );
}



// ===== FUN_1000_3299 @ 1000:3299 (size=114) =====

void __cdecl16near FUN_1000_3299(void)

{
  int *piVar1;
  int iVar2;
  int local_8;
  
  DAT_1db6_78ba = 0;
  for (iVar2 = 0; iVar2 < 6; iVar2 = iVar2 + 1) {
    ((undefined1 *)&DAT_1db6_78bc)[iVar2 * 0xe] = 0;
  }
  if (DAT_1db6_009e != 0) {
    for (iVar2 = 0; iVar2 < 5; iVar2 = iVar2 + 1) {
      piVar1 = (int *)((undefined2 *)&DAT_1db6_2c70)[iVar2 * 2];
      for (local_8 = ((undefined2 *)&DAT_1db6_2c6e)[iVar2 * 2]; 0 < local_8; local_8 = local_8 + -1)
      {
        *piVar1 = *piVar1 << 5;
        piVar1[1] = piVar1[1] << 5;
        piVar1 = piVar1 + 2;
      }
    }
  }
  return;
}



// ===== cur_turn_toward @ 1000:330b (size=83) =====

/* (step,target) rotate cur.angle(6db9) toward target; 1 if reached */

undefined2 cur_turn_toward(char param_1,byte param_2)

{
  byte bVar1;
  
  bVar1 = param_2 - cur_angle;
  if ((bVar1 & 0x80) == 0) {
    if ((bVar1 - param_1 & 0x80) != 0) {
      cur_angle = param_2;
      return 1;
    }
  }
  else {
    if ((bVar1 + param_1 & 0x80) == 0) {
      cur_angle = param_2;
      return 1;
    }
    param_1 = -param_1;
  }
  cur_angle = cur_angle + param_1;
  return 0;
}



// ===== cur_check_in_sight @ 1000:335e (size=45) =====

/* (angle) set 6dca if angle within +-3 of view */

void cur_check_in_sight(char param_1)

{
  if (((byte)(param_1 - g_view_angle) < 4) || (0xfc < (byte)(param_1 - g_view_angle))) {
    DAT_1db6_6dca = 1;
  }
  return;
}



// ===== cur_dist_cheb @ 1000:338b (size=47) =====

/* max(|x|,|y|) */

int __cdecl16near cur_dist_cheb(void)

{
  int iVar1;
  short sVar2;
  
  iVar1 = cur_x;
  if (cur_x < 0) {
    iVar1 = -cur_x;
  }
  sVar2 = cur_y;
  if (cur_y < 0) {
    sVar2 = -cur_y;
  }
  if (iVar1 < sVar2) {
    iVar1 = sVar2;
  }
  return iVar1;
}



// ===== FUN_1000_33ba @ 1000:33ba (size=795) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_1000_33ba(int param_1,int param_2)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  byte bVar4;
  undefined2 unaff_BP;
  byte local_7;
  
  switch(DAT_1db6_7910) {
  case 0:
    if (param_2 == 0) {
      return 0;
    }
    DAT_1db6_7910 = 3;
    _DAT_1db6_7911 = 0x1fff60;
    DAT_1db6_7914 = 0x1fff;
    DAT_1db6_7918 = 0x14;
    gotoxy(0x20,10);
    cprintf((char *)s_6MISSION_COMPLETED_1db6_3701 + 1);
    gotoxy(0x20,0xc);
    cprintf((char *)s_DOCK_WITH_FRIEND_1db6_3714);
    return 0;
  case 1:
    if (param_2 != 0) {
      return 1;
    }
    DAT_1db6_7916 = DAT_1db6_7916 + -1;
    if (DAT_1db6_7916 != '\0') {
      DAT_1db6_127e = (uint)(byte)(DAT_1db6_7918 - 1) * -0x80;
      DAT_1db6_7918 = DAT_1db6_7918 - 1;
      return 0;
    }
    DAT_1db6_127e = 0;
    DAT_1db6_7918 = 0;
    DAT_1db6_7910 = 2;
    if (g_demo == 0) {
      gotoxy(0x20,10);
      cprintf(0x3726);
      gotoxy(0x24,0xc);
      cprintf(0x3738);
      return 0;
    }
    DAT_1db6_127e = 0;
    DAT_1db6_7910 = 2;
    DAT_1db6_7918 = 0;
    return 0;
  case 2:
    if ((((DAT_1db6_7912 < -0x1fff) || (0x1ffe < DAT_1db6_7912)) || (DAT_1db6_7914 < -0x1fff)) ||
       (0x1ffe < DAT_1db6_7914)) {
      DAT_1db6_7910 = 0;
      return 0;
    }
    if ((0x1df < DAT_1db6_7914) && (DAT_1db6_7918 != -1)) {
      DAT_1db6_7918 = DAT_1db6_7918 + '\x01';
    }
    _cur_angle = CONCAT21(cur_x,DAT_1db6_7911);
    uVar2 = atan2(DAT_1db6_7914,DAT_1db6_7912);
    cur_turn_toward(1,uVar2);
    _DAT_1db6_7911 = CONCAT21(DAT_1db6_7912,cur_angle);
    iVar3 = mul_cos_big(_DAT_1db6_7911,0xc0);
    _DAT_1db6_7911 = CONCAT21(DAT_1db6_7912 + iVar3,DAT_1db6_7911);
    iVar3 = mul_sin_big(_DAT_1db6_7911,0xc0);
    DAT_1db6_7914 = DAT_1db6_7914 + iVar3;
    movmem((undefined1 *)&DAT_1db6_7910,(byte *)&cur_status,10);
    break;
  case 3:
    movmem((undefined1 *)&DAT_1db6_7910,(byte *)&cur_status,10);
    iVar3 = cur_dist_cheb();
    if (iVar3 < 0xc81) {
      if (DAT_1db6_6dc0 < 7) {
        if (DAT_1db6_6dc0 != 0) {
          DAT_1db6_6dc0 = DAT_1db6_6dc0 - 1;
        }
      }
      else {
        DAT_1db6_6dc0 = DAT_1db6_6dc0 - 2;
      }
    }
    else if (DAT_1db6_6dc0 < 0x14) {
      DAT_1db6_6dc0 = DAT_1db6_6dc0 + 2;
    }
    cVar1 = atan2(DAT_1db6_7914,DAT_1db6_7912);
    cur_turn_toward(1,cVar1 + -0x80);
    iVar3 = mul_cos_big(_cur_angle,0x80);
    _cur_angle = CONCAT21(cur_x + iVar3,cur_angle);
    iVar3 = mul_sin_big(_cur_angle,0x80);
    cur_y = cur_y + iVar3;
    iVar3 = cur_hits_player(0x80);
    if (iVar3 != 0) {
      player_start_dock(_cur_angle);
      cur_status = 4;
      DAT_1db6_6dbe = 100;
      DAT_1db6_6dc0 = 0;
      gotoxy(0x20,10);
      cprintf(0x3744);
      gotoxy(0x20,0xc);
      cprintf(0x3756);
      gotoxy(0x1e,10);
      cprintf((char *)s_GOOD_WORK___BONUS_1db6_3768);
      if (param_1 == 0) {
        iVar3 = 1000;
      }
      else {
        iVar3 = 500;
      }
      iVar3 = iVar3 * (DAT_1db6_6da6 + 1);
      FUN_1000_468c(iVar3);
      cprintf(0x377b,iVar3);
      gotoxy(0x1e,0xc);
      cprintf((char *)s_RUSH_INTO_NEXT_MISSION_1db6_377e);
    }
    movmem((byte *)&cur_status,(undefined1 *)&DAT_1db6_7910,10);
    break;
  case 4:
    DAT_1db6_7916 = DAT_1db6_7916 + -1;
    if (DAT_1db6_7916 == '\0') {
      return 1;
    }
    DAT_1db6_127e = (uint)(byte)(DAT_1db6_7918 + 1) * -0x40;
    DAT_1db6_7918 = DAT_1db6_7918 + 1;
    return 0;
  }
  radar_plot_cur();
  bVar4 = cur_angle - (g_view_angle - 0x40);
  _local_7 = CONCAT21(unaff_BP,bVar4);
  draw_model_at_cur((uint)DAT_1db6_6dc0 << 8,_local_7,((int)((uint)bVar4 % 0x80) >> 3) * 6 + 0x4174)
  ;
  return 0;
}



// ===== FUN_1000_36df @ 1000:36df (size=109) =====

void FUN_1000_36df(int param_1)

{
  if (((param_1 != 0) && (g_demo == 0)) && (DAT_1db6_009e == 0)) {
    gotoxy(0x20,10);
    cprintf((char *)s_READY_FOR_MISSION_1db6_3795);
    gotoxy(0x24,0xc);
    cprintf((char *)s_GOOD_LUCK___1db6_37a7);
  }
  DAT_1db6_127e = 0x1400;
  DAT_1db6_7910 = 1;
  DAT_1db6_7916 = 0x14;
  DAT_1db6_7911 = 0x40;
  DAT_1db6_7912 = 0;
  DAT_1db6_7914 = 0;
  DAT_1db6_7918 = 0x14;
  return;
}



// ===== FUN_1000_374c @ 1000:374c (size=83) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_374c(char param_1,undefined2 param_2,undefined2 param_3)

{
  char *pcVar1;
  
  if (DAT_1db6_792e < 2) {
    DAT_1db6_792e = DAT_1db6_792e + 1;
    for (pcVar1 = (char *)&DAT_1db6_791a; *pcVar1 != '\0'; pcVar1 = pcVar1 + 10) {
    }
    _DAT_1db6_7930 = *(undefined2 *)(DAT_1db6_6daa * 2 + 0x41d4);
    *pcVar1 = '\x01';
    pcVar1[6] = DAT_1db6_7930;
    *(undefined2 *)(pcVar1 + 2) = param_3;
    *(undefined2 *)(pcVar1 + 4) = param_2;
    pcVar1[1] = param_1;
    pcVar1[8] = param_1;
    pcVar1[7] = 'd';
  }
  return;
}



// ===== FUN_1000_379f @ 1000:379f (size=298) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000_379f(byte param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  uint uVar5;
  undefined1 uVar6;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined2 local_4;
  
  if (DAT_1db6_6daa < 5) {
    uVar3 = 2;
  }
  else {
    uVar3 = 3;
  }
  iVar4 = cur_hits_player(0xc0);
  if (iVar4 == 0) {
    iVar4 = mul_cos_big(_cur_angle,0x60);
    _cur_angle = CONCAT21(cur_x + iVar4,cur_angle);
    iVar4 = mul_sin_big(_cur_angle,0x60);
    cur_y = cur_y + iVar4;
  }
  iVar4 = cur_hits_obstacle(0xa0);
  if ((iVar4 != 0) || (iVar4 = cur_hits_hq(0xa0), iVar4 != 0)) {
    uVar5 = rand();
    if ((uVar5 & 2) == 0) {
      cur_status = 3;
    }
    else {
      cur_status = 2;
    }
    DAT_1db6_6dbe = 0x28;
    iVar4 = mul_cos_big(_cur_angle,0x60);
    _cur_angle = CONCAT21(cur_x - iVar4,cur_angle);
    iVar4 = mul_sin_big(_cur_angle,0x60);
    cur_y = cur_y - iVar4;
    return;
  }
  bVar1 = cur_angle;
  local_4 = CONCAT11(cur_angle,uVar3);
  if (param_2 < 0xfff) {
    uVar6 = (undefined1)((uint)param_1 - (uint)cur_angle >> 8);
    if (((uint)param_1 - (uint)cur_angle & 0x80) == 0) {
      cur_turn_toward(local_4,CONCAT11(uVar6,param_1 - 0x40));
      uVar6 = extraout_AH_00;
    }
    else {
      cur_turn_toward(local_4,CONCAT11(uVar6,param_1 + 0x40));
      uVar6 = extraout_AH;
    }
  }
  else {
    cur_turn_toward(local_4,param_1 + 0x80);
    uVar6 = extraout_AH_01;
  }
  bVar2 = cur_angle;
  DAT_1db6_6dc0 = DAT_1db6_6dc0 + (cur_angle - bVar1);
  local_4 = CONCAT11(cur_angle,uVar3);
  _cur_angle = CONCAT21(cur_x,DAT_1db6_6dc0);
  iVar4 = cur_turn_toward(local_4,CONCAT11(uVar6,param_1 + 0x80));
  if ((iVar4 != 0) && (DAT_1db6_6dbe == '\0')) {
    DAT_1db6_6dbe = DAT_1db6_7930;
    FUN_1000_2e12(0x220,0x28,0x11);
  }
  DAT_1db6_6dc0 = cur_angle;
  _cur_angle = CONCAT21(cur_x,bVar2);
  return;
}



// ===== FUN_1000_38c9 @ 1000:38c9 (size=121) =====

undefined2 __cdecl16near FUN_1000_38c9(void)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  char local_8;
  
  puVar2 = (undefined1 *)&DAT_1db6_791a;
  iVar3 = DAT_1db6_792e;
  do {
    if (iVar3 < 1) {
      return 0;
    }
    switch(*puVar2) {
    case 0:
      break;
    default:
      iVar3 = iVar3 + -1;
      iVar1 = FUN_1000_3032(0x4a00,0x4a62,*(undefined2 *)(puVar2 + 4),*(undefined2 *)(puVar2 + 2));
      if (iVar1 != 0) {
        iVar3 = FUN_1000_30e5(*(undefined2 *)(puVar2 + 1));
        if (iVar3 < (int)(uint)(byte)puVar2[7]) {
          local_8 = (char)iVar3;
          puVar2[7] = puVar2[7] - local_8;
        }
        else {
          *puVar2 = 4;
          puVar2[6] = 0;
          FUN_1000_468c(0x5dc);
          flash_start();
        }
        return 1;
      }
      break;
    case 4:
      iVar3 = iVar3 + -1;
    }
    puVar2 = puVar2 + 10;
  } while( true );
}



// ===== FUN_1000_394c @ 1000:394c (size=400) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool __cdecl16near FUN_1000_394c(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  uint unaff_BP;
  char *pcVar6;
  int local_a;
  byte local_7;
  undefined2 uVar7;
  
  _local_7 = (uint3)unaff_BP << 8;
  local_a = DAT_1db6_792e;
  pcVar6 = (char *)&DAT_1db6_791a;
  do {
    if (local_a < 1) {
      return 0 < DAT_1db6_792e;
    }
    if (*pcVar6 != '\0') {
      local_a = local_a + -1;
      movmem(pcVar6,(byte *)&cur_status,10);
      if (cur_status == 4) {
        cur_status = 0;
        DAT_1db6_792e = DAT_1db6_792e + -1;
        spawn_explosion(0,0,0);
      }
      else {
        uVar2 = atan2(cur_y,cur_x);
        uVar7 = (undefined2)((uint3)_local_7 >> 8);
        uVar1 = uVar7;
        _local_7 = CONCAT21(uVar7,uVar2);
        iVar3 = cur_dist_cheb();
        if (iVar3 < 0x2fff) {
          cur_check_in_sight(_local_7);
        }
        if (DAT_1db6_6dbe != 0) {
          DAT_1db6_6dbe = DAT_1db6_6dbe - 1;
        }
        if ((cur_status == 3) || (cur_status == 2)) {
          iVar4 = cur_hits_player(0xc0);
          if (iVar4 == 0) {
            if (DAT_1db6_6dbe < 0x15) {
              if (DAT_1db6_6dbe == 0) goto LAB_1000_39d8;
              if (cur_status == 3) {
                _cur_angle = CONCAT21(cur_x,cur_angle - 2);
                DAT_1db6_6dc0 = DAT_1db6_6dc0 + -2;
              }
              else {
                _cur_angle = CONCAT21(cur_x,cur_angle + 2);
                DAT_1db6_6dc0 = DAT_1db6_6dc0 + '\x02';
              }
            }
            else {
              iVar4 = mul_cos_big(_cur_angle,0x60);
              _cur_angle = CONCAT21(cur_x - iVar4,cur_angle);
              iVar4 = mul_sin_big(_cur_angle,0x60);
              cur_y = cur_y - iVar4;
            }
          }
          else {
LAB_1000_39d8:
            cur_status = 1;
          }
        }
        else {
          FUN_1000_379f(_local_7,iVar3);
        }
        cur_rel_to_player();
        if (iVar3 < 0x2d40) {
          radar_plot_cur();
          bVar5 = cur_angle - (g_view_angle - 0x40);
          _local_7 = CONCAT21(uVar1,bVar5);
          draw_model_at_cur(0,_local_7,((int)((uint)bVar5 % 0x80) >> 3) * 6 + 0x4a02);
          bVar5 = DAT_1db6_6dc0 - (g_view_angle - 0x40);
          _local_7 = CONCAT21(uVar1,bVar5);
          draw_model_at_cur(0,_local_7,((int)((uint)bVar5 % 0x80) >> 3) * 6 + 0x53e2);
        }
      }
      movmem((byte *)&cur_status,pcVar6,10);
    }
    pcVar6 = pcVar6 + 10;
  } while( true );
}



// ===== FUN_1000_3adc @ 1000:3adc (size=30) =====

void __cdecl16near FUN_1000_3adc(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  DAT_1db6_792e = 0;
  puVar1 = (undefined1 *)&DAT_1db6_791a;
  for (iVar2 = 2; 0 < iVar2; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 10;
  }
  return;
}



// ===== FUN_1000_3afa @ 1000:3afa (size=209) =====

void FUN_1000_3afa(int param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  if (param_1 == 0) {
    gotoxy(9,3);
    cprintf((char *)s_MISSION_1db6_54f0);
    gotoxy(9,4);
    cprintf((char *)s_COMPLETED_1db6_54fa);
  }
  else {
    uVar2 = atan2(*(undefined2 *)(param_1 + 4),*(undefined2 *)(param_1 + 2));
    cur_check_in_sight(uVar2);
    cVar1 = (char)uVar2 - pl_angle;
    gotoxy(9,3);
    cprintf(0x5504);
    gotoxy(9,4);
    if ((cVar1 + 0x20U & 0x80) == 0) {
      if ((cVar1 - 0x20U & 0x80) == 0) {
        cprintf((char *)s_TO_LEFT_1db6_5529);
      }
      else {
        cprintf((char *)s_TO_FRONT_1db6_5520);
      }
    }
    else if ((cVar1 - 0x20U & 0x80) == 0) {
      cprintf((char *)s_TO_REAR_1db6_5517);
    }
    else {
      cprintf((char *)s_TO_RIGHT_1db6_550e);
    }
  }
  return;
}



// ===== FUN_1000_3bcb @ 1000:3bcb (size=63) =====

void FUN_1000_3bcb(int param_1)

{
  char cVar1;
  
  cVar1 = ((undefined1 *)&DAT_1db6_7972)[param_1 * 10];
  if (((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x03')) {
    ((undefined1 *)&DAT_1db6_7972)[param_1 * 10] = '\x03';
    ((undefined1 *)&DAT_1db6_7978)[param_1 * 10] = *(undefined1 *)(DAT_1db6_6daa * 2 + 0x5442);
  }
  return;
}



// ===== cur_hits_hq @ 1000:3c0a (size=105) =====

/* (r) */

undefined2 cur_hits_hq(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int local_c;
  
  param_1 = param_1 + 0x100;
  local_c = DAT_1db6_799a;
  puVar2 = (undefined1 *)&DAT_1db6_7972;
  while( true ) {
    if (local_c < 1) {
      return 0;
    }
    iVar1 = cur_x - *(int *)(puVar2 + 2);
    if ((((-iVar1 == param_1 || -param_1 < iVar1) && (iVar1 <= param_1)) &&
        (iVar1 = cur_y - *(int *)(puVar2 + 4), -iVar1 == param_1 || -param_1 < iVar1)) &&
       (iVar1 <= param_1)) break;
    local_c = local_c + -1;
    puVar2 = puVar2 + 10;
  }
  return 1;
}



// ===== FUN_1000_3c73 @ 1000:3c73 (size=95) =====

undefined2 __cdecl16near FUN_1000_3c73(void)

{
  int iVar1;
  char *pcVar2;
  int local_8;
  
  local_8 = DAT_1db6_799a;
  pcVar2 = (char *)&DAT_1db6_7972;
  do {
    if (local_8 < 1) {
      return 0;
    }
    if (*pcVar2 != '\0') {
      local_8 = local_8 + -1;
      iVar1 = FUN_1000_3032(0x5a00,0x5a12,*(undefined2 *)(pcVar2 + 4),*(undefined2 *)(pcVar2 + 2));
      if (0 < iVar1) {
        if (iVar1 < (int)(uint)(byte)pcVar2[7]) {
          pcVar2[7] = pcVar2[7] - (char)iVar1;
        }
        else {
          *pcVar2 = '\x01';
          pcVar2[6] = '\x06';
        }
        return 1;
      }
    }
    pcVar2 = pcVar2 + 10;
  } while( true );
}



// ===== FUN_1000_3cd2 @ 1000:3cd2 (size=129) =====

void __cdecl16near FUN_1000_3cd2(void)

{
  DAT_1db6_6dbe = DAT_1db6_6dbe + -1;
  switch(DAT_1db6_6dbe) {
  case '\0':
    cur_status = 0;
    DAT_1db6_799a = DAT_1db6_799a + -1;
    FUN_1000_468c(2000);
    flash_start();
    spawn_explosion(0,0xf,0);
    break;
  case '\x02':
    flash_start();
    spawn_explosion(0xfec0,0,0x140);
    break;
  case '\x03':
    spawn_explosion(0xfec0,0,0xfec0);
    break;
  case '\x04':
    spawn_explosion(0x140,0,0xfec0);
    flash_start();
    break;
  case '\x05':
    spawn_explosion(0x140,0,0x140);
  }
  return;
}



// ===== FUN_1000_3d5f @ 1000:3d5f (size=482) =====

bool __cdecl16near FUN_1000_3d5f(void)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int local_e;
  undefined1 local_b [5];
  
  pcVar7 = (char *)0x0;
  local_b._0_3_ = 0x7fff00;
  pcVar6 = (char *)&DAT_1db6_7972;
  for (local_e = 0; local_e < 4; local_e = local_e + 1) {
    if (*pcVar6 != '\0') {
      movmem(pcVar6,(byte *)&cur_status,10);
      uVar2 = cur_dist_cheb();
      if (cur_status == 1) {
        FUN_1000_3cd2();
      }
      else {
        if ((int)uVar2 <= (int)local_b._1_2_) {
          local_b._0_3_ = (uint3)uVar2 << 8;
          pcVar7 = pcVar6;
        }
        if (cur_status == 2) {
          if ((int)uVar2 < 0x2000) {
            cur_status = 3;
            DAT_1db6_6dbe = *(char *)(DAT_1db6_6daa * 2 + 0x5442);
          }
        }
        else if (cur_status == 3) {
          if (0x1fff < (int)uVar2) {
            cur_status = 2;
          }
          if ((DAT_1db6_6dbe != '\0') && (DAT_1db6_6dbe = DAT_1db6_6dbe + -1, DAT_1db6_6dbe == '\0')
             ) {
            FUN_1000_2a8d(local_e);
            cVar1 = atan2(cur_y,cur_x);
            if (0x1fff < (int)uVar2) {
              cVar1 = cVar1 + -0x80;
            }
            local_b[0] = cVar1;
            uVar3 = rand();
            if ((int)(uVar3 & 7) < DAT_1db6_6daa) {
              iVar4 = mul_cos(local_b._0_2_,0x200);
              iVar4 = iVar4 + cur_x;
              iVar5 = mul_sin(local_b._0_2_,0x200);
              FUN_1000_374c(local_b._0_2_,iVar5 + cur_y,iVar4);
            }
            else {
              iVar4 = mul_cos(local_b._0_2_,0x200);
              iVar4 = iVar4 + cur_x;
              iVar5 = mul_sin(local_b._0_2_,0x200);
              FUN_1000_24dc(local_b._0_2_,iVar5 + cur_y,iVar4);
            }
            DAT_1db6_6dbe = *(char *)(DAT_1db6_6daa * 2 + 0x5442);
            if (0x1fff < (int)uVar2) {
              cur_status = 2;
            }
          }
        }
      }
      cur_rel_to_player();
      if ((int)uVar2 < 0x2d40) {
        radar_plot_cur();
        if (1 < cur_status) {
          cur_angle = cur_angle + 8;
          local_b[0] = cur_angle - g_view_angle;
          draw_model_at_cur(0,local_b._0_2_,
                            ((int)((uint)(byte)(cur_angle - g_view_angle) % 0x80) >> 3) * 6 + 0x5e52
                           );
        }
        local_b[0] = -g_view_angle;
        draw_model_at_cur(0,local_b._0_2_,
                          ((int)((uint)(byte)-g_view_angle % 0x80) >> 3) * 6 + 0x59b2);
      }
      movmem((byte *)&cur_status,pcVar6,10);
    }
    pcVar6 = pcVar6 + 10;
  }
  FUN_1000_3afa(pcVar7);
  return DAT_1db6_799a == 0;
}



// ===== FUN_1000_3f41 @ 1000:3f41 (size=386) =====

int FUN_1000_3f41(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  char *pcVar5;
  int iVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  iVar1 = DAT_1db6_6da6 / 8;
  iVar3 = DAT_1db6_6da6 % 8;
  if (param_1 == 0) {
    pcVar5 = (char *)&DAT_1db6_7972;
    for (iVar6 = 0; iVar6 < 4; iVar6 = iVar6 + 1) {
      if (*pcVar5 != '\0') {
        *pcVar5 = '\x02';
        *(undefined2 *)(pcVar5 + 2) = *(undefined2 *)(iVar3 * 0x14 + iVar6 * 4 + 0x5454);
        *(undefined2 *)(pcVar5 + 4) = *(undefined2 *)(iVar3 * 0x14 + iVar6 * 4 + 0x5456);
        pcVar5[6] = '\0';
        if (DAT_1db6_6da6 < 8) {
          uVar8 = *(undefined2 *)(pcVar5 + 2);
          uVar7 = *(undefined2 *)(pcVar5 + 4);
          iVar1 = rand(uVar7,uVar8);
          iVar1 = FUN_1000_2811(iVar6,iVar1 >> 1 & 3,uVar7,uVar8);
        }
        else {
          uVar8 = *(undefined2 *)(pcVar5 + 2);
          uVar7 = *(undefined2 *)(pcVar5 + 4);
          iVar1 = rand(uVar7,uVar8);
          uVar2 = iVar1 >> 1 & 3;
          FUN_1000_2811(iVar6,uVar2,uVar7,uVar8);
          iVar1 = FUN_1000_2811(iVar6,uVar2 + 2 & 3,*(undefined2 *)(pcVar5 + 4),
                                *(undefined2 *)(pcVar5 + 2));
        }
      }
      pcVar5 = pcVar5 + 10;
    }
  }
  else {
    iVar1 = *(int *)(iVar3 * 0x14 + 0x5450);
    puVar4 = (undefined1 *)&DAT_1db6_7972;
    DAT_1db6_799a = iVar1;
    for (iVar6 = 4; 0 < iVar6; iVar6 = iVar6 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 10;
    }
    puVar4 = (undefined1 *)&DAT_1db6_7972;
    for (iVar6 = 0; iVar6 < DAT_1db6_799a; iVar6 = iVar6 + 1) {
      *puVar4 = 2;
      puVar4[1] = 0;
      *(undefined2 *)(puVar4 + 2) = *(undefined2 *)(iVar3 * 0x14 + iVar6 * 4 + 0x5454);
      *(undefined2 *)(puVar4 + 4) = *(undefined2 *)(iVar3 * 0x14 + iVar6 * 4 + 0x5456);
      puVar4[7] = 0x78;
      puVar4[6] = 0;
      if (DAT_1db6_6da6 < 8) {
        uVar8 = *(undefined2 *)(puVar4 + 2);
        uVar7 = *(undefined2 *)(puVar4 + 4);
        iVar1 = rand(uVar7,uVar8);
        iVar1 = FUN_1000_2811(iVar6,iVar1 >> 1 & 3,uVar7,uVar8);
      }
      else {
        uVar8 = *(undefined2 *)(puVar4 + 2);
        uVar7 = *(undefined2 *)(puVar4 + 4);
        iVar1 = rand(uVar7,uVar8);
        uVar2 = iVar1 >> 1 & 3;
        FUN_1000_2811(iVar6,uVar2,uVar7,uVar8);
        iVar1 = FUN_1000_2811(iVar6,uVar2 + 2 & 3,*(undefined2 *)(puVar4 + 4),
                              *(undefined2 *)(puVar4 + 2));
      }
      puVar4 = puVar4 + 10;
    }
  }
  return iVar1;
}



// ===== FUN_1000_40c3 @ 1000:40c3 (size=286) =====

void FUN_1000_40c3(int param_1,int param_2,undefined2 *param_3)

{
  int iVar1;
  int iVar2;
  int local_a;
  int local_8;
  
  switch(*param_3) {
  case 0:
    local_8 = param_2;
    break;
  case 1:
    local_8 = ((param_1 << 2) / 2) * 2 + param_2;
    param_2 = param_2 + 8;
    break;
  case 0xffff:
    local_8 = param_2 + ((param_1 << 2) / 2) * -2;
    param_2 = param_2 + -8;
  }
  iVar2 = (((2 - param_1) * 8) / 2) * 2 + 0x40;
  screen_line_track(param_2,iVar2,local_8,0x40);
  for (local_a = 0x1f; 0 < local_a; local_a = local_a + -1) {
    param_3 = param_3 + 1;
    iVar1 = param_2;
    switch(*param_3) {
    case 1:
      iVar1 = param_2 + 8;
      break;
    case 0xffff:
      iVar1 = param_2 + -8;
    }
    screen_line_track(iVar1,iVar2 + 0x10,param_2,iVar2);
    iVar2 = iVar2 + 0x10;
    param_2 = iVar1;
  }
  if (param_1 != 0) {
    iVar1 = param_2;
    switch(param_3[1]) {
    case 1:
      iVar1 = param_2 + (((2 - param_1) * 4) / 2) * 2;
      break;
    case 0xffff:
      iVar1 = param_2 + (((2 - param_1) * 4) / 2) * -2;
    }
    screen_line_track(iVar1,0x23f,param_2,iVar2);
  }
  return;
}



// ===== FUN_1000_41f3 @ 1000:41f3 (size=116) =====

void __cdecl16near FUN_1000_41f3(void)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = ((undefined2 *)&DAT_1db6_799c)[(-(uint)g_view_angle & 0xff) / 2];
  uVar2 = (uint)g_view_angle;
  uVar3 = (-(uint)g_view_angle & 0xff) % 2;
  if (g_color16 == 0) {
    setcolor(2,uVar3);
  }
  else {
    setcolor(5,uVar3);
  }
  FUN_1000_40c3(uVar3,uVar1,(undefined2 *)&DAT_1db6_5eb2 + (-uVar2 & 0xff) / 2);
  return;
}



// ===== FUN_1000_4267 @ 1000:4267 (size=115) =====

void __cdecl16near FUN_1000_4267(void)

{
  int iVar1;
  int iVar2;
  undefined2 *local_8;
  
  local_8 = (undefined2 *)&DAT_1db6_5eb2;
  iVar2 = 0x100;
  for (iVar1 = 0; iVar1 < 0x80; iVar1 = iVar1 + 1) {
    ((undefined2 *)&DAT_1db6_799c)[iVar1] = iVar2;
    switch(*local_8) {
    case 1:
      iVar2 = iVar2 + 8;
      break;
    case 0xffff:
      iVar2 = iVar2 + -8;
    }
    local_8 = local_8 + 1;
  }
  for (iVar1 = 0; iVar1 < 0x20; iVar1 = iVar1 + 1) {
    ((undefined2 *)&DAT_1db6_5eb2)[iVar1 + 0x80] = ((undefined2 *)&DAT_1db6_5eb2)[iVar1];
  }
  if (iVar2 != 0x100) {
    FUN_1000_04fb(1);
  }
  return;
}



// ===== spawn_explosion @ 1000:42e0 (size=75) =====

/* (dy,dang,dx) copy cur to explosion table 7abc (max 10) */

void spawn_explosion(int param_1,char param_2,int param_3)

{
  char *pcVar1;
  
  sound_trigger(6);
  if (DAT_1db6_7b80 < 10) {
    DAT_1db6_7b80 = DAT_1db6_7b80 + 1;
    for (pcVar1 = (char *)&DAT_1db6_7abc; *pcVar1 != '\0'; pcVar1 = pcVar1 + 10) {
    }
    movmem((byte *)&cur_status,pcVar1,10);
    *(int *)(pcVar1 + 2) = *(int *)(pcVar1 + 2) + param_3;
    *(int *)(pcVar1 + 4) = *(int *)(pcVar1 + 4) + param_1;
    pcVar1[6] = pcVar1[6] + param_2;
    *pcVar1 = '\x10';
  }
  return;
}



// ===== FUN_1000_432b @ 1000:432b (size=718) =====

void __cdecl16near FUN_1000_432b(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  int local_16;
  char *local_14;
  undefined1 local_11 [11];
  
  local_16 = DAT_1db6_7b80;
  local_14 = (char *)&DAT_1db6_7abc;
  while (0 < local_16) {
    if (*local_14 != '\0') {
      local_16 = local_16 + -1;
      movmem(local_14,(byte *)&cur_status,10);
      cur_rel_to_player();
      iVar1 = ((undefined2 *)&DAT_1db6_7b20)[0x10 - (uint)cur_status];
      iVar3 = mul_cos(0x20,((undefined2 *)&DAT_1db6_7b60)[0x10 - (uint)cur_status]);
      iVar4 = ((undefined2 *)&DAT_1db6_7b40)[0x10 - (uint)cur_status] + (uint)DAT_1db6_6dbe * 0x80;
      iVar5 = ((undefined2 *)&DAT_1db6_7a9c)[0x10 - (uint)cur_status] + (uint)DAT_1db6_6dbe * 0x80;
      bVar6 = cur_angle - (g_view_angle - 0x40);
      local_11._1_2_ = iVar4;
      local_11[0] = bVar6;
      iVar2 = *(int *)((g_frame2 & 3) * 2 + 0x5ff2);
      draw_model_far(local_11._0_2_,cur_y,iVar4,cur_x + iVar1,
                     ((int)((uint)bVar6 % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 + 0x20;
      draw_model_far(local_11._0_2_,cur_y,iVar4,cur_x - iVar1,
                     ((int)((uint)(byte)(bVar6 + 0x20) % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 + 0x40;
      iVar2 = *(int *)((g_frame + 1 & 3) * 2 + 0x5ff2);
      draw_model_far(local_11._0_2_,cur_y + iVar3,iVar5,cur_x + iVar3,
                     ((int)((uint)(byte)(bVar6 + 0x40) % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 + 0x60;
      draw_model_far(local_11._0_2_,cur_y - iVar3,iVar5,cur_x - iVar3,
                     ((int)((uint)(byte)(bVar6 + 0x60) % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 + 0x80;
      iVar2 = *(int *)((g_frame2 + 2 & 3) * 2 + 0x5ff2);
      draw_model_far(local_11._0_2_,cur_y + iVar1,iVar4,cur_x,
                     ((int)((uint)(byte)(bVar6 + 0x80) % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 + 0xa0;
      draw_model_far(local_11._0_2_,cur_y - iVar1,iVar4,cur_x,
                     ((int)((uint)(byte)(bVar6 + 0xa0) % 0x80) >> 3) * 6 + iVar2);
      local_11[0] = bVar6 - 0x40;
      iVar1 = *(int *)((g_frame + 3 & 3) * 2 + 0x5ff2);
      draw_model_far(local_11._0_2_,cur_y + iVar3,iVar5,cur_x - iVar3,
                     ((int)((uint)(byte)(bVar6 - 0x40) % 0x80) >> 3) * 6 + iVar1);
      local_11[0] = bVar6 - 0x20;
      draw_model_far(local_11._0_2_,cur_y - iVar3,iVar5,cur_x + iVar3,
                     ((int)((uint)(byte)(bVar6 - 0x20) % 0x80) >> 3) * 6 + iVar1);
      *local_14 = *local_14 + -1;
      if (*local_14 == '\0') {
        DAT_1db6_7b80 = DAT_1db6_7b80 + -1;
      }
    }
    local_14 = local_14 + 10;
  }
  return;
}



// ===== FUN_1000_45f9 @ 1000:45f9 (size=147) =====

void __cdecl16near FUN_1000_45f9(void)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < 0x10; iVar1 = iVar1 + 1) {
    ((undefined2 *)&DAT_1db6_7b20)[iVar1] = (iVar1 + 1) * 0x78;
    ((undefined2 *)&DAT_1db6_7b60)[iVar1] = (iVar1 + 1) * 0x3c;
    ((undefined2 *)&DAT_1db6_7b40)[iVar1] =
         (iVar1 + 1) * 0x140 + (iVar1 + 1) * (iVar1 + 1) * -0x14 + 4;
    ((undefined2 *)&DAT_1db6_7a9c)[iVar1] =
         (iVar1 + 1) * 800 + (iVar1 + 1) * (iVar1 + 1) * -0x32 + 4;
  }
  DAT_1db6_7b80 = 0;
  for (iVar1 = 0; iVar1 < 10; iVar1 = iVar1 + 1) {
    ((undefined1 *)&DAT_1db6_7abc)[iVar1 * 10] = 0;
  }
  return;
}



// ===== FUN_1000_468c @ 1000:468c (size=325) =====

/* WARNING: Removing unreachable block (ram,0x00014741) */

void FUN_1000_468c(uint param_1)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = DAT_1db6_6daa;
  DAT_1db6_7b82 = 1;
  bVar2 = CARRY2(param_1,DAT_1db6_7b88);
  DAT_1db6_7b88 = param_1 + DAT_1db6_7b88;
  DAT_1db6_7b8a = DAT_1db6_7b8a + bVar2;
  if ((DAT_1db6_7b86 <= DAT_1db6_7b8a) &&
     (((DAT_1db6_7b8a != DAT_1db6_7b86 || (DAT_1db6_7b84 <= DAT_1db6_7b88)) && (g_lives != 0)))) {
    g_lives = g_lives + 1;
    if ((DAT_1db6_7b86 == 0) && (DAT_1db6_7b84 == 10000)) {
      DAT_1db6_7b86 = 1;
      DAT_1db6_7b84 = 0x86a0;
    }
    else {
      bVar2 = 0x795f < DAT_1db6_7b84;
      DAT_1db6_7b84 = DAT_1db6_7b84 + 0x86a0;
      DAT_1db6_7b86 = DAT_1db6_7b86 + 1 + (uint)bVar2;
    }
  }
  if ((DAT_1db6_64fc <= DAT_1db6_7b8a) &&
     ((DAT_1db6_64fc < DAT_1db6_7b8a || (DAT_1db6_64fa < DAT_1db6_7b88)))) {
    DAT_1db6_64fa = DAT_1db6_7b88;
    DAT_1db6_64fc = DAT_1db6_7b8a;
  }
  switch(DAT_1db6_6daa) {
  case 0:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 5000)) goto switchD_1000_4729_default;
    break;
  case 1:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 10000)) goto switchD_1000_4729_default;
    break;
  case 2:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 15000)) goto switchD_1000_4729_default;
    break;
  case 3:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 20000)) goto switchD_1000_4729_default;
    break;
  case 4:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 30000)) goto switchD_1000_4729_default;
    break;
  case 5:
    if ((DAT_1db6_7b8a == 0) && (DAT_1db6_7b88 < 40000)) goto switchD_1000_4729_default;
    break;
  default:
    goto switchD_1000_4729_default;
  }
  DAT_1db6_6daa = DAT_1db6_6daa + 1;
switchD_1000_4729_default:
  DAT_1db6_6db6 = (uint)(iVar1 != DAT_1db6_6daa);
  if (6 < DAT_1db6_6daa) {
    cprintf((char *)s_add_score_____Invalid_game_level_1db6_64fe);
  }
  return;
}



// ===== FUN_1000_47dd @ 1000:47dd (size=83) =====

void FUN_1000_47dd(int param_1)

{
  if ((param_1 != 0) || (DAT_1db6_7b82 != 0)) {
    gotoxy(1,1);
    cprintf(0x6520,DAT_1db6_7b88,DAT_1db6_7b8a);
    gotoxy(0x4a,1);
    cprintf(0x6526,DAT_1db6_64fa,DAT_1db6_64fc);
    DAT_1db6_7b82 = 0;
  }
  return;
}



// ===== FUN_1000_4830 @ 1000:4830 (size=31) =====

void __cdecl16near FUN_1000_4830(void)

{
  DAT_1db6_7b8a = 0;
  DAT_1db6_7b88 = 0;
  DAT_1db6_7b86 = 0;
  DAT_1db6_7b84 = 10000;
  DAT_1db6_7b82 = 1;
  return;
}



// ===== FUN_1000_4878 @ 1000:4878 (size=383) =====

void __cdecl16near FUN_1000_4878(void)

{
  code *pcVar1;
  byte bVar2;
  uint uVar3;
  byte extraout_AH;
  byte extraout_AH_00;
  byte extraout_AH_01;
  char in_BH;
  
  pcVar1 = (code *)swi(0x18);
  uVar3 = (*pcVar1)();
  if ((uVar3 & 0x100) == 0) {
    g_key = 0;
  }
  else {
    g_key = 0x1b;
  }
  g_input = 0;
  pcVar1 = (code *)swi(0x18);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x18);
  (*pcVar1)();
  if (DAT_1db6_654e == 0) {
    if ((extraout_AH & 8) != 0) {
      g_input = g_input | 1;
    }
    if ((extraout_AH_00 & 8) != 0) {
      g_input = g_input | 2;
    }
    if (((g_input & 2) == 0) || (DAT_1db6_654c == 0)) {
      if ((extraout_AH & 0x40) != 0) {
        g_input = g_input | 4;
      }
      if ((extraout_AH_00 & 1) == 0) goto LAB_1000_495d;
      goto LAB_1000_4958;
    }
    if ((extraout_AH & 0x40) != 0) {
      g_input = g_input | 8;
    }
    if ((extraout_AH_00 & 1) == 0) goto LAB_1000_495d;
  }
  else {
    if ((extraout_AH & 4) == 0) {
      bVar2 = g_input;
      if (((extraout_AH & 0x10) != 0) && (bVar2 = g_input | 4, (extraout_AH_00 & 4) == 0)) {
        bVar2 = g_input | 5;
      }
    }
    else if (((extraout_AH_00 & 0x10) != 0) ||
            (g_input = g_input | 1, bVar2 = g_input, (extraout_AH & 0x10) == 0)) {
      bVar2 = g_input | 8;
    }
    g_input = bVar2;
    if ((extraout_AH_00 & 4) == 0) {
      if ((extraout_AH_00 & 0x10) == 0) goto LAB_1000_495d;
      g_input = g_input | 2;
LAB_1000_4958:
      g_input = g_input | 8;
      goto LAB_1000_495d;
    }
    g_input = g_input | 2;
    if ((extraout_AH_00 & 0x10) != 0) goto LAB_1000_495d;
  }
  g_input = g_input | 4;
LAB_1000_495d:
  pcVar1 = (code *)swi(0x18);
  uVar3 = (*pcVar1)();
  if ((uVar3 & 0x1000) != 0) {
    g_input = g_input | 0x10;
  }
  pcVar1 = (code *)swi(0x18);
  uVar3 = (*pcVar1)();
  if ((uVar3 & 1) != 0) {
    g_input = g_input | 0x20;
  }
  g_pl_turret_turning = 0;
  pcVar1 = (code *)swi(0x18);
  (*pcVar1)();
  if ((extraout_AH_01 & 2) == 0) {
    if ((extraout_AH_01 & 4) == 0) {
      if ((g_input & 0x20) == 0) {
        g_pl_turret_turning = 0;
        if (g_pl_turret_rate != 0) {
          g_pl_turret_dir = (short)(g_pl_turret_dir == 0);
          g_pl_turret_rate = 0;
        }
      }
      else {
        g_pl_turret_turning = 1;
      }
    }
    else {
      g_pl_turret_turning = 1;
      g_pl_turret_dir = 1;
    }
  }
  else {
    g_pl_turret_turning = 1;
    g_pl_turret_dir = 0;
  }
  while( true ) {
    pcVar1 = (code *)swi(0x18);
    (*pcVar1)();
    if (in_BH == '\0') break;
    pcVar1 = (code *)swi(0x18);
    (*pcVar1)();
  }
  return;
}



// ===== FUN_1000_49f7 @ 1000:49f7 (size=6) =====

void __cdecl16near FUN_1000_49f7(void)

{
  g_key = 0;
  return;
}



// ===== FUN_1000_4a3f @ 1000:4a3f (size=51) =====

int __cdecl16near FUN_1000_4a3f(void)

{
  byte extraout_AH;
  undefined4 uVar1;
  
  uVar1 = FUN_1000_c1cf(10);
  DAT_1db6_7b8e = (undefined2)((ulong)uVar1 >> 0x10);
  DAT_1db6_7b8c = (undefined2)uVar1;
  DAT_1db6_7b90 = in(2);
  FUN_1000_c1df(10,0x49fd,0x1000);
  out(2,DAT_1db6_7b90 & 0xfb);
  out(100,0);
  return (uint)extraout_AH << 8;
}



// ===== FUN_1000_4a72 @ 1000:4a72 (size=28) =====

int __cdecl16near FUN_1000_4a72(void)

{
  byte extraout_AH;
  
  out(2,DAT_1db6_7b90);
  FUN_1000_c1df(10,DAT_1db6_7b8c,DAT_1db6_7b8e);
  out(100,0);
  return (uint)extraout_AH << 8;
}



// ===== sound_trigger @ 1000:4bd7 (size=64) =====

/* (id) 2,3,4,6 */

void sound_trigger(undefined2 param_1)

{
  if (g_demo == 0) {
    switch(param_1) {
    case 2:
      DAT_1db6_6554 = 0x1e;
      break;
    case 3:
      DAT_1db6_6558 = 0x10;
      break;
    case 4:
      DAT_1db6_655a = 0x19;
      break;
    case 6:
      DAT_1db6_6556 = 0x2f;
    }
  }
  return;
}



// ===== FUN_1000_4c5a @ 1000:4c5a (size=17) =====

undefined1 __cdecl16near FUN_1000_4c5a(void)

{
  DAT_1db6_6550 = 0;
  out(0x37,7);
  return 7;
}



// ===== FUN_1000_4c6b @ 1000:4c6b (size=28) =====

void __cdecl16near FUN_1000_4c6b(void)

{
  FUN_1000_4c5a();
  DAT_1db6_6552 = 1;
  DAT_1db6_6554 = 0;
  DAT_1db6_6556 = 0;
  DAT_1db6_6558 = 0;
  return;
}



// ===== FUN_1000_835c @ 1000:835c (size=3) =====

void __cdecl16far FUN_1000_835c(void)

{
  return;
}



// ===== FUN_1000_835f @ 1000:835f (size=63) =====

void __cdecl16near FUN_1000_835f(void)

{
  code *pcVar1;
  
  if (DAT_1db6_6565 == -1) {
    if (DAT_1db6_656c == -0x5b) {
      DAT_1db6_6565 = 0;
      return;
    }
    pcVar1 = (code *)swi(0x10);
    DAT_1db6_6565 = (*pcVar1)();
    DAT_1db6_6566 = DAT_0000_0410;
    if ((DAT_1db6_655e != '\x05') && (DAT_1db6_655e != '\a')) {
      DAT_0000_0410 = DAT_0000_0410 & 0xcf | 0x20;
    }
  }
  return;
}



// ===== FUN_1000_839e @ 1000:839e (size=23) =====

void __cdecl16far FUN_1000_839e(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_83b5 @ 1000:83b5 (size=5) =====

void FUN_1000_83b5(undefined2 param_1,undefined4 param_2)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = uRam000101a3;
  DAT_1db6_6565 = 0xff;
  uVar3 = (undefined2)((ulong)param_2 >> 0x10);
  iVar2 = (int)param_2;
  if (*(char *)(iVar2 + 0x16) == '\0') {
    uVar3 = (undefined2)((ulong)*(undefined4 *)&DAT_1db6_66bc >> 0x10);
    iVar2 = (int)*(undefined4 *)&DAT_1db6_66bc;
  }
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  *(int *)&DAT_1db6_66da = iVar2;
  *(undefined2 *)&DAT_1db6_66dc = uVar3;
  return;
}



// ===== FUN_1000_83ba @ 1000:83ba (size=59) =====

void __cdecl16far FUN_1000_83ba(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = uRam000101a3;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 0x16) == '\0') {
    uVar3 = (undefined2)((ulong)*(undefined4 *)&DAT_1db6_66bc >> 0x10);
    iVar2 = (int)*(undefined4 *)&DAT_1db6_66bc;
  }
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  *(int *)&DAT_1db6_66da = iVar2;
  *(undefined2 *)&DAT_1db6_66dc = uVar3;
  return;
}



// ===== FUN_1000_83f5 @ 1000:83f5 (size=44) =====

void __cdecl16far FUN_1000_83f5(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8421 @ 1000:8421 (size=50) =====

void __cdecl16far FUN_1000_8421(undefined1 param_1)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  FUN_1000_835f();
  *(undefined1 *)&DAT_1db6_655d = param_1;
  FUN_1000_83ba(*(undefined2 *)0x6561,*(undefined2 *)0x6563);
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8453 @ 1000:8453 (size=63) =====

void __cdecl16far FUN_1000_8453(void)

{
  code *pcVar1;
  undefined2 uVar2;
  
  uVar2 = uRam000101a3;
  if (*(char *)&DAT_1db6_6565 != -1) {
    (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
    if (*(char *)&DAT_1db6_656c != -0x5b) {
      DAT_0000_0410 = *(undefined1 *)&DAT_1db6_6566;
      pcVar1 = (code *)swi(0x10);
      (*pcVar1)();
    }
  }
  *(undefined1 *)&DAT_1db6_6565 = 0xff;
  return;
}



// ===== FUN_1000_8492 @ 1000:8492 (size=30) =====

void __cdecl16far FUN_1000_8492(undefined1 param_1)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000,param_1);
  FUN_1000_835c();
  return;
}



// ===== FUN_1000_84b5 @ 1000:84b5 (size=38) =====

void __cdecl16far FUN_1000_84b5(undefined1 param_1)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000,param_1);
  FUN_1000_835c();
  return;
}



// ===== FUN_1000_84db @ 1000:84db (size=51) =====

void __cdecl16far FUN_1000_84db(undefined2 param_1,undefined2 param_2,undefined1 param_3)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  *(undefined1 *)0x66df = param_3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  *(undefined1 *)0x66e2 = 0xc;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_850e @ 1000:850e (size=29) =====

void __cdecl16far FUN_1000_850e(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_852b @ 1000:852b (size=82) =====

int __cdecl16far FUN_1000_852b(int param_1,int param_2,int param_3,int param_4)

{
  long lVar1;
  int iVar2;
  uint uVar3;
  
  param_3 = param_3 - param_1;
  if (param_3 < 0) {
    param_3 = -param_3;
  }
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  iVar2 = FUN_1000_835c();
  param_4 = param_4 - param_2;
  if (param_4 < 0) {
    param_4 = -param_4;
  }
  lVar1 = (ulong)(iVar2 * (param_3 + 8U >> 3)) * (ulong)(param_4 + 1);
  uVar3 = (uint)lVar1;
  iVar2 = uVar3 + 6;
  if ((0xfff9 < uVar3) || ((int)((ulong)lVar1 >> 0x10) != 0)) {
    iVar2 = -1;
  }
  return iVar2;
}



// ===== FUN_1000_857d @ 1000:857d (size=92) =====

void __cdecl16far FUN_1000_857d(uint *param_1,byte *param_2,undefined1 *param_3)

{
  byte bVar1;
  undefined2 uVar2;
  
  uVar2 = uRam000101a3;
  *(undefined1 *)&DAT_1db6_655c = 0xff;
  *(undefined1 *)&DAT_1db6_655d = 0;
  bVar1 = *param_2;
  *(byte *)&DAT_1db6_655e = bVar1;
  if (bVar1 == 0) {
    FUN_1000_85f4();
    bVar1 = *(byte *)&DAT_1db6_655c;
  }
  else {
    *(undefined1 *)&DAT_1db6_655d = *param_3;
    if ((char)*param_2 < '\0') {
      return;
    }
    bVar1 = *(byte *)(*param_2 + 0x8b44);
    *(byte *)&DAT_1db6_655c = bVar1;
  }
  *param_1 = (uint)bVar1;
  return;
}



// ===== FUN_1000_85d9 @ 1000:85d9 (size=27) =====

void __cdecl16far FUN_1000_85d9(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = uRam000101a3;
  uVar1 = *(undefined2 *)&DAT_1db6_655c;
  FUN_1000_85f4();
  *(undefined2 *)&DAT_1db6_655c = uVar1;
  return;
}



// ===== FUN_1000_85f4 @ 1000:85f4 (size=34) =====

void __cdecl16near FUN_1000_85f4(void)

{
  uint uVar1;
  int unaff_BP;
  undefined2 unaff_SS;
  
  FUN_1000_8b6e();
  uVar1 = (uint)DAT_1db6_655e;
  if (DAT_1db6_655e == 0xff) {
    uVar1 = 0xffff;
  }
  *(uint *)*(undefined4 *)(unaff_BP + 6) = uVar1;
  *(uint *)*(undefined4 *)(unaff_BP + 10) = (uint)DAT_1db6_655d;
  return;
}



// ===== FUN_1000_8616 @ 1000:8616 (size=37) =====

void __cdecl16far FUN_1000_8616(undefined4 param_1)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  FUN_1000_835f();
  *(undefined2 *)0x6561 = (int)param_1;
  *(undefined2 *)0x6563 = (int)((ulong)param_1 >> 0x10);
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_863b @ 1000:863b (size=23) =====

void __cdecl16far FUN_1000_863b(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8652 @ 1000:8652 (size=29) =====

void __cdecl16far FUN_1000_8652(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_866f @ 1000:866f (size=29) =====

void __cdecl16far FUN_1000_866f(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== line @ 1000:868c (size=35) =====

void __cdecl16far line(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_86af @ 1000:86af (size=32) =====

void __cdecl16far FUN_1000_86af(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_86cf @ 1000:86cf (size=32) =====

void __cdecl16far FUN_1000_86cf(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_86ef @ 1000:86ef (size=35) =====

void __cdecl16far FUN_1000_86ef(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8712 @ 1000:8712 (size=63) =====

void __cdecl16far FUN_1000_8712(uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  if (param_3 <= param_1) {
    param_3 = param_1;
  }
  if (param_2 < param_4) {
    param_4 = param_2;
  }
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000,param_4,param_3);
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8751 @ 1000:8751 (size=48) =====

void __cdecl16far FUN_1000_8751(void)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8781 @ 1000:8781 (size=48) =====

void __cdecl16far FUN_1000_8781(void)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_87b1 @ 1000:87b1 (size=41) =====

void __cdecl16far FUN_1000_87b1(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 *in_BX;
  undefined2 *puVar4;
  undefined2 unaff_ES;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000,uRam000101a3);
  puVar4 = (undefined2 *)param_1;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = in_BX;
    in_BX = in_BX + 1;
    *puVar2 = *puVar1;
  }
  return;
}



// ===== setcolor @ 1000:87da (size=33) =====

void __cdecl16far setcolor(undefined1 param_1)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  *(undefined1 *)0x66de = param_1;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_87fb @ 1000:87fb (size=27) =====

undefined2 __cdecl16far FUN_1000_87fb(void)

{
  undefined2 in_CX;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return in_CX;
}



// ===== FUN_1000_8816 @ 1000:8816 (size=27) =====

undefined2 __cdecl16far FUN_1000_8816(void)

{
  undefined2 in_BX;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return in_BX;
}



// ===== FUN_1000_8831 @ 1000:8831 (size=29) =====

undefined2 __cdecl16far FUN_1000_8831(void)

{
  undefined2 in_BX;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return in_BX;
}



// ===== FUN_1000_884e @ 1000:884e (size=33) =====

int __cdecl16far FUN_1000_884e(void)

{
  int in_BX;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return in_BX + 1;
}



// ===== FUN_1000_886f @ 1000:886f (size=28) =====

int __cdecl16far FUN_1000_886f(void)

{
  int in_CX;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return in_CX + -1;
}



// ===== FUN_1000_888b @ 1000:888b (size=31) =====

void __cdecl16far FUN_1000_888b(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_88aa @ 1000:88aa (size=38) =====

void __cdecl16far FUN_1000_88aa(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_88d0 @ 1000:88d0 (size=31) =====

void __cdecl16far FUN_1000_88d0(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_88ef @ 1000:88ef (size=27) =====

void __cdecl16far FUN_1000_88ef(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_890a @ 1000:890a (size=41) =====

void __cdecl16far FUN_1000_890a(undefined1 param_1,undefined2 param_2,undefined1 param_3)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  *(undefined1 *)0x66e1 = param_1;
  *(undefined1 *)0x6560 = param_3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8933 @ 1000:8933 (size=69) =====

/* WARNING: Unable to track spacebase fully for stack */

void __cdecl16far FUN_1000_8933(void)

{
  undefined2 uVar1;
  code *pcVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  undefined1 auStack_88 [128];
  
  uVar3 = uRam000101a3;
  uVar5 = (undefined2)((ulong)*(undefined4 *)0x6561 >> 0x10);
  iVar4 = (int)*(undefined4 *)0x6561;
  uVar1 = *(undefined2 *)(iVar4 + 0xe);
  iVar4 = *(int *)(iVar4 + 0xc) + *(int *)(iVar4 + 0x10);
  *(undefined1 **)(iVar4 + -4) = auStack_88 + 0x80;
  *(undefined2 *)(iVar4 + -6) = unaff_SS;
  uVar5 = ((undefined2 *)&DAT_1db6_66b8)[1];
  pcVar2 = (code *)*(undefined2 *)&DAT_1db6_66b8;
  *(undefined2 *)(iVar4 + -8) = 0x1000;
  *(undefined2 *)(iVar4 + -10) = 0x896b;
  (*pcVar2)();
  return;
}



// ===== FUN_1000_8978 @ 1000:8978 (size=48) =====

void __cdecl16far FUN_1000_8978(undefined1 param_1,undefined1 param_2)

{
  undefined2 uVar1;
  
  uVar1 = uRam000101a3;
  *(undefined1 *)0x66df = param_2;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  *(undefined1 *)0x66e2 = param_1;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_89a8 @ 1000:89a8 (size=54) =====

void __cdecl16far FUN_1000_89a8(undefined2 param_1,undefined2 param_2,char *param_3)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  char *pcVar4;
  
  uVar2 = uRam000101a3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  pcVar4 = (char *)param_3;
  iVar3 = -1;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (*pcVar1 != '\0');
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_89de @ 1000:89de (size=81) =====

void __cdecl16far FUN_1000_89de(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8a2f @ 1000:8a2f (size=38) =====

void __cdecl16far FUN_1000_8a2f(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8a55 @ 1000:8a55 (size=43) =====

char * __cdecl16far FUN_1000_8a55(char *param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar3 = (char *)param_1;
  iVar2 = -1;
  pcVar4 = pcVar3;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (*pcVar1 != '\0');
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return pcVar3;
}



// ===== FUN_1000_8aa3 @ 1000:8aa3 (size=33) =====

undefined1 __cdecl16far FUN_1000_8aa3(void)

{
  undefined1 extraout_DL;
  
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return extraout_DL;
}



// ===== FUN_1000_8ac4 @ 1000:8ac4 (size=32) =====

void __cdecl16far FUN_1000_8ac4(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8ae4 @ 1000:8ae4 (size=61) =====

void __cdecl16far FUN_1000_8ae4(uint param_1,uint param_2,uint param_3,uint param_4,int *param_5)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = uRam000101a3;
  uVar2 = param_1;
  if (param_3 <= param_1) {
    uVar2 = param_3;
    param_3 = param_1;
  }
  uVar3 = param_2;
  if (param_4 <= param_2) {
    uVar3 = param_4;
    param_4 = param_2;
  }
  *param_5 = param_3 - uVar2;
  ((int *)param_5)[1] = param_4 - uVar3;
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8b21 @ 1000:8b21 (size=35) =====

void __cdecl16far FUN_1000_8b21(void)

{
  (*(code *)*(undefined2 *)&DAT_1db6_66b8)(0x1000);
  return;
}



// ===== FUN_1000_8b6e @ 1000:8b6e (size=54) =====

void __cdecl16near FUN_1000_8b6e(void)

{
  uint uVar1;
  
  DAT_1db6_655c = 0xff;
  DAT_1db6_655e = 0xff;
  DAT_1db6_655d = 0;
  FUN_1000_8ba4();
  if (DAT_1db6_655e != 0xff) {
    uVar1 = (uint)DAT_1db6_655e;
    DAT_1db6_655c = *(undefined1 *)(uVar1 + 0x8b44);
    DAT_1db6_655d = *(undefined1 *)(uVar1 + 0x8b52);
    DAT_1db6_655f = *(undefined1 *)(uVar1 + 0x8b60);
  }
  return;
}



// ===== FUN_1000_8ba4 @ 1000:8ba4 (size=103) =====

void __cdecl16near FUN_1000_8ba4(void)

{
  code *pcVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  bool bVar5;
  
  pcVar1 = (code *)swi(0x10);
  bVar2 = (*pcVar1)();
  bVar5 = bVar2 < 7;
  if (bVar2 == 7) {
    FUN_1000_8c0b();
    if (!bVar5) {
      cVar3 = FUN_1000_8c85();
      if (cVar3 == '\0') {
        uRam000b8000 = ~uRam000b8000;
        DAT_1db6_655e = 1;
        return;
      }
      DAT_1db6_655e = 7;
      return;
    }
  }
  else {
    FUN_1000_8c82();
    if (bVar5) {
      DAT_1db6_655e = 6;
      return;
    }
    FUN_1000_8c0b();
    if (!bVar5) {
      iVar4 = FUN_1000_8cb7();
      bVar5 = false;
      if (iVar4 != 0) {
        DAT_1db6_655e = 10;
        return;
      }
      DAT_1db6_655e = 1;
      FUN_1000_8c61();
      if (bVar5) {
        DAT_1db6_655e = 2;
      }
      return;
    }
  }
  FUN_1000_8c29();
  return;
}



// ===== FUN_1000_8c0b @ 1000:8c0b (size=30) =====

void __cdecl16near FUN_1000_8c0b(void)

{
  code *pcVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  
  cVar3 = '\x10';
  cVar4 = -1;
  cVar2 = '\x0f';
  pcVar1 = (code *)swi(0x10);
  (*pcVar1)();
  if (((cVar2 < '\f') && (cVar4 < '\x02')) && (cVar3 < '\x04')) {
    return;
  }
  return;
}



// ===== FUN_1000_8c29 @ 1000:8c29 (size=41) =====

void __cdecl16near FUN_1000_8c29(void)

{
  char in_BL;
  char in_BH;
  bool bVar1;
  
  DAT_1db6_655e = 4;
  bVar1 = in_BH == '\0';
  if (in_BH == '\x01') {
    DAT_1db6_655e = 5;
    return;
  }
  FUN_1000_8c52();
  if ((!bVar1) && (bVar1 = false, in_BL != '\0')) {
    DAT_1db6_655e = 3;
    FUN_1000_8c61();
    if (bVar1) {
      DAT_1db6_655e = 9;
    }
  }
  return;
}



// ===== FUN_1000_8c52 @ 1000:8c52 (size=15) =====

void __cdecl16near FUN_1000_8c52(void)

{
  return;
}



// ===== FUN_1000_8c61 @ 1000:8c61 (size=33) =====

void __cdecl16near FUN_1000_8c61(void)

{
  code *pcVar1;
  char cVar2;
  byte in_BL;
  
  pcVar1 = (code *)swi(0x10);
  cVar2 = (*pcVar1)();
  if ((cVar2 == '\x1a') && (((in_BL == 7 || (in_BL == 8)) || ((10 < in_BL && (in_BL < 0xd)))))) {
    return;
  }
  return;
}



// ===== FUN_1000_8c82 @ 1000:8c82 (size=3) =====

undefined1 __cdecl16near FUN_1000_8c82(void)

{
  return 0;
}



// ===== FUN_1000_8c85 @ 1000:8c85 (size=50) =====

undefined1 __cdecl16near FUN_1000_8c85(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  byte bVar4;
  
  bVar4 = 0;
  bVar1 = in(0x3ba);
  iVar3 = -0x8000;
  while ((bVar2 = in(0x3ba), (bVar2 & 0x80) == (bVar1 & 0x80) || (bVar4 = bVar4 + 1, bVar4 < 10))) {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) {
      return 0;
    }
  }
  iVar3 = -0x8000;
  do {
    bVar1 = in(0x3ba);
    if ((bVar1 & 0x30) != 0x10) {
      return 1;
    }
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return 2;
}



// ===== FUN_1000_8cb7 @ 1000:8cb7 (size=48) =====

undefined2 __cdecl16near FUN_1000_8cb7(void)

{
  code *pcVar1;
  byte bVar2;
  int iVar3;
  int extraout_DX;
  
  iVar3 = 0;
  pcVar1 = (code *)swi(0x10);
  (*pcVar1)();
  if (iVar3 != 0 || extraout_DX != 0) {
    if (((*(char *)(extraout_DX + 2) == '\0') || (*(char *)(extraout_DX + 2) == '\x02')) &&
       (bVar2 = in(0x188), (bVar2 & 4) != 0)) {
      return 1;
    }
  }
  return 0;
}



// ===== FUN_1000_a5dd @ 1000:a5dd (size=31) =====

char * FUN_1000_a5dd(char *param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar3 = (char *)param_1;
  pcVar4 = (char *)param_2;
  do {
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    cVar2 = *pcVar1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    *pcVar1 = cVar2;
  } while (cVar2 != '\0');
  return param_2;
}



// ===== FUN_1000_a5fc @ 1000:a5fc (size=33) =====

int FUN_1000_a5fc(int param_1,char *param_2,char *param_3)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar6 = (undefined2)((ulong)param_3 >> 0x10);
  pcVar3 = (char *)param_3;
  uVar5 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar4 = (char *)param_2;
  do {
    if (param_1 == 0) break;
    param_1 = param_1 + -1;
    pcVar2 = pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar1 == *pcVar2);
  return (int)(char)(pcVar3[-1] - pcVar4[-1]);
}



// ===== FUN_1000_a61d @ 1000:a61d (size=27) =====

char * FUN_1000_a61d(char *param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  pcVar3 = (char *)param_1;
  iVar2 = -1;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar1 != '\0');
  return (char *)CONCAT22(uVar4,pcVar3 + -1);
}



// ===== FUN_1000_a638 @ 1000:a638 (size=46) =====

char * FUN_1000_a638(char *param_1,char *param_2,char *param_3)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined2 uVar6;
  int iVar7;
  
  uVar6 = (undefined2)((ulong)param_3 >> 0x10);
  pcVar4 = (char *)param_3;
  iVar7 = (int)((ulong)param_2 >> 0x10);
  pcVar3 = (char *)param_2;
  pcVar5 = pcVar4;
  if (iVar7 != 0 || pcVar3 != (char *)0x0) {
    do {
      pcVar4 = pcVar5;
      pcVar1 = pcVar3;
      pcVar3 = pcVar3 + 1;
      cVar2 = *pcVar1;
      *pcVar4 = cVar2;
      pcVar5 = pcVar4 + 1;
    } while (cVar2 != '\0');
  }
  pcVar3 = (char *)param_1;
  do {
    pcVar5 = pcVar4;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    cVar2 = *pcVar1;
    *pcVar5 = cVar2;
    pcVar4 = pcVar5 + 1;
  } while (cVar2 != '\0');
  return (char *)CONCAT22(uVar6,pcVar5);
}



// ===== FUN_1000_a666 @ 1000:a666 (size=16) =====

void FUN_1000_a666(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_a676 @ 1000:a676 (size=9) =====

void __cdecl16near FUN_1000_a676(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_a67f @ 1000:a67f (size=71) =====

undefined2 FUN_1000_a67f(undefined2 param_1,uint *param_2)

{
  code *pcVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined2 unaff_DI;
  undefined1 in_CF;
  bool bVar4;
  undefined4 uVar5;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)();
  if ((bool)in_CF) {
    param_1 = 0xfffd;
  }
  else {
    *(undefined2 *)&DAT_1db6_7c32 = uVar2;
    bVar4 = false;
    pcVar1 = (code *)swi(0x21);
    uVar5 = (*pcVar1)();
    uVar3 = (uint)uVar5;
    if ((((bVar4) || (uVar3 == 0)) || ((int)((ulong)uVar5 >> 0x10) != 0)) || (0x3c00 < uVar3)) {
      FUN_1000_a676();
    }
    else {
      *param_2 = uVar3;
      param_1 = 0;
    }
  }
  return param_1;
}



// ===== FUN_1000_a6c6 @ 1000:a6c6 (size=57) =====

undefined2 FUN_1000_a6c6(void)

{
  code *pcVar1;
  bool bVar2;
  
  bVar2 = false;
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if (!bVar2) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    if (!bVar2) {
      return 0;
    }
  }
  FUN_1000_a676();
  DAT_1db6_7be3 = 0xfff4;
  return 1;
}



// ===== FUN_1000_a6ff @ 1000:a6ff (size=27) =====

void __cdecl16near FUN_1000_a6ff(undefined1 *param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  puVar3 = (undefined1 *)param_2;
  puVar4 = (undefined1 *)param_1;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}



// ===== graphresult @ 1000:a890 (size=24) =====

undefined2 __cdecl16far graphresult(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_1db6_7be3;
  DAT_1db6_7be3 = 0;
  return uVar1;
}



// ===== FUN_1000_a8a8 @ 1000:a8a8 (size=36) =====

void __cdecl16far FUN_1000_a8a8(void)

{
  if (DAT_1db6_66e7 == 0) {
    FUN_1000_a666((char *)s_BGI_Error__graphics_not_initiali_1db6_69ff,0x1db6);
  }
  else {
    FUN_1000_a666((char *)s_BGI_Error__not_in_graphics_mode___1db6_69db,0x1db6);
  }
  FUN_1000_c1f0(1);
  return;
}



// ===== FUN_1000_a930 @ 1000:a930 (size=50) =====

bool __cdecl16near FUN_1000_a930(uint *param_1,undefined2 param_2)

{
  uint uVar1;
  uint uVar2;
  uint in_DX;
  
  uVar1 = FUN_1000_c208(param_2);
  uVar2 = uVar1 | in_DX;
  if (((uVar2 != 0) && (uVar1 == 0)) && (in_DX == 0x1db6)) {
    uVar2 = 0;
    in_DX = 0;
  }
  *param_1 = uVar1;
  ((uint *)param_1)[1] = in_DX;
  return uVar2 == 0;
}



// ===== FUN_1000_a962 @ 1000:a962 (size=57) =====

void __cdecl16near FUN_1000_a962(int *param_1,int param_2)

{
  int *piVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  piVar1 = (int *)param_1;
  if ((*param_1 != 0 || piVar1[1] != 0) && (param_2 != 0)) {
    FUN_1000_c1fc(*param_1,piVar1[1],param_2);
  }
  piVar1[1] = 0;
  *param_1 = 0;
  return;
}



// ===== FUN_1000_a99b @ 1000:a99b (size=60) =====

undefined2 FUN_1000_a99b(int param_1,int *param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  uVar3 = param_3 + *param_2;
  *param_2 = *param_2 - (uVar3 & 0xf);
  param_4 = param_4 + (uVar3 >> 4);
  puVar4 = (undefined1 *)(uVar3 & 0xf);
  if (puVar4 != (undefined1 *)0x0) {
    puVar5 = (undefined1 *)0x0;
    for (; param_1 != 0; param_1 = param_1 + -1) {
      puVar2 = puVar5;
      puVar5 = puVar5 + 1;
      puVar1 = puVar4;
      puVar4 = puVar4 + 1;
      *puVar2 = *puVar1;
    }
  }
  return 0;
}



// ===== FUN_1000_a9d7 @ 1000:a9d7 (size=229) =====

uint __cdecl16far FUN_1000_a9d7(int *param_1)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  piVar3 = (int *)param_1;
  if (DAT_1db6_66e7 == 3) {
    uVar1 = 0xfff5;
    DAT_1db6_7be3 = 0xfff5;
  }
  else {
    if (((*param_1 == 0x6b70) && (1 < *(byte *)(piVar3 + 0x43))) && (*(byte *)(piVar3 + 0x44) < 2))
    {
      uVar1 = 0;
      do {
        uVar4 = 0xffff;
        if ((int)DAT_1db6_66ed <= (int)uVar1) {
LAB_1000_aa5c:
          uVar1 = DAT_1db6_66ed;
          if (uVar4 == 0xffff) {
            iVar2 = DAT_1db6_66ed * 0x1a;
            DAT_1db6_66ed = DAT_1db6_66ed + 1;
            FUN_1000_a5dd(piVar3 + 0x45,uVar5,iVar2 + 0x66f8,0x1db6);
            uVar4 = uVar1;
          }
          uVar6 = FUN_1000_a99b(piVar3[0x42],piVar3 + 0x40,uVar5,piVar3,uVar5);
          ((undefined2 *)&DAT_1db6_6707)[uVar4 * 0xd] = (int)((ulong)uVar6 >> 0x10);
          ((undefined2 *)&DAT_1db6_6705)[uVar4 * 0xd] = (int)uVar6;
          return uVar4 | 0x80;
        }
        iVar2 = FUN_1000_a5fc(6,uVar1 * 0x1a + 0x66f8,0x1db6,piVar3 + 0x45,uVar5);
        if (iVar2 == 0) {
          uVar4 = uVar1;
          goto LAB_1000_aa5c;
        }
        uVar1 = uVar1 + 1;
      } while( true );
    }
    uVar1 = 0xfffc;
    DAT_1db6_7be3 = 0xfffc;
  }
  return uVar1;
}



// ===== FUN_1000_aabc @ 1000:aabc (size=304) =====

/* WARNING: Removing unreachable block (ram,0x0001ab40) */
/* WARNING: Removing unreachable block (ram,0x0001ab48) */
/* WARNING: Removing unreachable block (ram,0x0001ab75) */

int __cdecl16far FUN_1000_aabc(int *param_1)

{
  int *piVar1;
  undefined2 *puVar2;
  int iVar3;
  int *piVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  undefined4 local_14;
  int *local_10;
  uint local_c;
  
  if (*param_1 == 0x4b50) {
    uVar5 = (undefined2)((ulong)param_1 >> 0x10);
    iVar3 = -1;
    piVar4 = (int *)param_1;
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      piVar1 = piVar4;
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((char)*piVar1 != '\x1a');
    if (((char)piVar4[4] != '\0') && (*(byte *)(piVar4 + 5) < 2)) {
      local_14 = (int *)CONCAT22(uVar5,piVar4 + 1);
      local_c = 0;
      for (local_10 = (int *)&DAT_1db6_65e1;
          (local_c < 0xf && ((piVar4[2] != local_10[1] || (*local_14 != *local_10))));
          local_10 = (int *)((int)local_10 + 0xf)) {
        local_c = local_c + 1;
      }
      if (local_c < 0xf) {
        iVar3 = local_c * 0xf;
        puVar2 = (undefined2 *)((int)(undefined2 *)&DAT_1db6_65d7 + iVar3);
        FUN_1000_a962(puVar2,0x1db6,*(undefined2 *)((int)(undefined2 *)&DAT_1db6_65df + iVar3));
        *(undefined2 *)((int)(undefined2 *)&DAT_1db6_65d9 + iVar3) = 0;
        *puVar2 = 0;
        uVar6 = FUN_1000_a99b(piVar4[3],piVar4,uVar5,(int *)param_1,uVar5);
        *(undefined2 *)((int)(undefined2 *)&DAT_1db6_65dd + iVar3) = (int)((ulong)uVar6 >> 0x10);
        *(undefined2 *)((int)(undefined2 *)&DAT_1db6_65db + iVar3) = (int)uVar6;
        *(undefined2 *)((int)(undefined2 *)&DAT_1db6_65df + iVar3) = 0;
        return local_c + 1;
      }
      DAT_1db6_7be3 = 0xfff5;
      return -0xb;
    }
  }
  DAT_1db6_7be3 = 0xfff3;
  return -0xd;
}



// ===== FUN_1000_ace6 @ 1000:ace6 (size=138) =====

void __cdecl16near FUN_1000_ace6(void)

{
  DAT_1db6_66be = 0x1000;
  DAT_1db6_66bc = 0xa8a8;
  DAT_1db6_66ba = 0x1000;
  DAT_1db6_66b8 = 0xa8a8;
  DAT_1db6_66c2 = (undefined1 *)&DAT_1db6_7cd7;
  DAT_1db6_66c6 = 0;
  DAT_1db6_66c4 = 0;
  DAT_1db6_66d4 = 0;
  DAT_1db6_66d2 = 0;
  DAT_1db6_66ca = 0;
  DAT_1db6_66c8 = 0;
  DAT_1db6_66d0 = 0;
  DAT_1db6_66ce = 0;
  DAT_1db6_7ce3._2_2_ = 0;
  DAT_1db6_7ce3._0_2_ = 0;
  DAT_1db6_7ce7 = 0;
  DAT_1db6_7cff = 0;
  DAT_1db6_7cfd = 0;
  DAT_1db6_7d01 = 0;
  DAT_1db6_7ced = 0;
  DAT_1db6_66d8 = 1;
  DAT_1db6_66d6 = 1;
  DAT_1db6_66eb = 0;
  DAT_1db6_66e7 = 0;
  return;
}



// ===== FUN_1000_ad70 @ 1000:ad70 (size=71) =====

bool FUN_1000_ad70(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4,
                  undefined2 param_5,undefined2 param_6)

{
  undefined2 unaff_SS;
  undefined1 local_66 [100];
  
  *param_2 = 0;
  FUN_1000_a638(param_3,param_4,param_5,param_6,local_66,unaff_SS);
  DAT_1db6_7be3 = FUN_1000_a67f(param_1,(undefined2 *)param_2,param_2._2_2_,local_66,unaff_SS);
  return DAT_1db6_7be3 != 0;
}



// ===== FUN_1000_adb7 @ 1000:adb7 (size=274) =====

undefined2 FUN_1000_adb7(undefined2 param_1,undefined2 param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  undefined2 uVar3;
  
  FUN_1000_a638(0x6a4d,0x1db6,param_3 * 0x1a + 0x66ef,0x1db6,(undefined1 *)&DAT_1db6_6577,0x1db6);
  DAT_1db6_66be = ((undefined2 *)&DAT_1db6_6707)[param_3 * 0xd];
  DAT_1db6_66bc = ((undefined2 *)&DAT_1db6_6705)[param_3 * 0xd];
  if (DAT_1db6_66be == 0 && DAT_1db6_66bc == 0) {
    iVar1 = FUN_1000_ad70(0xfffc,(undefined2 *)&DAT_1db6_66cc,0x1db6,(undefined1 *)&DAT_1db6_6577,
                          0x1db6,param_1,param_2);
    if (iVar1 == 0) {
LAB_1000_ae3e:
      iVar1 = FUN_1000_a930((undefined2 *)&DAT_1db6_66c8,0x1db6,DAT_1db6_66cc);
      if (iVar1 == 0) {
        iVar1 = FUN_1000_a6c6(DAT_1db6_66c8,DAT_1db6_66ca,DAT_1db6_66cc,0);
        if (iVar1 == 0) {
          uVar2 = FUN_1000_a9d7(DAT_1db6_66c8,DAT_1db6_66ca);
          if (uVar2 == (param_3 | 0x80)) {
            DAT_1db6_66be =
                 (int)((ulong)*(undefined4 *)((undefined2 *)&DAT_1db6_6705 + param_3 * 0xd) >> 0x10)
            ;
            DAT_1db6_66bc = (int)*(undefined4 *)((undefined2 *)&DAT_1db6_6705 + param_3 * 0xd);
            FUN_1000_a676();
            goto LAB_1000_aec1;
          }
          FUN_1000_a676();
          DAT_1db6_7be3 = 0xfffc;
        }
        FUN_1000_a962((undefined2 *)&DAT_1db6_66c8,0x1db6,DAT_1db6_66cc);
      }
      else {
        FUN_1000_a676();
        DAT_1db6_7be3 = 0xfffb;
      }
    }
    else {
      iVar1 = FUN_1000_ad70(0xfffc,(undefined2 *)&DAT_1db6_66cc,0x1db6,(undefined1 *)&DAT_1db6_6577,
                            0x1db6,0,0);
      if (iVar1 == 0) goto LAB_1000_ae3e;
    }
    DAT_1db6_6577 = 0;
    uVar3 = 0;
  }
  else {
    DAT_1db6_66ca = 0;
    DAT_1db6_66c8 = 0;
    DAT_1db6_66cc = 0;
LAB_1000_aec1:
    uVar3 = 1;
  }
  return uVar3;
}



// ===== FUN_1000_aec9 @ 1000:aec9 (size=234) =====

void __cdecl16far FUN_1000_aec9(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined2 uVar4;
  int iVar5;
  undefined2 extraout_DX;
  undefined1 *puVar6;
  undefined2 unaff_SS;
  undefined1 local_10 [8];
  
  FUN_1000_c531(0x67f3,0x1db6,local_10,unaff_SS);
  uVar4 = extraout_DX;
  if (DAT_1db6_66e7 == 0) {
    FUN_1000_a8a8();
  }
  FUN_1000_b3d4(0,0,*(undefined2 *)(DAT_1db6_66c0 + 2),*(undefined2 *)(DAT_1db6_66c0 + 4),1);
  puVar3 = (undefined1 *)FUN_1000_8831();
  puVar6 = (undefined1 *)&DAT_1db6_7cc3;
  for (iVar5 = 0x11; iVar5 != 0; iVar5 = iVar5 + -1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  if (DAT_1db6_7cc3 != '\x01') {
    FUN_1000_b86c(0);
  }
  DAT_1db6_66e0 = 0;
  uVar4 = FUN_1000_87fb();
  setcolor(uVar4);
  FUN_1000_87fb();
  FUN_1000_b740(local_10);
  uVar4 = FUN_1000_87fb();
  setfillstyle(1,uVar4);
  FUN_1000_b639(0,0,1);
  FUN_1000_bb34(0,0,1);
  FUN_1000_baf3(0,2);
  FUN_1000_b4e4(0,0);
  return;
}



// ===== FUN_1000_afb3 @ 1000:afb3 (size=579) =====

void __cdecl16far FUN_1000_afb3(uint *param_1,int *param_2,int param_3,int param_4)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  uint local_a;
  
  local_a = 0;
  DAT_1db6_66ba = DAT_1db6_656a + (DAT_1db6_6568 + 0x20U >> 4);
  DAT_1db6_66b8 = 0;
  if (*param_1 == 0) {
    while (((int)local_a < DAT_1db6_66ed && (*param_1 == 0))) {
      if ((*(int *)(local_a * 0x1a + 0x6701) != 0 || *(int *)(local_a * 0x1a + 0x6703) != 0) &&
         (puVar1 = (undefined2 *)(local_a * 0x1a + 0x6701), iVar2 = (*(code *)*puVar1)(0x1000),
         iVar2 != -1)) {
        DAT_1db6_7cc1 = local_a;
        *param_1 = local_a + 0x80;
        *param_2 = iVar2;
      }
      local_a = local_a + 1;
    }
  }
  FUN_1000_857d((undefined2 *)&DAT_1db6_7cc1,0x1db6,(uint *)param_1,param_1._2_2_,(int *)param_2,
                param_2._2_2_);
  if ((int)*param_1 < 0) {
    DAT_1db6_7be3 = 0xfffe;
    *param_1 = 0xfffe;
  }
  else {
    DAT_1db6_7cd5 = *param_2;
    if (param_3 == 0 && param_4 == 0) {
      DAT_1db6_6584 = '\0';
    }
    else {
      FUN_1000_a5dd(param_3,param_4,(undefined1 *)&DAT_1db6_6584,0x1db6);
      if (DAT_1db6_6584 != '\0') {
        puVar5 = (undefined1 *)FUN_1000_a61d((undefined1 *)&DAT_1db6_6584,0x1db6);
        uVar3 = (undefined2)((ulong)puVar5 >> 0x10);
        puVar4 = (undefined1 *)puVar5;
        if ((puVar4[-1] != ':') && (puVar4[-1] != '\\')) {
          *puVar5 = 0x5c;
          puVar4[1] = 0;
        }
      }
    }
    if (0x80 < (int)*param_1) {
      DAT_1db6_7cc1 = *param_1 & 0x7f;
    }
    iVar2 = FUN_1000_adb7((undefined1 *)&DAT_1db6_6584,0x1db6,DAT_1db6_7cc1);
    if (iVar2 == 0) {
      *param_1 = DAT_1db6_7be3;
    }
    else {
      puVar4 = (undefined1 *)&DAT_1db6_7cd7;
      for (iVar2 = 0x3f; iVar2 != 0; iVar2 = iVar2 + -1) {
        puVar5 = puVar4;
        puVar4 = puVar4 + 1;
        *puVar5 = 0;
      }
      iVar2 = FUN_1000_a930((undefined4 *)&DAT_1db6_7ce3,0x1db6,DAT_1db6_65d5);
      if (iVar2 == 0) {
        DAT_1db6_7cd8 = 0;
        DAT_1db6_7ced = 0;
        DAT_1db6_66d0 = (undefined2)((ulong)DAT_1db6_7ce3 >> 0x10);
        DAT_1db6_66ce = (undefined2)DAT_1db6_7ce3;
        DAT_1db6_7ce7 = DAT_1db6_65d5;
        DAT_1db6_7d01 = DAT_1db6_65d5;
        DAT_1db6_7cf3 = 0x1db6;
        DAT_1db6_7cf1 = (undefined2 *)&DAT_1db6_7be3;
        DAT_1db6_7cfd = DAT_1db6_66ce;
        DAT_1db6_7cff = DAT_1db6_66d0;
        FUN_1000_83b5(0x1000,(undefined1 *)&DAT_1db6_7cd7,0x1db6);
        FUN_1000_a6ff((undefined1 *)&DAT_1db6_7bc6,0x1db6,DAT_1db6_66da,DAT_1db6_66dc,0x13);
        FUN_1000_8616((undefined1 *)&DAT_1db6_7cd7,0x1db6);
        if (DAT_1db6_7bc6 == '\0') {
          DAT_1db6_66c2 = (undefined1 *)&DAT_1db6_7cd7;
          DAT_1db6_66c0 = (undefined1 *)&DAT_1db6_7bc6;
          DAT_1db6_7c24 = FUN_1000_886f();
          DAT_1db6_66d6 = DAT_1db6_7bd4;
          DAT_1db6_66d8 = 10000;
          DAT_1db6_7c3f = 3;
          DAT_1db6_66e7 = 3;
          FUN_1000_aec9();
          DAT_1db6_7be3 = 0;
          return;
        }
        DAT_1db6_7be3 = CONCAT11(0xff,DAT_1db6_7bc6);
      }
      else {
        DAT_1db6_7be3 = 0xfffb;
        *param_1 = 0xfffb;
        FUN_1000_a962((undefined2 *)&DAT_1db6_66c8,0x1db6,DAT_1db6_66cc);
      }
    }
  }
  FUN_1000_ace6();
  return;
}



// ===== FUN_1000_b1f6 @ 1000:b1f6 (size=111) =====

uint __cdecl16far
FUN_1000_b1f6(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  int iVar1;
  uint uVar2;
  
  if ((int)DAT_1db6_66ed < 10) {
    FUN_1000_a5dd(param_1,param_2,DAT_1db6_66ed * 0x1a + 0x66ef,0x1db6);
    FUN_1000_a5dd(param_1,param_2,DAT_1db6_66ed * 0x1a + 0x66f8,0x1db6);
    iVar1 = DAT_1db6_66ed * 0x1a;
    *(undefined2 *)(iVar1 + 0x6703) = param_4;
    *(undefined2 *)(iVar1 + 0x6701) = param_3;
    uVar2 = DAT_1db6_66ed | 0x80;
    DAT_1db6_66ed = DAT_1db6_66ed + 1;
  }
  else {
    uVar2 = 0xffff;
  }
  return uVar2;
}



// ===== FUN_1000_b2eb @ 1000:b2eb (size=48) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far FUN_1000_b2eb(void)

{
  FUN_1000_8453();
  if (DAT_1db6_66c4 == (code *)0x0 && DAT_1db6_66c6 == 0) {
    DAT_1db6_66c6 = (int)((ulong)_DAT_1db6_66b8 >> 0x10);
    DAT_1db6_66c4 = (code *)_DAT_1db6_66b8;
    _DAT_1db6_66b8 = FUN_1000_a8a8;
  }
  return;
}



// ===== FUN_1000_b31b @ 1000:b31b (size=159) =====

void __cdecl16far FUN_1000_b31b(void)

{
  int iVar1;
  undefined2 *puVar2;
  uint uVar3;
  
  if (DAT_1db6_7c3f != '\0') {
    FUN_1000_b2eb();
    FUN_1000_a962((undefined2 *)&DAT_1db6_66ce,0x1db6,DAT_1db6_65d5);
    if (DAT_1db6_66c8 != 0 || DAT_1db6_66ca != 0) {
      FUN_1000_a962((undefined2 *)&DAT_1db6_66c8,0x1db6,DAT_1db6_66cc);
      iVar1 = DAT_1db6_7cc1;
      ((undefined2 *)&DAT_1db6_6707)[DAT_1db6_7cc1 * 0xd] = 0;
      ((undefined2 *)&DAT_1db6_6705)[iVar1 * 0xd] = 0;
    }
    FUN_1000_ace6();
    puVar2 = (undefined2 *)&DAT_1db6_65d7;
    for (uVar3 = 0; uVar3 < 0xf; uVar3 = uVar3 + 1) {
      if ((*(char *)(puVar2 + 5) != '\0') && (puVar2[4] != 0)) {
        FUN_1000_a962(puVar2,0x1db6,puVar2[4]);
        puVar2[1] = 0;
        *puVar2 = 0;
        puVar2[3] = 0;
        puVar2[2] = 0;
        puVar2[4] = 0;
      }
      puVar2 = (undefined2 *)((int)puVar2 + 0xf);
    }
  }
  return;
}



// ===== FUN_1000_b3ba @ 1000:b3ba (size=26) =====

void __cdecl16far FUN_1000_b3ba(void)

{
  FUN_1000_863b();
  FUN_1000_b4e4(0,0);
  return;
}



// ===== FUN_1000_b3d4 @ 1000:b3d4 (size=125) =====

void __cdecl16far
FUN_1000_b3d4(int param_1,int param_2,uint param_3,uint param_4,undefined2 param_5)

{
  if ((((param_1 < 0) || (param_2 < 0)) || (*(uint *)(DAT_1db6_66c0 + 2) < param_3)) ||
     (((*(uint *)(DAT_1db6_66c0 + 4) < param_4 || ((int)param_3 < param_1)) ||
      ((int)param_4 < param_2)))) {
    DAT_1db6_7be3 = 0xfff5;
  }
  else {
    DAT_1db6_7bd9 = param_1;
    DAT_1db6_7bdb = param_2;
    DAT_1db6_7bdd = param_3;
    DAT_1db6_7bdf = param_4;
    DAT_1db6_7be1 = param_5;
    FUN_1000_83f5(param_1,param_2,param_3,param_4,param_5);
    FUN_1000_b4e4(0,0);
  }
  return;
}



// ===== FUN_1000_b4e4 @ 1000:b4e4 (size=37) =====

void __cdecl16far FUN_1000_b4e4(undefined2 param_1,undefined2 param_2)

{
  FUN_1000_8652(param_1,param_2);
  DAT_1db6_66e3 = param_1;
  DAT_1db6_66e5 = param_2;
  return;
}



// ===== FUN_1000_b639 @ 1000:b639 (size=64) =====

void __cdecl16far FUN_1000_b639(uint param_1,undefined2 param_2,uint param_3)

{
  if ((param_1 < 5) && (param_3 < 4)) {
    DAT_1db6_7d16 = param_1;
    DAT_1db6_7d18 = param_2;
    DAT_1db6_7d1a = param_3;
    FUN_1000_890a(param_1,param_2,param_3);
  }
  else {
    DAT_1db6_7be3 = 0xfff5;
  }
  return;
}



// ===== rectangle @ 1000:b679 (size=82) =====

void __cdecl16far
rectangle(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  line(param_1,param_2,param_3,param_2);
  line(param_3,param_2,param_3,param_4);
  line(param_3,param_4,param_1,param_4);
  line(param_1,param_4,param_1,param_2);
  return;
}



// ===== setfillstyle @ 1000:b6e8 (size=56) =====

void __cdecl16far setfillstyle(uint param_1,int param_2)

{
  if ((param_1 < 0xc) && (-1 < param_2)) {
    DAT_1db6_7c34 = param_1;
    DAT_1db6_7c36 = param_2;
    FUN_1000_8978(param_1,param_2);
  }
  else {
    DAT_1db6_7be3 = 0xfff5;
  }
  return;
}



// ===== FUN_1000_b740 @ 1000:b740 (size=84) =====

void __cdecl16far FUN_1000_b740(undefined1 *param_1,uint param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  
  uVar3 = FUN_1000_87fb();
  if (uVar3 < param_2) {
    DAT_1db6_7be3 = 0xfff5;
  }
  else {
    DAT_1db6_7c34 = 0xc;
    DAT_1db6_7c36 = param_2;
    uVar7 = (undefined2)((ulong)param_1 >> 0x10);
    puVar6 = (undefined1 *)&DAT_1db6_7d1c;
    puVar5 = (undefined1 *)param_1;
    for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
      puVar2 = puVar6;
      puVar6 = puVar6 + 1;
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      *puVar2 = *puVar1;
    }
    FUN_1000_84db((undefined1 *)param_1,uVar7,param_2);
  }
  return;
}



// ===== FUN_1000_b794 @ 1000:b794 (size=38) =====

void FUN_1000_b794(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = DAT_1db6_66d8 >> 0xf;
  iVar3 = DAT_1db6_66d6 >> 0xf;
  iVar4 = DAT_1db6_66d8;
  uVar1 = FUN_1000_c3a8(DAT_1db6_66d8,iVar2);
  FUN_1000_c246(uVar1,iVar3,iVar4,iVar2);
  return;
}



// ===== FUN_1000_b86c @ 1000:b86c (size=56) =====

void __cdecl16far FUN_1000_b86c(uint param_1)

{
  if (param_1 < 0x10) {
    DAT_1db6_66e0 = (undefined1)param_1;
    if (param_1 == 0) {
      DAT_1db6_7cc4 = '\0';
    }
    else {
      DAT_1db6_7cc4 = ((undefined1 *)&DAT_1db6_7cc4)[param_1];
    }
    FUN_1000_888b((int)DAT_1db6_7cc4);
  }
  return;
}



// ===== FUN_1000_baf3 @ 1000:baf3 (size=65) =====

void __cdecl16far FUN_1000_baf3(int param_1,int param_2)

{
  if ((((param_1 < 0) || (2 < param_1)) || (param_2 < 0)) || (2 < param_2)) {
    DAT_1db6_7be3 = 0xfff5;
  }
  else {
    DAT_1db6_7c46 = param_1;
    DAT_1db6_7c48 = param_2;
    FUN_1000_850e(param_1,param_2);
  }
  return;
}



// ===== FUN_1000_bb34 @ 1000:bb34 (size=509) =====

void __cdecl16far FUN_1000_bb34(int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined2 unaff_SS;
  int local_14;
  int local_12;
  int local_10;
  undefined2 local_e;
  int local_c;
  undefined2 *local_a;
  
  if (*(char *)(DAT_1db6_66c0 + 1) == '\x03') goto LAB_1000_bd0d;
  if (((param_1 < 0x10) && (-1 < param_1)) &&
     ((param_1 == 0 || (((undefined1 *)&DAT_1db6_65e1)[(param_1 + -1) * 0xf] != '\0')))) {
    if ((param_1 == 0) || (param_1 == DAT_1db6_7c40)) goto LAB_1000_bd0d;
    iVar2 = (param_1 + -1) * 0xf;
    if (param_1 != DAT_1db6_66eb) {
      if ((DAT_1db6_66eb != 0) &&
         (*(int *)((int)(undefined2 *)&DAT_1db6_65df + (DAT_1db6_66eb + -1) * 0xf) != 0)) {
        iVar3 = (DAT_1db6_66eb + -1) * 0xf;
        local_a = (undefined2 *)((int)(undefined2 *)&DAT_1db6_65d7 + iVar3);
        FUN_1000_a962(local_a,0x1db6,*(undefined2 *)((int)(undefined2 *)&DAT_1db6_65df + iVar3));
        local_a[1] = 0;
        *local_a = 0;
        local_a[3] = 0;
        local_a[2] = 0;
        local_a[4] = 0;
      }
      if (*(int *)((int)(undefined2 *)&DAT_1db6_65db + iVar2) == 0 &&
          *(int *)((int)(undefined2 *)&DAT_1db6_65dd + iVar2) == 0) {
        FUN_1000_a638(0x6a52,0x1db6,(undefined1 *)&DAT_1db6_65e1 + iVar2,0x1db6,0x656e,0x1db6);
        iVar3 = FUN_1000_ad70(0xfff3,&local_14,unaff_SS,0x656e,0x1db6,(undefined1 *)&DAT_1db6_6584,
                              0x1db6);
        if ((iVar3 == 0) ||
           (iVar3 = FUN_1000_ad70(0xfff3,&local_14,unaff_SS,0x656e,0x1db6,0,0), iVar3 == 0)) {
          iVar3 = FUN_1000_a930(&local_12);
          if (iVar3 == 0) {
            local_c = local_10 + (local_12 + 0xfU >> 4);
            local_e = 0;
            iVar3 = FUN_1000_a6c6(0,local_c,local_14,0);
            if (iVar3 == 0) {
              FUN_1000_a676();
              iVar3 = FUN_1000_aabc(local_e,local_c);
              if (iVar3 == param_1) {
                *(int *)((int)(undefined2 *)&DAT_1db6_65d9 + iVar2) = local_10;
                *(int *)((int)(undefined2 *)&DAT_1db6_65d7 + iVar2) = local_12;
                *(int *)((int)(undefined2 *)&DAT_1db6_65df + iVar2) = local_14 + 0x10;
                goto LAB_1000_bcef;
              }
              FUN_1000_a962(&local_12);
              DAT_1db6_7be3 = -0xd;
            }
            else {
              FUN_1000_a962(&local_12);
            }
          }
          else {
            FUN_1000_a676();
            DAT_1db6_7be3 = -9;
          }
        }
        else if (DAT_1db6_7be3 == -3) {
          DAT_1db6_7be3 = -8;
        }
        goto LAB_1000_bd06;
      }
LAB_1000_bcef:
      DAT_1db6_66eb = param_1;
    }
    uVar1 = *(undefined4 *)((int)(undefined2 *)&DAT_1db6_65db + iVar2);
    DAT_1db6_66d4 = (undefined2)((ulong)uVar1 >> 0x10);
    DAT_1db6_66d2 = (undefined2)uVar1;
  }
  else {
    DAT_1db6_7be3 = -0xe;
LAB_1000_bd06:
    param_1 = 0;
    param_3 = 1;
  }
LAB_1000_bd0d:
  DAT_1db6_7c42 = param_2;
  DAT_1db6_7c44 = param_3;
  DAT_1db6_7c40 = param_1;
  FUN_1000_89de(param_1,param_2,param_3);
  return;
}



// ===== FUN_1000_bd8b @ 1000:bd8b (size=36) =====

bool __cdecl16near FUN_1000_bd8b(undefined2 param_1)

{
  bool bVar1;
  
  bVar1 = DAT_1db6_6a58 != 0x20;
  if (bVar1) {
    *(undefined2 *)(DAT_1db6_6a58 * 2 + 0x7d24) = param_1;
    DAT_1db6_6a58 = DAT_1db6_6a58 + 1;
  }
  return !bVar1;
}



// ===== FUN_1000_bdaf @ 1000:bdaf (size=32) =====

undefined1 * __cdecl16near FUN_1000_bdaf(undefined1 *param_1)

{
  undefined1 auStack_102 [256];
  
  if (param_1 < auStack_102) {
    DAT_1db6_008e = param_1;
  }
  else {
    DAT_1db6_0088 = 8;
    param_1 = (undefined1 *)0xffff;
  }
  return param_1;
}



// ===== FUN_1000_bdcf @ 1000:bdcf (size=50) =====

uint __cdecl16near FUN_1000_bdcf(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 auStack_82 [128];
  
  uVar1 = param_1 + DAT_1db6_008e;
  if ((param_2 + (uint)CARRY2(param_1,DAT_1db6_008e) + (uint)(0xfeff < uVar1) == 0) &&
     ((undefined1 *)(uVar1 + 0x100) < auStack_82 + 0x80)) {
    LOCK();
    UNLOCK();
    uVar2 = DAT_1db6_008e;
    DAT_1db6_008e = uVar1;
  }
  else {
    DAT_1db6_0088 = 8;
    uVar2 = 0xffff;
  }
  return uVar2;
}



// ===== FUN_1000_be01 @ 1000:be01 (size=12) =====

void __cdecl16near FUN_1000_be01(undefined2 param_1)

{
  FUN_1000_bdaf(param_1);
  return;
}



// ===== FUN_1000_be0d @ 1000:be0d (size=16) =====

void __cdecl16near FUN_1000_be0d(int param_1)

{
  FUN_1000_bdcf(param_1,param_1 >> 0xf);
  return;
}



// ===== FUN_1000_be1d @ 1000:be1d (size=511) =====

/* WARNING: Removing unreachable block (ram,0x0001bfa0) */
/* WARNING: Removing unreachable block (ram,0x0001bf26) */
/* WARNING: Removing unreachable block (ram,0x0001bf17) */
/* WARNING: Removing unreachable block (ram,0x0001c008) */

undefined2 * __cdecl16near FUN_1000_be1d(uint param_1,int param_2,int param_3)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  long lVar5;
  
  DAT_1db6_7d7e = FUN_1000_c23e(param_1,param_2,0x3c,0);
  uVar4 = FUN_1000_c246(param_1,param_2,0x3c,0);
  DAT_1db6_7d80 = FUN_1000_c23e(uVar4,0x3c,0);
  uVar4 = FUN_1000_c246(uVar4,0x3c,0);
  iVar2 = FUN_1000_c246(uVar4,0x88f8,0);
  DAT_1db6_7d88 = iVar2 * 4 + 0x46;
  iVar2 = iVar2 * 0x5b5;
  lVar5 = FUN_1000_c23e(uVar4,0x88f8,0);
  while( true ) {
    param_2 = (int)((ulong)lVar5 >> 0x10);
    param_1 = (uint)lVar5;
    uVar3 = 0x2238;
    if ((DAT_1db6_7d88 & 3) == 0) {
      uVar3 = 0x2250;
    }
    if ((lVar5 < 0x10000) && ((lVar5 < 0 || (param_1 < uVar3)))) break;
    iVar2 = iVar2 + uVar3 / 0x18;
    DAT_1db6_7d88 = DAT_1db6_7d88 + 1;
    lVar5 = CONCAT22(param_2 - (uint)(param_1 < uVar3),param_1 - uVar3);
  }
  if ((param_3 == 0) || (((DAT_1db6_6a6a == 0 || (lVar5 < 0xb12)) || (0x1bc1 < lVar5)))) {
    DAT_1db6_7d8e = 0;
  }
  else {
    lVar5 = lVar5 + 1;
    DAT_1db6_7d8e = 1;
  }
  DAT_1db6_7d82 = FUN_1000_c23e(lVar5,0x18,0);
  lVar5 = FUN_1000_c246(lVar5,0x18,0);
  DAT_1db6_7d8c = (int)lVar5;
  DAT_1db6_7d8a = (iVar2 + DAT_1db6_7d8c + 4) % 7;
  lVar5 = lVar5 + 1;
  if ((DAT_1db6_7d88 & 3) == 0) {
    if (lVar5 < 0x3d) {
      if (lVar5 == 0x3c) {
        DAT_1db6_7d84 = 0x1d;
        DAT_1db6_7d86 = 1;
        return (undefined2 *)&DAT_1db6_7d7e;
      }
    }
    else {
      lVar5 = CONCAT22((int)((ulong)lVar5 >> 0x10) - (uint)((int)lVar5 == 0),DAT_1db6_7d8c);
    }
  }
  DAT_1db6_7d86 = 0;
  for (; param_1 = (uint)lVar5, (int)(char)((undefined1 *)&DAT_1db6_6a5a)[DAT_1db6_7d86] < lVar5;
      lVar5 = lVar5 - (int)*pcVar1) {
    pcVar1 = (undefined1 *)&DAT_1db6_6a5a + DAT_1db6_7d86;
    DAT_1db6_7d86 = DAT_1db6_7d86 + 1;
  }
  DAT_1db6_7d84 = param_1;
  return (undefined2 *)&DAT_1db6_7d7e;
}



// ===== FUN_1000_c01c @ 1000:c01c (size=21) =====

void __cdecl16near FUN_1000_c01c(undefined2 *param_1)

{
  FUN_1000_be1d(*param_1,param_1[1],0);
  return;
}



// ===== FUN_1000_c031 @ 1000:c031 (size=50) =====

void __cdecl16near FUN_1000_c031(uint *param_1)

{
  FUN_1000_be1d(*param_1 - DAT_1db6_6a66,
                (param_1[1] - DAT_1db6_6a68) - (uint)(*param_1 < DAT_1db6_6a66),1);
  return;
}



// ===== FUN_1000_c063 @ 1000:c063 (size=62) =====

undefined2 __cdecl16near FUN_1000_c063(undefined2 *param_1)

{
  FUN_1000_c6e4(0x7d64,(char *)s__s__s__02d__02d__02d__02d__4d_1db6_6ade,
                *(undefined2 *)(param_1[6] * 2 + 0x6a6c),*(undefined2 *)(param_1[4] * 2 + 0x6a7a),
                param_1[3],param_1[2],param_1[1],*param_1,param_1[5] + 0x76c);
  return 0x7d64;
}



// ===== FUN_1000_c0a1 @ 1000:c0a1 (size=17) =====

void __cdecl16near FUN_1000_c0a1(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = FUN_1000_c031(param_1);
  FUN_1000_c063(uVar1);
  return;
}



// ===== FUN_1000_c0b3 @ 1000:c0b3 (size=19) =====

void FUN_1000_c0b3(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  FUN_1000_018d();
  return;
}



// ===== FUN_1000_c0cf @ 1000:c0cf (size=1) =====

void __cdecl16near FUN_1000_c0cf(void)

{
  return;
}



// ===== FUN_1000_c0d0 @ 1000:c0d0 (size=47) =====

void __cdecl16near FUN_1000_c0d0(void)

{
  int iVar1;
  
  while (iVar1 = DAT_1db6_6a58 + -1, DAT_1db6_6a58 != 0) {
    DAT_1db6_6a58 = iVar1;
    (*(code *)*(undefined2 *)(iVar1 * 2 + 0x7d24))();
  }
  DAT_1db6_6a58 = iVar1;
  (*DAT_1db6_6b56)();
  (*DAT_1db6_6b58)();
  (*DAT_1db6_6b5a)();
  FUN_1000_0115();
  return;
}



// ===== FUN_1000_c0ff @ 1000:c0ff (size=168) =====

void __cdecl16near FUN_1000_c0ff(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  
  if (param_1 != (int *)0x0) {
    piVar3 = param_1 + -1;
    for (piVar2 = DAT_1db6_6b62;
        ((piVar3 <= piVar2 || ((int *)piVar2[1] <= piVar3)) &&
        ((piVar2 < (int *)piVar2[1] || ((piVar3 <= piVar2 && ((int *)piVar2[1] <= piVar3))))));
        piVar2 = (int *)piVar2[1]) {
    }
    if (*piVar3 + (int)piVar3 == piVar2[1]) {
      *piVar3 = *piVar3 + *(int *)piVar2[1];
      *param_1 = *(int *)(piVar2[1] + 2);
    }
    else {
      *param_1 = piVar2[1];
    }
    if ((int *)(*piVar2 + (int)piVar2) == piVar3) {
      *piVar2 = *piVar2 + *piVar3;
      piVar2[1] = *param_1;
      piVar3 = piVar2;
    }
    else {
      piVar2[1] = (int)piVar3;
    }
    iVar1 = FUN_1000_bdcf(0,0);
    if (iVar1 == *piVar3 + (int)piVar3) {
      for (piVar2 = piVar3; (int *)piVar2[1] != piVar3; piVar2 = (int *)piVar2[1]) {
      }
      piVar2[1] = piVar3[1];
      FUN_1000_be01(piVar3);
    }
    DAT_1db6_6b62 = piVar2;
  }
  return;
}



// ===== FUN_1000_c1a7 @ 1000:c1a7 (size=20) =====

void __cdecl16near FUN_1000_c1a7(undefined2 *param_1)

{
  code *pcVar1;
  undefined2 in_CX;
  undefined2 extraout_DX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  *param_1 = in_CX;
  param_1[1] = extraout_DX;
  return;
}



// ===== FUN_1000_c1bb @ 1000:c1bb (size=20) =====

void __cdecl16near FUN_1000_c1bb(undefined2 *param_1)

{
  code *pcVar1;
  undefined2 in_CX;
  undefined2 extraout_DX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  *param_1 = in_CX;
  param_1[1] = extraout_DX;
  return;
}



// ===== FUN_1000_c1cf @ 1000:c1cf (size=16) =====

undefined2 __cdecl16near FUN_1000_c1cf(void)

{
  code *pcVar1;
  undefined2 in_BX;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return in_BX;
}



// ===== FUN_1000_c1df @ 1000:c1df (size=17) =====

void __cdecl16near FUN_1000_c1df(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_c1f0 @ 1000:c1f0 (size=12) =====

void __cdecl16far FUN_1000_c1f0(undefined2 param_1)

{
  FUN_1000_c0d0(param_1);
  return;
}



// ===== FUN_1000_c1fc @ 1000:c1fc (size=12) =====

void __cdecl16far FUN_1000_c1fc(undefined2 param_1)

{
  FUN_1000_c0ff(param_1);
  return;
}



// ===== FUN_1000_c208 @ 1000:c208 (size=14) =====

void __cdecl16far FUN_1000_c208(undefined2 param_1)

{
  FUN_1000_c3c1(param_1);
  return;
}



// ===== FUN_1000_c216 @ 1000:c216 (size=18) =====

void __cdecl16near FUN_1000_c216(undefined2 param_1)

{
  FUN_1000_a9d7(param_1,0x1000);
  return;
}



// ===== FUN_1000_c228 @ 1000:c228 (size=18) =====

void __cdecl16near FUN_1000_c228(undefined2 param_1)

{
  FUN_1000_aabc(param_1,0x1000);
  return;
}



// ===== FUN_1000_c23e @ 1000:c23e (size=4) =====

/* WARNING: Removing unreachable block (ram,0x0001c27c) */

undefined4 __stdcall16far FUN_1000_c23e(int param_1,uint param_2,uint param_3,uint param_4)

{
  ulong uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  
  uVar4 = 0;
  bVar6 = (int)param_2 < 0;
  if (bVar6) {
    bVar5 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint)bVar5 - param_2;
  }
  if ((int)param_4 < 0) {
    bVar5 = param_3 != 0;
    param_3 = -param_3;
    param_4 = -(uint)bVar5 - param_4;
  }
  if (param_4 == 0 && param_2 == 0) {
    uVar4 = (uint)(CONCAT22(param_2,param_1) % (ulong)param_3);
    uVar3 = 0;
  }
  else {
    iVar2 = 0x20;
    uVar3 = 0;
    do {
      bVar5 = param_1 < 0;
      param_1 = param_1 * 2;
      uVar1 = (ulong)CONCAT12(bVar5,param_2) << 1;
      param_2 = (uint)uVar1 | (uint)bVar5;
      bVar5 = (uVar1 & 0x10000) != 0;
      uVar1 = (ulong)CONCAT12(bVar5,uVar4) << 1;
      uVar4 = (uint)uVar1 | (uint)bVar5;
      uVar3 = uVar3 << 1 | (uint)((uVar1 & 0x10000) != 0);
      if ((param_4 <= uVar3) && ((param_4 < uVar3 || (param_3 <= uVar4)))) {
        bVar5 = uVar4 < param_3;
        uVar4 = uVar4 - param_3;
        uVar3 = (uVar3 - param_4) - (uint)bVar5;
        param_1 = param_1 + 1;
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (bVar6) {
    bVar6 = uVar4 != 0;
    uVar4 = -uVar4;
    uVar3 = -(uint)bVar6 - uVar3;
  }
  return CONCAT22(uVar3,uVar4);
}



// ===== FUN_1000_c246 @ 1000:c246 (size=127) =====

/* WARNING: Removing unreachable block (ram,0x0001c2b0) */

undefined4 __stdcall16far FUN_1000_c246(int param_1,uint param_2,uint param_3,uint param_4)

{
  ulong uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  
  uVar3 = 0;
  bVar6 = (int)param_2 < 0;
  if (bVar6) {
    bVar5 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint)bVar5 - param_2;
  }
  if ((int)param_4 < 0) {
    bVar5 = param_3 != 0;
    param_3 = -param_3;
    param_4 = -(uint)bVar5 - param_4;
    bVar6 = !bVar6;
  }
  if (param_4 == 0 && param_2 == 0) {
    param_1 = (int)(CONCAT22(param_2,param_1) / (ulong)param_3);
    param_2 = 0;
  }
  else {
    iVar2 = 0x20;
    uVar4 = 0;
    do {
      bVar5 = param_1 < 0;
      param_1 = param_1 * 2;
      uVar1 = (ulong)CONCAT12(bVar5,param_2) << 1;
      param_2 = (uint)uVar1 | (uint)bVar5;
      bVar5 = (uVar1 & 0x10000) != 0;
      uVar1 = (ulong)CONCAT12(bVar5,uVar3) << 1;
      uVar3 = (uint)uVar1 | (uint)bVar5;
      uVar4 = uVar4 << 1 | (uint)((uVar1 & 0x10000) != 0);
      if ((param_4 <= uVar4) && ((param_4 < uVar4 || (param_3 <= uVar3)))) {
        bVar5 = uVar3 < param_3;
        uVar3 = uVar3 - param_3;
        uVar4 = (uVar4 - param_4) - (uint)bVar5;
        param_1 = param_1 + 1;
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (bVar6) {
    bVar6 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint)bVar6 - param_2;
  }
  return CONCAT22(param_2,param_1);
}



// ===== FUN_1000_c2c5 @ 1000:c2c5 (size=125) =====

char * FUN_1000_c2c5(char param_1,char param_2,uint param_3,char *param_4,uint param_5,uint param_6)

{
  char *pcVar1;
  byte bVar2;
  ulong uVar3;
  char cVar4;
  int iVar5;
  byte *pbVar6;
  char *pcVar7;
  bool bVar8;
  byte local_28 [34];
  
  pcVar7 = param_4;
  if ((param_3 < 0x25) && (1 < (byte)param_3)) {
    if (((int)param_6 < 0) && (param_2 != '\0')) {
      *param_4 = '-';
      pcVar7 = param_4 + 1;
      bVar8 = param_5 != 0;
      param_5 = -param_5;
      param_6 = -(uint)bVar8 - param_6;
    }
    pbVar6 = local_28;
    if (param_6 == 0) goto LAB_1000_c30f;
    do {
      uVar3 = (ulong)param_6;
      param_6 = param_6 / param_3;
      uVar3 = uVar3 % (ulong)param_3 << 0x10 | (ulong)param_5;
      param_5 = (uint)(uVar3 / param_3);
      *pbVar6 = (byte)(uVar3 % (ulong)param_3);
      pbVar6 = pbVar6 + 1;
    } while (param_6 != 0);
    while (param_5 != 0) {
LAB_1000_c30f:
      *pbVar6 = (byte)(param_5 % param_3);
      pbVar6 = pbVar6 + 1;
      param_5 = param_5 / param_3;
    }
    iVar5 = (int)pbVar6 - (int)local_28;
    do {
      pbVar6 = pbVar6 + -1;
      bVar2 = *pbVar6;
      if (bVar2 < 10) {
        cVar4 = bVar2 + 0x30;
      }
      else {
        cVar4 = (bVar2 - 10) + param_1;
      }
      pcVar1 = pcVar7;
      pcVar7 = pcVar7 + 1;
      *pcVar1 = cVar4;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *pcVar7 = '\0';
  return param_4;
}



// ===== FUN_1000_c342 @ 1000:c342 (size=39) =====

void __cdecl16near FUN_1000_c342(int param_1,undefined2 param_2,int param_3)

{
  int iVar1;
  
  if (param_3 == 10) {
    iVar1 = param_1 >> 0xf;
  }
  else {
    iVar1 = 0;
  }
  FUN_1000_c2c5(0x61,1,param_3,param_2,param_1,iVar1);
  return;
}



// ===== FUN_1000_c369 @ 1000:c369 (size=26) =====

void __cdecl16near
FUN_1000_c369(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  uint in_AX;
  
  FUN_1000_c2c5(0x61,in_AX & 0xff00,param_4,param_3,param_1,param_2);
  return;
}



// ===== FUN_1000_c383 @ 1000:c383 (size=37) =====

void __cdecl16near
FUN_1000_c383(undefined2 param_1,undefined2 param_2,undefined2 param_3,int param_4)

{
  FUN_1000_c2c5(0x61,param_4 == 10,param_4,param_3,param_1,param_2);
  return;
}



// ===== FUN_1000_c3a8 @ 1000:c3a8 (size=25) =====

int __cdecl16far FUN_1000_c3a8(void)

{
  int in_AX;
  int in_BX;
  
  return in_AX * in_BX;
}



// ===== FUN_1000_c3c1 @ 1000:c3c1 (size=156) =====

uint * __cdecl16near FUN_1000_c3c1(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  uint *local_a;
  
  if (param_1 == 0) {
    puVar1 = (uint *)0x0;
  }
  else {
    uVar2 = param_1 + 5U & 0xfffe;
    local_a = DAT_1db6_6b62;
    puVar3 = (uint *)DAT_1db6_6b62[1];
    while (puVar1 = puVar3, *puVar1 < uVar2) {
      if (puVar1 == DAT_1db6_6b62) {
        puVar3 = (uint *)FUN_1000_bdcf(uVar2,0);
        if (puVar3 == (uint *)0xffff) {
          return (uint *)0x0;
        }
        *puVar3 = uVar2;
        return puVar3 + 1;
      }
      local_a = puVar1;
      puVar3 = (uint *)puVar1[1];
    }
    if (uVar2 + 4 < *puVar1) {
      *puVar1 = *puVar1 - uVar2;
      puVar1 = (uint *)(*puVar1 + (int)puVar1);
      *puVar1 = uVar2;
    }
    else {
      local_a[1] = puVar1[1];
    }
    DAT_1db6_6b62 = local_a;
    puVar1 = puVar1 + 1;
  }
  return puVar1;
}



// ===== FUN_1000_c45d @ 1000:c45d (size=33) =====

undefined2 * __cdecl16near FUN_1000_c45d(undefined2 *param_1,undefined2 *param_2,uint param_3)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  undefined2 *puVar4;
  
  puVar4 = param_1;
  for (uVar3 = param_3 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = param_2;
    param_2 = param_2 + 1;
    *puVar2 = *puVar1;
  }
  if ((param_3 & 1) != 0) {
    *(undefined1 *)puVar4 = *(undefined1 *)param_2;
  }
  return param_1;
}



// ===== movmem @ 1000:c47e (size=75) =====

void __cdecl16near movmem(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined2 *puVar7;
  undefined2 *puVar8;
  bool bVar9;
  
  bVar9 = param_1 < param_2;
  uVar5 = (uint)bVar9;
  if (uVar5 != 0) {
    param_1 = param_1 + (param_3 - 1);
    param_2 = param_2 + (param_3 - 1);
  }
  if (((uint)param_2 & 1) != 0) {
    if (param_3 == 0) {
      return;
    }
    puVar3 = param_2;
    param_2 = param_2 + (uint)bVar9 * -2 + 1;
    puVar1 = param_1;
    param_1 = param_1 + (uint)bVar9 * -2 + 1;
    *puVar3 = *puVar1;
    param_3 = param_3 - 1;
  }
  puVar7 = (undefined2 *)(param_1 + -uVar5);
  puVar8 = (undefined2 *)(param_2 + -uVar5);
  for (uVar6 = param_3 >> 1; uVar6 != 0; uVar6 = uVar6 - 1) {
    puVar4 = puVar8;
    puVar8 = puVar8 + (uint)bVar9 * -2 + 1;
    puVar2 = puVar7;
    puVar7 = puVar7 + (uint)bVar9 * -2 + 1;
    *puVar4 = *puVar2;
  }
  if ((param_3 & 1) != 0) {
    *(undefined1 *)((int)puVar8 + uVar5) = *(undefined1 *)((int)puVar7 + uVar5);
  }
  return;
}



// ===== FUN_1000_c4c9 @ 1000:c4c9 (size=22) =====

undefined2 __cdecl16near FUN_1000_c4c9(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  movmem(param_2,param_1,param_3);
  return param_1;
}



// ===== outportb @ 1000:c4df (size=12) =====

undefined4 __cdecl16near outportb(undefined2 param_1,undefined2 param_2)

{
  out(param_1,param_2);
  return CONCAT22(param_1,param_2);
}



// ===== FUN_1000_c4eb @ 1000:c4eb (size=12) =====

undefined1 __cdecl16near FUN_1000_c4eb(undefined2 param_1,undefined1 param_2)

{
  out(param_1,param_2);
  return param_2;
}



// ===== srand @ 1000:c4f7 (size=17) =====

void __cdecl16near srand(undefined2 param_1)

{
  DAT_1db6_6b66 = 0;
  DAT_1db6_6b64 = param_1;
  return;
}



// ===== rand @ 1000:c508 (size=37) =====

uint __cdecl16near rand(void)

{
  uint uVar1;
  
  uVar1 = FUN_1000_c3a8();
  DAT_1db6_6b66 = DAT_1db6_6b66 + (0xfffe < uVar1);
  DAT_1db6_6b64 = uVar1 + 1;
  return DAT_1db6_6b66 & 0x7fff;
}



// ===== thunk_FUN_1000_c0b3 @ 1000:c52d (size=4) =====

void thunk_FUN_1000_c0b3(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001c52d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1db6_6d9c)();
  return;
}



// ===== FUN_1000_c531 @ 1000:c531 (size=44) =====

void __stdcall16far FUN_1000_c531(undefined1 *param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int in_CX;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  byte bVar7;
  
  uVar6 = (uint)((ulong)param_1 >> 0x10);
  puVar3 = (undefined1 *)param_1;
  uVar5 = (uint)((ulong)param_2 >> 0x10);
  puVar4 = (undefined1 *)param_2;
  if ((uVar5 < uVar6) || (puVar4 < puVar3)) {
    puVar3 = puVar3 + in_CX + -1;
    puVar4 = puVar4 + in_CX + -1;
    bVar7 = 1;
  }
  else {
    bVar7 = 0;
  }
  for (; in_CX != 0; in_CX = in_CX + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + (uint)bVar7 * -2 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + (uint)bVar7 * -2 + 1;
    *puVar2 = *puVar1;
  }
  return;
}



// ===== FUN_1000_c563 @ 1000:c563 (size=195) =====

/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING: Unable to track spacebase fully for stack */

void FUN_1000_c563(void)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  byte bVar4;
  undefined1 *puVar5;
  uint uVar6;
  int iVar7;
  int extraout_DX;
  int extraout_DX_00;
  int *piVar8;
  char *pcVar9;
  char *pcVar10;
  undefined2 uVar11;
  undefined2 unaff_SS;
  bool bVar12;
  undefined1 uVar13;
  undefined1 uStack0000;
  uint auStack_4 [2];
  
  DAT_1000_c55f = 0x1db6;
  pcVar9 = (char *)(DAT_1db6_007e + 2);
  uVar6 = 1;
  uVar11 = DAT_1db6_0084;
  DAT_1000_c55d = _uStack0000;
  if (2 < DAT_1db6_0086) {
    uVar6 = 0x7f;
    pcVar10 = pcVar9;
    do {
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar1 = pcVar10;
      pcVar10 = pcVar10 + 1;
    } while (*pcVar1 != '\0');
    if (uVar6 == 0) goto LAB_1000_c614;
    uVar6 = uVar6 ^ 0x7f;
    uVar11 = DAT_1db6_0080;
  }
  puVar5 = (undefined1 *)(*(byte *)&DAT_1db6_0080 + 2 + uVar6 & 0xfffe);
  iVar3 = -(int)puVar5;
  pcVar10 = &uStack0000 + iVar3;
  if (puVar5 <= &uStack0000) {
    *(uint *)((int)auStack_4 + iVar3 + 2) = uVar6;
    while (uVar6 - 1 != 0) {
      pcVar2 = pcVar10;
      pcVar10 = pcVar10 + 1;
      pcVar1 = pcVar9;
      pcVar9 = pcVar9 + 1;
      *pcVar2 = *pcVar1;
      uVar6 = uVar6 - 1;
    }
    bVar12 = false;
    *pcVar10 = '\0';
    uVar13 = uVar6 == 0;
LAB_1000_c5d0:
    *(undefined2 *)((int)auStack_4 + iVar3) = 0xc5d3;
    bVar4 = FUN_1000_c5ec();
    iVar7 = extraout_DX;
    if (bVar12 || (bool)uVar13) {
      do {
        uVar11 = DAT_1000_c55f;
        if (bVar12) {
          iVar7 = *(int *)((int)auStack_4 + iVar3 + 2) + iVar7;
          *(uint *)&DAT_1db6_0078 = uVar6;
          piVar8 = (int *)(&uStack0000 + (uVar6 + 1) * -2);
          if (&uStack0000 < (undefined1 *)((uVar6 + 1) * 2)) goto LAB_1000_c614;
          *(undefined2 *)&DAT_1db6_007a = piVar8;
          goto LAB_1000_c634;
        }
        *(undefined2 *)((int)auStack_4 + iVar3) = 0xc5da;
        bVar4 = FUN_1000_c5ec();
        iVar7 = extraout_DX_00;
      } while (!bVar12 && !(bool)uVar13);
    }
    if ((bVar4 != 0x20) && (bVar4 != 0xd)) goto code_r0x0001c5e4;
    goto LAB_1000_c5e8;
  }
LAB_1000_c614:
  FUN_1000_018d();
  return;
code_r0x0001c5e4:
  bVar12 = bVar4 < 9;
  uVar13 = false;
  if (bVar4 == 9) {
LAB_1000_c5e8:
    bVar12 = false;
    uVar13 = true;
  }
  goto LAB_1000_c5d0;
  while( true ) {
    *piVar8 = (int)register0x00000010;
    piVar8 = piVar8 + 1;
    do {
      pcVar1 = (char *)register0x00000010;
      register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 1);
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0 && *pcVar1 != '\0');
    if (*pcVar1 != '\0') break;
LAB_1000_c634:
    if (iVar7 == 0) break;
  }
  *piVar8 = 0;
                    /* WARNING: Could not recover jumptable at 0x0001c649. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1000_c55d)();
  return;
}



// ===== FUN_1000_c5ec @ 1000:c5ec (size=40) =====

int __cdecl16near FUN_1000_c5ec(void)

{
  char cVar1;
  undefined1 uVar2;
  int in_AX;
  int iVar3;
  int in_CX;
  char *unaff_SI;
  undefined1 *unaff_DI;
  undefined2 unaff_ES;
  
  uVar2 = (undefined1)in_AX;
  if (in_AX != 0) {
    *unaff_DI = uVar2;
  }
  iVar3 = in_AX << 8;
  if (in_CX != 0) {
    cVar1 = *unaff_SI;
    iVar3 = CONCAT11(uVar2,cVar1 + -0x22);
    if ((((char)(cVar1 + -0x22) != '\0') && (iVar3 = CONCAT11(uVar2,cVar1), cVar1 == '\\')) &&
       (unaff_SI[1] == '\"')) {
      iVar3 = CONCAT11(uVar2,unaff_SI[1]);
    }
  }
  return iVar3;
}



// ===== FUN_1000_c64e @ 1000:c64e (size=19) =====

void __cdecl16near FUN_1000_c64e(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_c661 @ 1000:c661 (size=19) =====

void __cdecl16near FUN_1000_c661(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_c674 @ 1000:c674 (size=74) =====

void __cdecl16near FUN_1000_c674(void)

{
  char *pcVar1;
  char *pcVar2;
  undefined2 uVar3;
  char *pcVar4;
  undefined2 *puVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  
  iVar6 = DAT_1db6_007e;
  pcVar4 = (char *)FUN_1000_c3c1();
  uVar3 = DAT_1db6_0080;
  if (pcVar4 != (char *)0x0) {
    pcVar7 = (char *)0x0;
    pcVar8 = pcVar4;
    for (; iVar6 != 0; iVar6 = iVar6 + -1) {
      pcVar2 = pcVar8;
      pcVar8 = pcVar8 + 1;
      pcVar1 = pcVar7;
      pcVar7 = pcVar7 + 1;
      *pcVar2 = *pcVar1;
    }
    puVar5 = (undefined2 *)FUN_1000_c3c1(DAT_1db6_0082);
    DAT_1db6_007c = puVar5;
    if (puVar5 != (undefined2 *)0x0) {
      iVar6 = -1;
      do {
        *puVar5 = pcVar4;
        puVar5 = puVar5 + 1;
        do {
          if (iVar6 == 0) break;
          iVar6 = iVar6 + -1;
          pcVar1 = pcVar4;
          pcVar4 = pcVar4 + 1;
        } while (*pcVar1 != '\0');
        if (*pcVar4 == '\0') {
          *puVar5 = 0;
          return;
        }
      } while( true );
    }
  }
  FUN_1000_018d();
  return;
}



// ===== FUN_1000_c6be @ 1000:c6be (size=38) =====

undefined2 FUN_1000_c6be(int *param_1,int param_2,undefined2 param_3)

{
  FUN_1000_c45d(*param_1,param_3,param_2);
  *param_1 = *param_1 + param_2;
  *(undefined1 *)*param_1 = 0;
  return 0;
}



// ===== FUN_1000_c6e4 @ 1000:c6e4 (size=29) =====

void __cdecl16near FUN_1000_c6e4(undefined1 *param_1,undefined2 param_2,undefined1 param_3)

{
  *param_1 = 0;
  FUN_1000_cad4(&param_3,param_2,&param_1,0xc6be);
  return;
}



// ===== FUN_1000_c701 @ 1000:c701 (size=28) =====

void __cdecl16near FUN_1000_c701(undefined1 *param_1,undefined2 param_2,undefined2 param_3)

{
  *param_1 = 0;
  FUN_1000_cad4(param_3,param_2,&param_1,0xc6be);
  return;
}



// ===== FUN_1000_c71d @ 1000:c71d (size=50) =====

undefined2 __cdecl16near FUN_1000_c71d(undefined2 *param_1)

{
  undefined1 local_a [4];
  undefined1 local_6 [4];
  
  FUN_1000_c8c7(*param_1,param_1[1],local_a,local_6);
  FUN_1000_c64e(local_a);
  FUN_1000_c661(local_6);
  return 0;
}



// ===== time @ 1000:c74f (size=71) =====

undefined4 __cdecl16near time(undefined2 *param_1)

{
  undefined4 uVar1;
  undefined1 local_e [4];
  undefined1 local_a [8];
  
  FUN_1000_c1a7(local_e);
  FUN_1000_c1bb(local_a);
  uVar1 = FUN_1000_c796(local_e,local_a);
  if (param_1 != (undefined2 *)0x0) {
    param_1[1] = (int)((ulong)uVar1 >> 0x10);
    *param_1 = (int)uVar1;
  }
  return uVar1;
}



// ===== FUN_1000_c796 @ 1000:c796 (size=305) =====

undefined4 __cdecl16near FUN_1000_c796(uint *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  bool bVar9;
  uint local_c;
  int local_a;
  int local_8;
  
  bVar9 = 0x59ff < DAT_1db6_6a66;
  uVar1 = DAT_1db6_6a66 + 0xa600;
  iVar8 = DAT_1db6_6a68 + 0x12ce;
  uVar5 = *param_1;
  iVar6 = (int)(uVar5 - 0x7bc) >> 0xf;
  uVar2 = FUN_1000_c3a8();
  uVar3 = uVar2 + uVar1;
  iVar7 = 0;
  uVar4 = FUN_1000_c3a8();
  local_c = uVar4 + uVar3;
  local_a = iVar7 + iVar6 + iVar8 + (uint)bVar9 + (uint)CARRY2(uVar2,uVar1) +
            (uint)CARRY2(uVar4,uVar3);
  if ((uVar5 - 0x7bc & 3) != 0) {
    bVar9 = 0xae7f < local_c;
    local_c = local_c + 0x5180;
    local_a = local_a + 1 + (uint)bVar9;
  }
  iVar6 = 0;
  iVar8 = (int)*(char *)((int)param_1 + 3);
  while (0 < iVar8 + -1) {
    iVar6 = iVar6 + *(char *)((int)(undefined2 *)&DAT_1db6_6b68 + iVar8);
    iVar8 = iVar8 + -1;
  }
  local_8 = (iVar6 + (char)param_1[1] + -1) * 0x18 + (uint)*(byte *)(param_2 + 1);
  if (((DAT_1db6_6a6a != 0) && (0xb11 < local_8)) && (local_8 < 0x1bc2)) {
    local_8 = local_8 + -1;
  }
  if (('\x02' < *(char *)((int)param_1 + 3)) && ((*param_1 & 3) == 0)) {
    local_8 = local_8 + 0x18;
  }
  local_8 = local_8 >> 0xf;
  uVar5 = FUN_1000_c3a8();
  iVar8 = 0;
  uVar1 = FUN_1000_c3a8();
  uVar2 = uVar1 + *(byte *)(param_2 + 3);
  return CONCAT22(iVar8 + (uint)CARRY2(uVar1,(uint)*(byte *)(param_2 + 3)) +
                  local_8 + local_a + (uint)CARRY2(uVar5,local_c) +
                  (uint)CARRY2(uVar2,uVar5 + local_c),uVar2 + uVar5 + local_c);
}



// ===== FUN_1000_c8c7 @ 1000:c8c7 (size=484) =====

/* WARNING: Removing unreachable block (ram,0x0001ca37) */
/* WARNING: Removing unreachable block (ram,0x0001c9e7) */
/* WARNING: Removing unreachable block (ram,0x0001c984) */
/* WARNING: Removing unreachable block (ram,0x0001c9d8) */
/* WARNING: Removing unreachable block (ram,0x0001ca99) */

void __cdecl16near FUN_1000_c8c7(uint param_1,int param_2,uint *param_3,undefined1 *param_4)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  long lVar6;
  long lVar7;
  
  iVar3 = param_1 - (DAT_1db6_6a66 + 0xa600);
  iVar4 = (param_2 - (DAT_1db6_6a68 + 0x12ce + (uint)(0x59ff < DAT_1db6_6a66))) -
          (uint)(param_1 < DAT_1db6_6a66 + 0xa600);
  param_4[2] = 0;
  uVar2 = FUN_1000_c23e(iVar3,iVar4,0x3c,0);
  param_4[3] = uVar2;
  uVar5 = FUN_1000_c246(iVar3,iVar4,0x3c,0);
  uVar2 = FUN_1000_c23e(uVar5,0x3c,0);
  *param_4 = uVar2;
  uVar5 = FUN_1000_c246(uVar5,0x3c,0);
  iVar3 = FUN_1000_c246(uVar5,0x88f8,0);
  *param_3 = iVar3 * 4 + 0x7bc;
  lVar6 = FUN_1000_c23e(uVar5,0x88f8,0);
  if (0x2250 < lVar6) {
    *param_3 = *param_3 + 1;
    iVar3 = FUN_1000_c246(lVar6 + -0x2250,0x2238,0);
    *param_3 = *param_3 + iVar3;
    lVar6 = FUN_1000_c23e(lVar6 + -0x2250,0x2238,0);
  }
  if (((DAT_1db6_6a6a != 0) && (0xb11 < lVar6)) && (lVar6 < 0x1bc2)) {
    lVar6 = lVar6 + 1;
  }
  uVar2 = FUN_1000_c23e(lVar6,0x18,0);
  param_4[1] = uVar2;
  lVar7 = FUN_1000_c246(lVar6,0x18,0);
  lVar6 = lVar7 + 1;
  if ((*param_3 & 3) == 0) {
    if (lVar6 < 0x3d) {
      if (lVar6 == 0x3c) {
        *(undefined1 *)((int)param_3 + 3) = 2;
        *(undefined1 *)(param_3 + 1) = 0x1d;
        return;
      }
    }
    else {
      lVar6 = CONCAT22((int)((ulong)lVar6 >> 0x10) - (uint)((int)lVar6 == 0),(int)lVar7);
    }
  }
  *(undefined1 *)((int)param_3 + 3) = 0;
  for (; (int)*(char *)(*(char *)((int)param_3 + 3) + 0x6b6a) < lVar6; lVar6 = lVar6 - (int)cVar1) {
    cVar1 = *(char *)(*(char *)((int)param_3 + 3) + 0x6b6a);
    *(char *)((int)param_3 + 3) = *(char *)((int)param_3 + 3) + '\x01';
  }
  *(char *)((int)param_3 + 3) = *(char *)((int)param_3 + 3) + '\x01';
  param_1._0_1_ = (undefined1)lVar6;
  *(undefined1 *)(param_3 + 1) = (undefined1)param_1;
  return;
}



// ===== FUN_1000_caab @ 1000:caab (size=41) =====

void FUN_1000_caab(undefined2 param_1)

{
  byte bVar1;
  undefined1 *unaff_DI;
  undefined2 unaff_ES;
  
  bVar1 = (byte)((uint)param_1 >> 8);
  *unaff_DI = *(undefined1 *)ZEXT24((char *)s_0123456789ABCDEF_1db6_6b7d + (bVar1 >> 4));
  unaff_DI[1] = *(undefined1 *)ZEXT24((char *)s_0123456789ABCDEF_1db6_6b7d + (bVar1 & 0xf));
  unaff_DI[2] = *(undefined1 *)
                 ZEXT24((char *)s_0123456789ABCDEF_1db6_6b7d + (byte)((byte)param_1 >> 4));
  unaff_DI[3] = *(undefined1 *)ZEXT24((char *)s_0123456789ABCDEF_1db6_6b7d + ((byte)param_1 & 0xf));
  return;
}



// ===== FUN_1000_cad4 @ 1000:cad4 (size=1090) =====

/* WARNING: Switch with 1 destination removed at 0x0001cf43 */

undefined2 FUN_1000_cad4(uint *param_1,char *param_2,undefined2 param_3,code *param_4)

{
  uint *puVar1;
  char *pcVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  char cVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  uint uVar11;
  uint uVar12;
  uint in_CX;
  byte bVar15;
  uint uVar13;
  int iVar14;
  uint in_DX;
  undefined1 uVar16;
  uint in_BX;
  uint uVar17;
  char *pcVar18;
  char *pcVar19;
  char *pcVar20;
  uint *puVar21;
  int unaff_ES;
  int unaff_SS;
  bool bVar22;
  undefined2 uVar23;
  int iVar24;
  undefined1 local_95;
  uint local_94;
  uint local_92;
  char local_90;
  char local_8f;
  uint local_8e;
  char local_8a;
  undefined2 local_89;
  int local_5a;
  char local_57;
  char local_56 [80];
  
  local_5a = 0;
  local_57 = 'P';
  pcVar19 = local_56;
  local_8e = in_DX;
  local_94 = in_BX;
LAB_1000_caef:
LAB_1000_caf3:
  pcVar20 = param_2;
  do {
    cVar7 = local_57;
    pcVar18 = pcVar20 + 1;
    cVar10 = *pcVar20;
    if (cVar10 == '\0') goto LAB_1000_cf12;
    param_2 = pcVar18;
    if (cVar10 == '%') {
      param_2 = pcVar20 + 2;
      cVar10 = *pcVar18;
      if (cVar10 != '%') break;
    }
    *pcVar19 = cVar10;
    pcVar19 = pcVar19 + 1;
    local_57 = local_57 + -1;
    pcVar20 = param_2;
    if (local_57 == '\0' || cVar7 < '\x01') {
      uVar23 = 0xcb0a;
      unaff_SS = unaff_ES;
      goto LAB_1000_cf45;
    }
  } while( true );
  in_CX = 0;
  local_8e = 0;
  local_90 = '\0';
  bVar6 = false;
  bVar4 = false;
  bVar3 = false;
  bVar22 = false;
  local_8f = '\0';
  local_94 = 0xffff;
  local_92 = 0xffff;
  do {
    bVar5 = false;
    uVar11 = (uint)cVar10;
    uVar17 = CONCAT11(cVar10 >> 7,cVar10 - 0x20U);
    if (0x5f < (byte)(cVar10 - 0x20U)) goto switchD_1000_cb5a_caseD_12;
    uVar13 = CONCAT11(cVar10 >> 7,((char *)s_0123456789ABCDEF_1db6_6b7d + 0x10)[uVar17]);
    uVar17 = uVar13;
    if (0x16 < uVar13) goto switchD_1000_cb5a_caseD_12;
    uVar17 = uVar13 * 2;
    bVar15 = (byte)(in_CX >> 8);
    uVar16 = (undefined1)uVar17;
    uVar8 = local_94;
    uVar9 = local_92;
    switch(uVar13) {
    case 0:
      if (bVar15 == 0) {
        if (local_8f != '+') {
          local_8f = cVar10;
        }
        break;
      }
    default:
switchD_1000_cb5a_caseD_12:
      cVar10 = '%';
      local_94 = uVar17;
      unaff_SS = unaff_ES;
      goto LAB_1000_cf07;
    case 1:
      if (bVar15 == 0) {
        local_90 = '\x01';
        break;
      }
      goto switchD_1000_cb5a_caseD_12;
    case 2:
      puVar1 = param_1;
      param_1 = param_1 + 1;
      if (bVar15 < 2) {
        in_CX = 0x300;
        uVar8 = *puVar1;
      }
      else {
        if (bVar15 != 4) goto switchD_1000_cb5a_caseD_12;
        in_CX = 0x500;
        uVar9 = *puVar1;
      }
      break;
    case 3:
      if (bVar15 == 0) {
        bVar22 = true;
        break;
      }
      goto switchD_1000_cb5a_caseD_12;
    case 4:
      if (bVar15 < 4) {
        in_CX = 0x400;
        break;
      }
      goto switchD_1000_cb5a_caseD_12;
    case 5:
switchD_1000_cb5a_caseD_5:
      uVar12 = (uint)(char)(cVar10 + -0x30);
      if (bVar15 < 3) {
        in_CX = 0x200;
        LOCK();
        UNLOCK();
        uVar8 = uVar12;
        if (-1 < (int)local_94) {
          uVar8 = uVar12 + local_94 * 10;
        }
      }
      else {
        uVar11 = uVar13;
        if (bVar15 != 4) goto switchD_1000_cb5a_caseD_12;
        LOCK();
        UNLOCK();
        uVar9 = uVar12;
        if (-1 < (int)local_92) {
          uVar9 = uVar12 + local_92 * 10;
        }
      }
      break;
    case 6:
      bVar3 = true;
      in_CX = 0x500;
      break;
    case 7:
      bVar3 = false;
      in_CX = 0x500;
      break;
    case 8:
      if (bVar15 != 0) goto switchD_1000_cb5a_caseD_5;
      if (!bVar22) {
        bVar6 = true;
        in_CX = 0x100;
      }
      break;
    case 9:
      uVar23 = CONCAT11(10,uVar16);
      local_95 = 1;
      uVar11 = *param_1;
      uVar17 = (int)uVar11 >> 0xf;
      goto LAB_1000_cc91;
    case 10:
      uVar23 = CONCAT11(8,uVar16);
      goto LAB_1000_cc69;
    case 0xb:
      uVar23 = CONCAT11(10,uVar16);
      goto LAB_1000_cc6e;
    case 0xc:
      uVar23 = CONCAT11(0x10,cVar10 + -0x17);
LAB_1000_cc69:
      local_8f = '\0';
LAB_1000_cc6e:
      local_95 = 0;
      uVar11 = *param_1;
      uVar17 = 0;
LAB_1000_cc91:
      if (bVar3) {
        uVar17 = param_1[1];
      }
      pcVar20 = (char *)&local_89;
      FUN_1000_c2c5(uVar23,local_95,(char)((uint)uVar23 >> 8),pcVar20,uVar11,uVar17);
      if ((int)local_92 < 1) goto LAB_1000_cdb6;
      goto LAB_1000_cdc5;
    case 0xd:
      pcVar20 = &local_8a;
      if (bVar4) {
        FUN_1000_caab(param_1[1],*param_1);
        pcVar20 = (char *)&local_89;
        local_8a = ':';
      }
      FUN_1000_caab();
      *pcVar20 = '\0';
      pcVar20 = &local_8a;
      goto LAB_1000_cdb6;
    case 0xe:
      if ((int)local_92 < 0) {
        local_92 = 6;
      }
      thunk_FUN_1000_c0b3(local_90,uVar11,&local_89,local_92,param_1);
      pcVar20 = (char *)&local_89;
LAB_1000_cdb6:
      if ((!bVar6) || ((int)local_94 < 1)) {
        if ((local_8f != '\0') && (*pcVar20 != '-')) {
          pcVar20 = pcVar20 + -1;
          *pcVar20 = local_8f;
        }
        iVar24 = -0x320e;
      }
      else {
LAB_1000_cdc5:
        iVar24 = -0x3238;
      }
LAB_1000_cf25:
      iVar14 = -1;
      goto code_r0x0001cf2b;
    case 0xf:
      goto switchD_1000_cb5a_caseD_f;
    case 0x10:
      if (bVar4) {
        unaff_SS = (int)((ulong)*(char **)param_1 >> 0x10);
        pcVar20 = (char *)*(char **)param_1;
        bVar22 = unaff_SS == 0 && pcVar20 == (char *)0x0;
      }
      else {
        pcVar20 = (char *)*param_1;
        unaff_SS = 0x1db6;
        bVar22 = pcVar20 == (char *)0x0;
      }
      if (bVar22) {
        unaff_SS = 0x1db6;
        pcVar20 = (char *)&DAT_1db6_6b76;
      }
      iVar24 = -0x328c;
      goto LAB_1000_cf25;
    case 0x11:
      if (bVar4) {
        unaff_ES = (int)((ulong)*(uint **)param_1 >> 0x10);
        puVar21 = (uint *)*(uint **)param_1;
        param_1 = param_1 + 2;
      }
      else {
        puVar21 = (uint *)*param_1;
        param_1 = param_1 + 1;
        unaff_ES = 0x1db6;
      }
      *puVar21 = (uint)(byte)(0x50 - local_57);
      local_8e = uVar11;
      local_94 = uVar17;
      goto LAB_1000_caef;
    case 0x15:
      bVar4 = false;
      in_CX = 0x500;
      break;
    case 0x16:
      bVar4 = true;
      in_CX = 0x500;
    }
    local_92 = uVar9;
    local_94 = uVar8;
    pcVar2 = param_2;
    param_2 = param_2 + 1;
    cVar10 = *pcVar2;
  } while( true );
switchD_1000_cb5a_caseD_f:
  puVar1 = param_1;
  param_1 = param_1 + 1;
  pcVar18 = (char *)&local_89;
  local_89 = *puVar1 & 0xff;
  uVar17 = local_89;
  if (local_90 == '\x05') {
    if (cVar10 == 'o') {
      local_8e = 1;
    }
    else if ((cVar10 == 'x') || (cVar10 == 'X')) {
      bVar5 = true;
      local_94 = local_94 - 2;
      local_8e = 0;
    }
  }
  uVar13 = local_8e + 1;
  in_CX = uVar13;
  local_89 = uVar17;
  if ((!bVar22) && ((int)uVar13 < (int)local_94)) {
    cVar10 = ' ';
    uVar23 = 0xce52;
    goto LAB_1000_cf37;
  }
  if (bVar5) {
    uVar23 = 0xce66;
    cVar10 = '0';
    goto LAB_1000_cf37;
  }
  uVar11 = local_8e;
  if (local_8e != 0) {
    uVar13 = uVar13 - local_8e;
    local_94 = local_94 - local_8e;
    local_89._0_1_ = (char)*puVar1;
    if ((((char)local_89 == '-') || ((char)local_89 == ' ')) || ((char)local_89 == '+')) {
      pcVar18 = (char *)((int)&local_89 + 1);
      uVar23 = 0xce93;
      in_CX = uVar13;
      cVar10 = (char)local_89;
      goto LAB_1000_cf37;
    }
    if (local_8e != 0) {
      cVar10 = '0';
      uVar23 = 0xcea1;
      in_CX = local_8e;
      uVar11 = uVar13;
      goto LAB_1000_cf37;
    }
  }
  local_94 = local_94 - uVar13;
  cVar10 = local_57;
  for (in_CX = uVar13; in_CX != 0; in_CX = in_CX - 1) {
    pcVar2 = pcVar18;
    pcVar18 = pcVar18 + 1;
    *pcVar19 = *pcVar2;
    pcVar19 = pcVar19 + 1;
    local_57 = cVar10 + -1;
    if ((char)(cVar10 + -1) == '\0' || cVar10 < '\x01') {
      uVar23 = 0xceb9;
      goto LAB_1000_cf45;
    }
    cVar10 = local_57;
  }
  unaff_ES = unaff_SS;
  local_57 = cVar10;
  if (0 < (int)local_94) {
    cVar10 = ' ';
    uVar23 = 0xcec9;
    in_CX = local_94;
    goto LAB_1000_cf37;
  }
  goto LAB_1000_caf3;
  while( true ) {
    iVar14 = iVar14 + -1;
    pcVar2 = pcVar20;
    pcVar20 = pcVar20 + 1;
    if (*pcVar2 == '\0') break;
code_r0x0001cf2b:
    if (iVar14 == 0) break;
  }
                    /* WARNING: Could not recover jumptable at 0x0001cf35. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar23 = (*(code *)(iVar24 + 3))(pcVar19,cVar10);
  return uVar23;
  while( true ) {
    pcVar2 = pcVar18;
    pcVar18 = pcVar18 + 1;
    cVar10 = *pcVar2;
    unaff_ES = unaff_SS;
    if (cVar10 == '\0') break;
LAB_1000_cf07:
    uVar23 = 0xcf0a;
LAB_1000_cf37:
    cVar7 = local_57;
    *pcVar19 = cVar10;
    pcVar19 = pcVar19 + 1;
    local_57 = local_57 + -1;
    local_8e = uVar11;
    if (local_57 == '\0' || cVar7 < '\x01') goto LAB_1000_cf45;
  }
LAB_1000_cf12:
  unaff_SS = unaff_ES;
  if ('O' < local_57) {
    return 0;
  }
  uVar23 = 0xcf1b;
LAB_1000_cf45:
  (*param_4)(param_3,(int)pcVar19 - (int)local_56,local_56,unaff_SS,local_8e,in_CX,local_94,uVar23);
  local_57 = 0x50;
  local_5a = local_5a + ((int)pcVar19 - (int)local_56);
                    /* WARNING: Could not recover jumptable at 0x0001cf6b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar23 = (*(code *)(in_CX + 3))();
  return uVar23;
}



// ===== clrscr @ 1000:cf75 (size=150) =====

void __cdecl16near clrscr(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = ((undefined1 *)&DAT_1db6_6cfc)[DAT_1db6_6cfb];
  uVar2 = ((undefined1 *)&DAT_1db6_6cfe)[DAT_1db6_6cfb];
  FUN_1000_d33c(0,((undefined1 *)&DAT_1db6_6d02)[DAT_1db6_6cfb],
                ((undefined1 *)&DAT_1db6_6d00)[DAT_1db6_6cfb],uVar2,uVar1,6);
  ((undefined1 *)&DAT_1db6_6d06)[DAT_1db6_6cfb] = uVar1;
  ((undefined1 *)&DAT_1db6_6d08)[DAT_1db6_6cfb] = uVar2;
  FUN_1000_d624();
  return;
}



// ===== gotoxy @ 1000:d00b (size=177) =====

void __cdecl16near gotoxy(char param_1,char param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = param_2 + -1 + ((undefined1 *)&DAT_1db6_6cfe)[DAT_1db6_6cfb];
  bVar2 = param_1 + -1 + ((undefined1 *)&DAT_1db6_6cfc)[DAT_1db6_6cfb];
  if (((((byte)((undefined1 *)&DAT_1db6_6cfe)[DAT_1db6_6cfb] <= bVar1) &&
       (bVar1 <= (byte)((undefined1 *)&DAT_1db6_6d02)[DAT_1db6_6cfb])) &&
      ((byte)((undefined1 *)&DAT_1db6_6cfc)[DAT_1db6_6cfb] <= bVar2)) &&
     (bVar2 <= (byte)((undefined1 *)&DAT_1db6_6d00)[DAT_1db6_6cfb])) {
    ((undefined1 *)&DAT_1db6_6d06)[DAT_1db6_6cfb] = bVar2;
    ((undefined1 *)&DAT_1db6_6d08)[DAT_1db6_6cfb] = bVar1;
    FUN_1000_d624();
  }
  return;
}



// ===== FUN_1000_d13e @ 1000:d13e (size=107) =====

undefined2 __cdecl16near FUN_1000_d13e(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = ((param_3 - param_1) + 1) * (uint)DAT_1db6_6cf7;
  for (; param_2 <= param_4; param_2 = param_2 + 1) {
    uVar2 = FUN_1000_dad1(param_2,param_1);
    FUN_1000_d28f(iVar1,param_5,0x1db6,uVar2);
    param_5 = param_5 + iVar1 * 2;
    FUN_1000_d28f(iVar1,param_5,0x1db6,(int)uVar2 + 0x2000,(int)((ulong)uVar2 >> 0x10));
    param_5 = param_5 + iVar1 * 2;
  }
  return 1;
}



// ===== FUN_1000_d1a9 @ 1000:d1a9 (size=211) =====

undefined2 __cdecl16near
FUN_1000_d1a9(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  ulong uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int local_16;
  int local_14;
  int local_12;
  
  iVar2 = FUN_1000_d2a8(param_4,param_3,param_2,param_1);
  if ((iVar2 == 0) ||
     (iVar2 = FUN_1000_d2a8((param_4 - param_2) + param_6,(param_3 - param_1) + param_5,param_6,
                            param_5), iVar2 == 0)) {
    return 0;
  }
  local_16 = param_2;
  local_14 = param_4;
  local_12 = 1;
  if (param_2 < param_6) {
    local_16 = param_4;
    local_14 = param_2;
    local_12 = -1;
  }
  iVar2 = ((param_3 - param_1) + 1) * (uint)DAT_1db6_6cf7;
  for (; local_14 + local_12 != local_16; local_16 = local_16 + local_12) {
    uVar4 = FUN_1000_dad1((local_16 - param_2) + param_6,param_5);
    uVar1 = (ulong)uVar4 >> 0x10;
    iVar3 = (int)uVar4;
    uVar5 = FUN_1000_dad1(local_16,param_1);
    FUN_1000_d28f(iVar2,uVar5,uVar4);
    FUN_1000_d28f(iVar2,(int)uVar5 + 0x2000,(int)((ulong)uVar5 >> 0x10),iVar3 + 0x2000,(int)uVar1);
  }
  return 1;
}



// ===== FUN_1000_d27c @ 1000:d27c (size=19) =====

void __cdecl16near FUN_1000_d27c(undefined1 param_1)

{
  FUN_1000_d81c(0,1,&param_1);
  return;
}



// ===== FUN_1000_d28f @ 1000:d28f (size=25) =====

void FUN_1000_d28f(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                  undefined2 param_5)

{
  FUN_1000_daf5(param_1,param_2,param_3,param_4,param_5);
  return;
}



// ===== FUN_1000_d2a8 @ 1000:d2a8 (size=72) =====

undefined2 FUN_1000_d2a8(uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined2 uVar1;
  
  if ((((DAT_1db6_6cf9 < param_4) || (DAT_1db6_6cf9 < param_2)) || ((int)param_2 < (int)param_4)) ||
     (((DAT_1db6_6cf8 < param_3 || (DAT_1db6_6cf8 < param_1)) || ((int)param_1 < (int)param_3)))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



// ===== FUN_1000_d2f0 @ 1000:d2f0 (size=76) =====

void FUN_1000_d2f0(int param_1,int param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = ((param_1 - param_2) + 1) * (uint)DAT_1db6_6cf7;
  for (iVar3 = 0; iVar3 < iVar1; iVar3 = iVar3 + 1) {
    *param_3 = 0x20;
    param_3 = param_3 + 1;
  }
  uVar2 = (uint)DAT_1db6_6cfa;
  for (iVar3 = 0; iVar3 < iVar1; iVar3 = iVar3 + 1) {
    *param_3 = uVar2;
    param_3 = param_3 + 1;
  }
  return;
}



// ===== FUN_1000_d33c @ 1000:d33c (size=363) =====

void FUN_1000_d33c(byte param_1,char param_2,char param_3,char param_4,char param_5,char param_6)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined1 local_144 [320];
  
  param_5 = param_5 + '\x01';
  bVar1 = param_4 + 1;
  param_3 = param_3 + '\x01';
  bVar2 = param_2 + 1;
  if (param_1 == 0) {
    FUN_1000_d2f0(param_3,param_5,local_144);
    for (uVar4 = (uint)bVar1; (int)uVar4 <= (int)(uint)bVar2; uVar4 = uVar4 + 1) {
      FUN_1000_d13e(param_5,uVar4,param_3,uVar4,local_144);
    }
  }
  else if (param_6 == '\x06') {
    FUN_1000_d1a9(param_5,(uint)bVar1 + (uint)param_1,param_3,bVar2,param_5,bVar1);
    FUN_1000_d2f0(param_3,param_5,local_144);
    iVar3 = (uint)bVar2 - (uint)param_1;
    while (iVar3 = iVar3 + 1, iVar3 <= (int)(uint)bVar2) {
      FUN_1000_d13e(param_5,iVar3,param_3,iVar3,local_144);
    }
  }
  else {
    FUN_1000_d1a9(param_5,bVar1,param_3,(uint)bVar2 - (uint)param_1,param_5,
                  (uint)bVar1 + (uint)param_1);
    FUN_1000_d2f0(param_3,param_5,local_144);
    iVar3 = (uint)bVar1 + (uint)param_1;
    while (iVar3 = iVar3 + -1, (int)(uint)bVar1 <= iVar3) {
      FUN_1000_d13e(param_5,iVar3,param_3,iVar3,local_144);
    }
  }
  return;
}



// ===== FUN_1000_d4a7 @ 1000:d4a7 (size=25) =====

undefined2 __cdecl16near FUN_1000_d4a7(void)

{
  return CONCAT11(((undefined1 *)&DAT_1db6_6d08)[DAT_1db6_6cfb],
                  ((undefined1 *)&DAT_1db6_6d06)[DAT_1db6_6cfb]);
}



// ===== getch @ 1000:d4f3 (size=16) =====

void __cdecl16near getch(void)

{
  code *pcVar1;
  char cVar2;
  
  cVar2 = DAT_1db6_6cf0;
  LOCK();
  DAT_1db6_6cf0 = 0;
  UNLOCK();
  if (cVar2 == '\0') {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
  }
  return;
}



// ===== FUN_1000_d512 @ 1000:d512 (size=25) =====

uint __cdecl16near FUN_1000_d512(byte param_1)

{
  uint uVar1;
  
  if (DAT_1db6_6cf0 == 0) {
    DAT_1db6_6cf0 = param_1;
    uVar1 = (uint)param_1;
  }
  else {
    uVar1 = 0xffff;
  }
  return uVar1;
}



// ===== FUN_1000_d52b @ 1000:d52b (size=19) =====

undefined2 __cdecl16near FUN_1000_d52b(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = DAT_1db6_6cf2;
  DAT_1db6_6cf2 = param_1;
  return uVar1;
}



// ===== FUN_1000_d53f @ 1000:d53f (size=61) =====

void __cdecl16near FUN_1000_d53f(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 != 0) {
    out(0x37,6);
    for (uVar2 = 0; uVar2 < param_1; uVar2 = uVar2 + 1) {
      if (DAT_1db6_6cf2 != 0) {
        out(0x37,6);
        iVar1 = DAT_1db6_6cf2;
        do {
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      if (DAT_1db6_6cf2 != 0) {
        out(0x37,7);
        iVar1 = DAT_1db6_6cf2;
        do {
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
    }
    out(0x37,7);
  }
  return;
}



// ===== FUN_1000_d57c @ 1000:d57c (size=158) =====

uint __cdecl16near FUN_1000_d57c(undefined1 *param_1)

{
  int iVar1;
  uint uVar2;
  byte *pbVar3;
  byte local_5;
  
  iVar1 = *(int *)(param_1 + 2);
  if ((iVar1 < 1) || (6 < iVar1)) {
LAB_1000_d60b:
    param_1[1] = 0xff;
    uVar2 = 0xffff;
  }
  else {
    switch(*param_1) {
    case 1:
      local_5 = *(byte *)((iVar1 + -1) * 4 + 2);
      param_1[4] = local_5;
      break;
    case 2:
      local_5 = param_1[4];
      pbVar3 = (byte *)((iVar1 + -1) * 4 + 2);
      out(0x68,0xd);
      *pbVar3 = local_5;
      out(0x68,0xc);
      if (*pbVar3 != local_5) goto LAB_1000_d60b;
    }
    param_1[1] = 0;
    uVar2 = (uint)local_5;
  }
  return uVar2;
}



// ===== FUN_1000_d624 @ 1000:d624 (size=3) =====

void __cdecl16near FUN_1000_d624(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x18);
  (*pcVar1)();
  return;
}



// ===== FUN_1000_d627 @ 1000:d627 (size=135) =====

void __cdecl16near FUN_1000_d627(void)

{
  byte extraout_AH;
  uint uVar1;
  int iVar2;
  undefined1 local_a [2];
  undefined2 local_8;
  
  DAT_1db6_6cfb = 0;
  FUN_1000_d624();
  FUN_1000_d6ae((uint)extraout_AH << 8);
  local_a[0] = 1;
  local_8 = 3;
  uVar1 = FUN_1000_d57c(local_a);
  if ((uVar1 & 0x40) == 0) {
    DAT_1db6_6cfa = 0xe1;
  }
  else {
    DAT_1db6_6cfa = 0x81;
  }
  DAT_1db6_6d0e = 0xa000;
  DAT_1db6_6d0c = 0;
  DAT_1db6_6cf6 = 0x50;
  DAT_1db6_6d04 = DAT_1db6_6cfa;
  DAT_1db6_6d05 = DAT_1db6_6cfa;
  for (iVar2 = 0; iVar2 < 0x19; iVar2 = iVar2 + 1) {
    ((undefined2 *)&DAT_1db6_6d10)[iVar2] = (uint)DAT_1db6_6cf6 * iVar2 * 2;
  }
  DAT_1db6_6d0b = 1;
  DAT_1db6_6d0a = 1;
  FUN_1000_d624();
  FUN_1000_d624();
  return;
}



// ===== FUN_1000_d6ae @ 1000:d6ae (size=254) =====

void __cdecl16near FUN_1000_d6ae(byte param_1)

{
  int iVar1;
  byte local_5;
  
  DAT_1db6_6cf5 = DAT_1db6_6cf4;
  if (7 < param_1) {
    param_1 = 0;
  }
  DAT_1db6_6cf4 = param_1;
  local_5 = FUN_1000_d624();
  local_5 = local_5 & 7;
  if (local_5 != DAT_1db6_6cf4) {
    FUN_1000_d624();
    local_5 = FUN_1000_d624();
    local_5 = local_5 & 7;
    DAT_1db6_6cf4 = local_5;
    FUN_1000_d624();
    FUN_1000_d624();
  }
  if ((local_5 & 2) == 0) {
    DAT_1db6_6cf7 = '\x01';
  }
  else {
    DAT_1db6_6cf7 = '\x02';
  }
  if ((local_5 & 2) == 0) {
    DAT_1db6_6cf9 = 'P';
  }
  else {
    DAT_1db6_6cf9 = '(';
  }
  if ((local_5 & 1) == 0) {
    DAT_1db6_6cf8 = '\x19';
  }
  else {
    DAT_1db6_6cf8 = '\x14';
  }
  DAT_1db6_6cfe = 0;
  DAT_1db6_6cfc = 0;
  DAT_1db6_6cff = 0;
  DAT_1db6_6cfd = 0;
  DAT_1db6_6d08 = 0;
  DAT_1db6_6d06 = 0;
  DAT_1db6_6d09 = 0;
  DAT_1db6_6d07 = 0;
  DAT_1db6_6d00 = DAT_1db6_6cf9 + -1;
  DAT_1db6_6d01 = DAT_1db6_6cf9 + -1;
  DAT_1db6_6d02 = DAT_1db6_6cf8 + -1;
  DAT_1db6_6d03 = DAT_1db6_6cf8 + -1;
  for (iVar1 = 0; iVar1 < 0x50; iVar1 = iVar1 + 1) {
    ((undefined1 *)&DAT_1db6_6d42)[iVar1] = DAT_1db6_6cf7 * (char)iVar1 * '\x02';
  }
  return;
}



// ===== FUN_1000_d7ad @ 1000:d7ad (size=111) =====

undefined2 __cdecl16near FUN_1000_d7ad(byte param_1,byte param_2)

{
  char cVar1;
  
  if ((param_1 < 0xa0) && (0x9e < param_2)) {
    param_1 = param_1 * '\x02' + 0x20;
  }
  else if ((param_1 < 0xa0) && (param_2 < 0x9f)) {
    param_1 = param_1 * '\x02' + 0x1f;
  }
  else if ((param_1 < 0xe0) || (param_2 < 0x9f)) {
    if ((0xdf < param_1) && (param_2 < 0x9f)) {
      param_1 = param_1 * '\x02' + 0x9f;
    }
  }
  else {
    param_1 = param_1 * '\x02' + 0xa0;
  }
  if ((param_1 & 1) == 0) {
    cVar1 = param_2 + 0x82;
  }
  else if (param_2 < 0x7f) {
    cVar1 = param_2 - 0x1f;
  }
  else {
    cVar1 = param_2 - 0x20;
  }
  return CONCAT11(cVar1,param_1 - 0x20);
}



// ===== FUN_1000_d81c @ 1000:d81c (size=643) =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_1000_d81c(undefined2 param_1,int param_2,byte *param_3)

{
  int iVar1;
  byte *pbVar2;
  undefined1 uVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined2 uVar10;
  uint uVar11;
  undefined1 uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  undefined4 uVar16;
  undefined1 local_11 [11];
  
  uVar5 = (uint)(byte)((undefined1 *)&DAT_1db6_6cfc)[DAT_1db6_6cfb];
  uVar6 = (uint)(byte)((undefined1 *)&DAT_1db6_6cfe)[DAT_1db6_6cfb];
  uVar7 = (uint)(byte)((undefined1 *)&DAT_1db6_6d00)[DAT_1db6_6cfb];
  uVar8 = (uint)(byte)((undefined1 *)&DAT_1db6_6d02)[DAT_1db6_6cfb];
  uVar3 = ((undefined1 *)&DAT_1db6_6d04)[DAT_1db6_6cfb];
  bVar4 = FUN_1000_d4a7(uVar5,uVar6);
  uVar9 = FUN_1000_d4a7();
  local_11._0_3_ = local_11._0_3_ & 0xffff00;
  uVar13 = (uint)bVar4;
  uVar9 = uVar9 >> 8;
LAB_1000_d88b:
  do {
    uVar15 = uVar9;
    iVar1 = param_2 + -1;
    if (param_2 == 0) {
      ((undefined1 *)&DAT_1db6_6d06)[DAT_1db6_6cfb] = (char)uVar13;
      ((undefined1 *)&DAT_1db6_6d08)[DAT_1db6_6cfb] = (char)uVar15;
      FUN_1000_d624();
      return local_11[0];
    }
    pbVar2 = param_3 + 1;
    bVar4 = *param_3;
    uVar10 = local_11._1_2_;
    local_11[0] = bVar4;
    uVar14 = uVar13;
    param_2 = iVar1;
    param_3 = pbVar2;
    switch(bVar4) {
    case 0:
      return 0;
    default:
      if (DAT_1db6_6d94 == '\0') {
        if (((*(byte *)(bVar4 + 0x6bef) & 4) != 0) && ((DAT_1db6_6cf4 & 4) == 0)) {
          _DAT_1db6_6d94 = CONCAT11(DAT_1db6_6d94_1,bVar4);
          uVar9 = uVar15;
          goto LAB_1000_d88b;
        }
        uVar16 = FUN_1000_dad1(uVar15 + 1,uVar13 + 1);
        FUN_1000_db21(uVar3,bVar4,uVar16);
        uVar14 = uVar13 + 1;
      }
      else {
        if ((*(byte *)(bVar4 + 0x6bef) & 8) == 0) {
          _DAT_1db6_6d94 = CONCAT11(DAT_1db6_6d94_1,0x81);
          local_11[0] = 0x40;
          local_11._0_3_ = CONCAT21(uVar10,local_11[0]);
        }
        uVar11 = FUN_1000_d7ad(_DAT_1db6_6d94,local_11._0_2_);
        local_11._1_2_ = uVar11;
        bVar4 = (byte)uVar11;
        uVar9 = uVar15;
        if (((int)uVar7 <= (int)uVar13) &&
           ((((bVar4 < 9 || (0xb < bVar4)) || ((int)uVar7 < (int)uVar13)) &&
            (uVar13 = uVar5, uVar9 = uVar15 + 1, (int)uVar8 < (int)(uVar15 + 1))))) {
          uVar12 = (undefined1)(uVar15 + 1 >> 8);
          FUN_1000_d33c(CONCAT11(uVar12,1),uVar8,uVar7,uVar6,uVar5,CONCAT11(uVar12,6));
          uVar9 = uVar15;
        }
        uVar16 = FUN_1000_dad1(uVar9 + 1,uVar13 + 1);
        FUN_1000_db21(uVar3,uVar11,uVar16);
        uVar14 = uVar13 + 1;
        if ((bVar4 < 9) || (0xb < bVar4)) {
          FUN_1000_db21(uVar3,uVar11 | 0x8000,(int)uVar16 + (uint)DAT_1db6_6d43,
                        (int)((ulong)uVar16 >> 0x10));
          uVar14 = uVar13 + 2;
        }
        _DAT_1db6_6d94 = _DAT_1db6_6d94 & 0xff00;
        uVar15 = uVar9;
      }
      break;
    case 7:
      uVar10 = FUN_1000_d52b(0);
      FUN_1000_d53f(5000);
      FUN_1000_d52b(uVar10);
      break;
    case 8:
      if (((int)uVar5 < (int)uVar13) && (uVar14 = uVar13 - 1, (int)uVar5 < (int)uVar14)) {
        uVar16 = FUN_1000_dad1(uVar15 + 1,uVar13);
        uVar10 = FUN_1000_db3f(uVar16);
        if (((char)((uint)uVar10 >> 8) != '\0') &&
           ((bVar4 = (byte)uVar10 & 0x7f, bVar4 < 9 || (0xb < bVar4)))) {
          uVar14 = uVar13 - 2;
        }
      }
      break;
    case 9:
      uVar14 = ((uVar13 - uVar5) + 8 & 0xfff8) + uVar5;
      break;
    case 10:
      uVar14 = uVar7 + 1;
      break;
    case 0xd:
      uVar14 = uVar5;
    }
    uVar13 = uVar14;
    uVar9 = uVar15;
    if (((int)uVar7 < (int)uVar14) && (uVar9 = uVar15 + 1, uVar13 = uVar5, (int)uVar8 < (int)uVar9))
    {
      uVar12 = (undefined1)(uVar9 >> 8);
      FUN_1000_d33c(CONCAT11(uVar12,1),uVar8,uVar7,uVar6,uVar5,CONCAT11(uVar12,6));
      uVar9 = uVar15;
    }
  } while( true );
}



// ===== cprintf @ 1000:dabb (size=22) =====

void __cdecl16near cprintf(undefined2 param_1,undefined1 param_2)

{
  FUN_1000_cad4(&param_2,param_1,0,0xd81c);
  return;
}



// ===== FUN_1000_dad1 @ 1000:dad1 (size=36) =====

undefined4 FUN_1000_dad1(int param_1,int param_2)

{
  return CONCAT22(DAT_1db6_6d0e,
                  ((undefined2 *)&DAT_1db6_6d10)[param_1 + -1] + DAT_1db6_6d0c +
                  (uint)*(byte *)(param_2 + 0x6d41));
}



// ===== FUN_1000_daf5 @ 1000:daf5 (size=44) =====

void FUN_1000_daf5(int param_1,undefined2 *param_2,undefined2 *param_3)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  byte bVar5;
  
  if (param_1 != 0) {
    puVar4 = (undefined2 *)param_3;
    puVar3 = (undefined2 *)param_2;
    bVar5 = 0;
    if (puVar3 < puVar4) {
      puVar3 = puVar3 + param_1 + -1;
      puVar4 = puVar4 + param_1 + -1;
      bVar5 = 1;
    }
    for (; param_1 != 0; param_1 = param_1 + -1) {
      puVar2 = puVar4;
      puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
      puVar1 = puVar3;
      puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
      *puVar2 = *puVar1;
    }
  }
  return;
}



// ===== FUN_1000_db21 @ 1000:db21 (size=30) =====

void FUN_1000_db21(undefined2 param_1,undefined2 param_2,undefined2 *param_3)

{
  *param_3 = param_2;
  ((undefined2 *)param_3)[0x1000] = param_1;
  return;
}



// ===== FUN_1000_db3f @ 1000:db3f (size=24) =====

undefined4 FUN_1000_db3f(undefined2 *param_1)

{
  return CONCAT22(((undefined2 *)param_1)[0x1000],*param_1);
}


