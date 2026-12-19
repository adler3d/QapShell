struct t_cmd{
  struct t_putstr{string str;t_putstr(){}t_putstr(const string&str):str(str){}static const size_t type=0;};
  struct t_cutstr{t_cutstr(){}static const size_t type=1;};
  struct t_select_all{t_select_all(){}static const size_t type=2;};
  struct t_copysel{t_copysel(){}static const size_t type=3;};
  struct t_putbuf{string buffer;t_putbuf(){}t_putbuf(const string&buffer):buffer(buffer){}static const size_t type=4;};
  struct t_putchar{char c;bool shift;t_putchar(){}t_putchar(char c,bool shift):c(c),shift(shift){}static const size_t type=5;};
  struct t_delcmd{t_delcmd(){}static const size_t type=6;};
  struct t_mousemove{vec2d mpos;bool shift;bool click;t_mousemove(){}t_mousemove(const vec2d&mpos,bool shift,bool click):mpos(mpos),shift(shift),click(click){}static const size_t type=7;};
  struct t_goend{bool shif_or_mbleft;bool ctrl;t_goend(){}t_goend(bool shif_or_mbleft,bool ctrl):shif_or_mbleft(shif_or_mbleft),ctrl(ctrl){}static const size_t type=8;};
  struct t_gohome{bool shif_or_mbleft;bool ctrl;t_gohome(){}t_gohome(bool shif_or_mbleft,bool ctrl):shif_or_mbleft(shif_or_mbleft),ctrl(ctrl){}static const size_t type=9;};
  struct t_cmd_go_dir{int vx;int vy;bool ctrl;bool shif_or_mbleft;t_cmd_go_dir(){}t_cmd_go_dir(int vx,int vy,bool ctrl,bool shif_or_mbleft):vx(vx),vy(vy),ctrl(ctrl),shif_or_mbleft(shif_or_mbleft){}static const size_t type=10;};

  size_t type=0;
  t_putstr f0;
  t_cutstr f1;
  t_select_all f2;
  t_copysel f3;
  t_putbuf f4;
  t_putchar f5;
  t_delcmd f6;
  t_mousemove f7;
  t_goend f8;
  t_gohome f9;
  t_cmd_go_dir f10;

  t_backup backup;
};
void commit(const t_cmd::t_putstr&ref){t_cmd cmd;cmd.f0=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_cutstr&ref){t_cmd cmd;cmd.f1=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_select_all&ref){t_cmd cmd;cmd.f2=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_copysel&ref){t_cmd cmd;cmd.f3=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_putbuf&ref){t_cmd cmd;cmd.f4=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_putchar&ref){t_cmd cmd;cmd.f5=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_delcmd&ref){t_cmd cmd;cmd.f6=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_mousemove&ref){t_cmd cmd;cmd.f7=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_goend&ref){t_cmd cmd;cmd.f8=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_gohome&ref){t_cmd cmd;cmd.f9=ref;cmd.type=ref.type;commit(cmd);}
void commit(const t_cmd::t_cmd_go_dir&ref){t_cmd cmd;cmd.f10=ref;cmd.type=ref.type;commit(cmd);}

void exec(const t_cmd::t_putstr&ref){putstr(ref.str);}
void exec(const t_cmd::t_cutstr&ref){cutstr();}
void exec(const t_cmd::t_select_all&ref){select_all();}
void exec(const t_cmd::t_copysel&ref){copysel();}
void exec(const t_cmd::t_putbuf&ref){putbuf(ref.buffer);}
void exec(const t_cmd::t_putchar&ref){putchar(ref.c,ref.shift);}
void exec(const t_cmd::t_delcmd&ref){delcmd();}
void exec(const t_cmd::t_mousemove&ref){mousemove(ref.mpos,ref.shift,ref.click);}
void exec(const t_cmd::t_goend&ref){goend(ref.shif_or_mbleft,ref.ctrl);}
void exec(const t_cmd::t_gohome&ref){gohome(ref.shif_or_mbleft,ref.ctrl);}
void exec(const t_cmd::t_cmd_go_dir&ref){cmd_go_dir(ref.vx,ref.vy,ref.ctrl,ref.shif_or_mbleft);}

void cutstr(){string buffer;cutstr(buffer);}
void copysel(){string buffer;copysel(buffer);}
void goend(bool shif_or_mbleft,bool ctrl){real cam_pos_y;goend(shif_or_mbleft,ctrl,cam_pos_y);}
void gohome(bool shif_or_mbleft,bool ctrl){real cam_pos_y;gohome(shif_or_mbleft,ctrl,cam_pos_y);}

void exec(const t_cmd::t_cutstr&ref,string&buffer){cutstr(buffer);}
void exec(const t_cmd::t_copysel&ref,string&buffer){copysel(buffer);}
void exec(const t_cmd::t_goend&ref,real&cam_pos_y){goend(ref.shif_or_mbleft,ref.ctrl,cam_pos_y);}
void exec(const t_cmd::t_gohome&ref,real&cam_pos_y){gohome(ref.shif_or_mbleft,ref.ctrl,cam_pos_y);}

void commit(const t_cmd::t_cutstr&ref,string&buffer){t_cmd cmd;cmd.f1=ref;cmd.type=ref.type;commit_only(cmd);exec(ref,buffer);}
void commit(const t_cmd::t_copysel&ref,string&buffer){t_cmd cmd;cmd.f3=ref;cmd.type=ref.type;commit_only(cmd);exec(ref,buffer);}
void commit(const t_cmd::t_goend&ref,real&cam_pos_y){t_cmd cmd;cmd.f8=ref;cmd.type=ref.type;commit_only(cmd);exec(ref,cam_pos_y);}
void commit(const t_cmd::t_gohome&ref,real&cam_pos_y){t_cmd cmd;cmd.f9=ref;cmd.type=ref.type;commit_only(cmd);exec(ref,cam_pos_y);}

void exec(const t_cmd&ref){
  switch(ref.type){
    case 0:{exec(ref.f0);return;}
    case 1:{exec(ref.f1);return;}
    case 2:{exec(ref.f2);return;}
    case 3:{exec(ref.f3);return;}
    case 4:{exec(ref.f4);return;}
    case 5:{exec(ref.f5);return;}
    case 6:{exec(ref.f6);return;}
    case 7:{exec(ref.f7);return;}
    case 8:{exec(ref.f8);return;}
    case 9:{exec(ref.f9);return;}
    case 10:{exec(ref.f10);return;}
  }
  QapNoWay();
}

