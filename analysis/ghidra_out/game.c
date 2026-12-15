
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


