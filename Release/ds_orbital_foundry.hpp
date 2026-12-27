{
  int g_ptr_addr(){return 1024*(64+7);}
  int g_mem_addr(){return 1024*(64+7)+8;}
  int g_arr_addr(){return 1024*(64+7)+16;}
  
  int alloc(int size){
    int g_addr=g_ptr_addr();
    int g_ptr=get_int(g_addr);
    if(!g_ptr){
      int ram_base=(1024*(64+8));
      g_ptr=ram_base;
    }
    set_int(g_addr,g_ptr+size);
    return g_ptr;
  }
  struct vec2i{
    int x;
    int y;
    int mag(){return hypot(x,y);}
  };
  vec2i vec2i(int x,int y){vec2i tmp;tmp.x=x;tmp.y=y;return tmp;};
  int add(int addr,int v){return set_int(addr,v);}
  int hypot(vec2i v){return hypot(v.x,v.y);}
  vec2i sub(vec2i a,vec2i b){return vec2i(a.x-b.x,a.y-b.y);}
  vec2i add(vec2i a,vec2i b){return vec2i(a.x+b.x,a.y+b.y);}
  vec2i mul(vec2i a,int k){return vec2i(a.x*k,a.y*k);}
  vec2i div(vec2i a,int k){return vec2i(a.x/k,a.y/k);}
  // -----=====
  int get_int(int addr){int out=0;__asm("mov(eax,param_addr);mov(var_out,ptr[eax]);");return out;}
  int set_int(int addr,int v){__asm("mov(eax,param_addr);mov(ptr[eax],param_v);");return addr+1;}
  int setebx(int value){__asm("mov(ebx,param_value);");return 0;}
  int hypot(int x,int y){int out=0;__asm("mov(eax,param_x);mov(ebx,param_y);hypot(eax,ebx);mov(var_out,eax);");return out;}
  int sqrt(int v){int out=0;__asm("sqrt(eax,param_v);mov(var_out,eax);");return out;}
  // -----=====
  int QapAssert(int cond){if(!cond){__asm("label(\"Run-time error!\");mov(err,-1);");};}
  int QapAssert(int A,int B){if(A!=B){__asm("label(\"Run-time error!\");mov(err,-1);");};}
  int min(int a,int b){if(a<b)return a;return b;}
  int max(int a,int b){if(a>b)return a;return b;}
  int clamp(int low,int top,int value){return min(max(low,value),top);}
  struct qap_vertex{
    int color;
    vec2i pos;
  };
  qap_vertex qap_vertex(int color,vec2i pos){qap_vertex tmp;tmp.color=color;tmp.pos=pos;return tmp;}
  struct vector_qap_vertex{
    int p;int n;int cap;
    int reserve(int c){p=alloc(3*c);n=0;cap=c;return 0;}
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int sys_add(vec2i ref){sys_add(ref.x);sys_add(ref.y);return p;}
    int add(int color,vec2i pos){QapAssert(n<cap);sys_add(color);sys_add(pos);n++;return p;}
    int add(qap_vertex ref){QapAssert(n<cap);sys_add(ref.color);sys_add(ref.pos);n++;return p;}
    vec2i get_vec2i(int addr){
      return vec2i(get_int(addr),get_int(addr+1));
    }
    qap_vertex get(int addr){
      return qap_vertex(get_int(addr),get_vec2i(addr+1));
    }
    qap_vertex at(int id){
      return get(p+(id-n)*3);
    }
    vector_int to_vector_int(){
      vector_int tmp;tmp.p=p;tmp.n=n*3;tmp.cap=cap*3;
      return tmp;
    }
    qap_vertex front(){QapAssert(n>0);return at(0);}
    qap_vertex back(){QapAssert(n>0);return at(n-1);}
    vector_qap_vertex clone(){
      vector_qap_vertex tmp;
      tmp.reserve(cap);
      for(int i=0;i<n;i++)tmp.add(at(i));
      return tmp;
    }
    int is_equal(vector_qap_vertex VA)
    {
      QapAssert(VA.n,n);
      for(int i=0;i<n;i++)
      {
        auto a=VA.at(i);
        auto b=at(i);
        QapAssert(a.color,b.color);
        QapAssert(a.pos.x,b.pos.x);
        QapAssert(a.pos.y,b.pos.y);
      }
    }
    int addr_at(int id){return p+(id-n)*3;}
    int add(vector_qap_vertex VA)
    {
      for(int i=0;i<VA.n;i++)add(VA.at(i));
    }
    int add_with_offset(vector_qap_vertex VA,vec2i offset)
    {
      for(int i=0;i<VA.n;i++){
        qap_vertex v=VA.at(i);
        v.pos=add(offset,v.pos);
        add(v);
      }
    }
    int add_with_color(vector_qap_vertex VA,int color,vec2i offset)
    {
      for(int i=0;i<VA.n;i++){
        qap_vertex v=VA.at(i);
        v.pos=add(offset,v.pos);
        v.color=color;
        add(v);
      }
    }
  };
  struct vector_int{
    int p;int n;int cap;
    int reserve(int c){p=alloc(1*c);n=0;cap=c;return 0;}
    int add(int ref){QapAssert(n<cap);p=set_int(p,ref);n++;return p;}
    int get(int addr){
      return get_int(addr);
    }
    int set_at(int id,int v){set_int(p+id-n,v);}
    int at(int id){
      return get(p+id-n);
    }
    int front(){QapAssert(n>0);return at(0);}
    int back(){QapAssert(n>0);return at(n-1);}
    int addr_at(int id){return p+(id-n)*1;}
    int push_idx3(int base,int a,int b,int c){
      add(base+c);add(base+b);add(base+a);
      return 0;
    }
    int push_idx3(int a,int b,int c){
      add(c);add(b);add(a);
      return 0;
    }
  };
  struct vector_vec2i{
    int p;int n;
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int add(vec2i ref){sys_add(ref.x);sys_add(ref.y);n++;return p;}
    vec2i get(int addr){
      return vec2i(get_int(addr),get_int(addr+1));
    }
    int addr_at(int id){return p+(id-n)*2;}
    vec2i at(int id){
      return get(p+(id-n)*2);
    }
  };
  struct qap_mesh{
    vector_qap_vertex VA;
    vector_int IA;
    int color;
    int AddTris(int a,int b,int c){IA.add(a);IA.add(b);IA.add(c);return 0;}
    int AddVertex(qap_vertex qv){VA.add(qv);return 0;}
    int AddVertex(int x,int y){VA.add(color,vec2i(x,y));return 0;}
    int AddVertex(vec2i pos){VA.add(color,pos);return 0;}
    int AddVertexAndRetVID(vec2i pos){VA.add(color,pos);return VA.n-1;}
    int add(qap_mesh geom)
    {
      QapAssert(0==geom.IA.n%3);
      for(int i=0;i<geom.IA.n;i++)IA.add(VA.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.n);
      VA.add(geom.VA);
      return 0;
    }
    int add_wo(qap_mesh geom,vec2i offset)
    {
      QapAssert(0==geom.IA.n%3);
      int vpos=VA.n;
      for(int i=0;i<geom.VA.n;i++){auto tmp=geom.VA.at(i);tmp.pos=add(tmp.pos,offset);VA.add(tmp);}
      for(int i=0;i<geom.IA.n;i++)IA.add(vpos+geom.IA.at(i));
      return 0;
    }
    int add_with_offset(qap_mesh geom,vec2i offset)
    {
      QapAssert(VA.n<1024*16*4);
      QapAssert(0==geom.IA.n%3);
      for(int i=0;i<geom.IA.n;i++)IA.add(VA.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.n);
      VA.add_with_offset(geom.VA,offset);
      return 0;
    }
    int add_with_color(qap_mesh geom,vec2i offset)
    {
      QapAssert(VA.n<1024*16*4);
      QapAssert(0==geom.IA.n%3);
      for(int i=0;i<geom.IA.n;i++)IA.add(VA.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.n);
      VA.add_with_color(geom.VA,color,offset);
      return 0;
    }
    int add_wc(qap_mesh geom,vec2i offset)
    {
      QapAssert(0==geom.IA.n%3);
      int vpos=VA.n;
      for(int i=0;i<geom.VA.n;i++){auto tmp=geom.VA.at(i);tmp.color=color;tmp.pos=add(tmp.pos,offset);VA.add(tmp);}
      for(int i=0;i<geom.IA.n;i++)IA.add(vpos+geom.IA.at(i));
      return 0;
    }
    qap_mesh GenGeomQuad(int w,int h){return GenGeomQuad(0,0,w,h);}
    qap_mesh GenGeomQuad(vec2i p,int w,int h){return GenGeomQuad(p.x,p.y,w,h);}
    qap_mesh GenGeomQuad(int x,int y,int w,int h)
    {
      auto geom=new_geom(1);geom.color=color;
      int hx=w/2;int hy=h/2;
      geom.AddVertex(x-hx,y-hy);
      geom.AddVertex(x+hx,y-hy);
      geom.AddVertex(x+hx,y+hy);
      geom.AddVertex(x-hx,y+hy); 
      geom.AddTris(1,0,3);
      geom.AddTris(3,2,1);
      return geom;
    }
    qap_mesh GenGeomLine(vec2i a,vec2i b,int hls){
      auto geom=new_geom(1);geom.color=color;
      auto ab=sub(b,a);
      auto n=set_mag(ort(ab),hls);
      auto d=add(ab,n);
      geom.AddVertex(add(a,mul(n,+1)));
      geom.AddVertex(add(a,mul(n,-1)));
      geom.AddVertex(add(b,mul(n,-1)));
      geom.AddVertex(add(b,mul(n,+1)));
      geom.AddTris(1,0,3);
      geom.AddTris(3,2,1);
      return geom;
    }
  };
  vec2i ort(vec2i v){return vec2i(v.y,-v.x);}
  vec2i set_mag(vec2i v,int mag){return div(mul(v,mag),v.mag());}
  qap_mesh new_geom(int n)
  {
    qap_mesh tmp;
    tmp.color=255<<24;
    tmp.VA.reserve(4*n);
    tmp.IA.reserve(6*n);
    return tmp;
  }
  struct t_quad{vec2i pos;vec2i size;};
  struct t_input{
    vec2i mpos;
    int zDelta;
    vector_int kb_down;
    vector_int kb_changed;
    vec2i acc_mpos;
    vec2i sm_wh;
    t_quad viewport;
    int kb_on_down(int id){return kb_down.at(id)&&kb_changed.at(id);}
    int kb_on_up(int id){return !kb_down.at(id)&&kb_changed.at(id);}
  };
  /*struct qap_geom3f{
    int version=52;
    QapColor ClearColor=0xffc8c8c8;
    TOurMatrics OurMatrics;
    vector_qap_vertex3f VA;
    vector_int IA;
    vector_qap_msg msgs;
    qap_mesh geom2i;
  };*/
  /*int fadd(int a,int b){
    int r;
    __asm("mov(eax,param_a);f_i2f(xmm0,eax);mov(ebx,param_b);f_i2f(xmm1,ebx);");
    __asm("f_add(xmm0,xmm0,xmm1);f_f2i(eax,xmm0);mov(var_r,eax);");
    return r;
  }*/
  int fconst_pi(){return 1078530011;}       // 3.14159265f
  int fconst_0(){return 0;}                 // 0.0f
  int fconst_1(){return 1065353216;}        // 1.0f
  int fconst_neg1(){return -1082130432;}     // -1.0f
  int fconst_half(){return 1056964608;}      // 0.5f
  int fconst_2(){return 1073741824;}         // 2.0f
  int fconst_180(){return 1127481344;}       // 180.0f
  int fconst_70(){return 1116471296;}        // 70.0f
  int fconst_64(){return 1115684864;}        // 64.0f
  int fconst_zn(){return 1015021568;}        // 1.0f / 64.0f
  int fconst_neg5(){return -1069547520;}     // -5.0f

  int fconst_neg2(){return -1073741824;}   // -2.0f
  int fconst_3(){return 1077936128;}       // 3.0f
  int fconst_4(){return 1082130432;}       // 4.0f
  int fconst_5(){return 1084227584;}       // 5.0f
  int fconst_6(){return 1086324736;}       // 6.0f
  int fconst_8(){return 1090519040;}       // 8.0f
  int fconst_10(){return 1092616192;}      // 10.0f
  int fconst_05(){return 1056964608;}     // 0.5f
  int fconst_025(){return 1048576000;}     // 0.25f
  int fconst_075(){return 1061158912;}     // 0.75f
  int fconst_0125(){return 1040187392;}    // 0.125f
  int fconst_pi_half(){return 1070141403;} // 1.5707963f
  int fconst_tau(){return 1086918619;}     // 6.2831853f
  int fhalf(){return 1056964608;}     // 0.5f
  int fneg_half(){return -1090519040;} // -0.5f
  int fadd(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_add(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fsub(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_sub(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fmul(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_mul(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fdiv(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_div(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fneg(int a){return fsub(fconst_0(),a);}
  int ffrom_int(int v){
    int r=0;
    __asm("mov(eax,param_v);f_i2f(xmm0,eax);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fsqrt(int a){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);f_sqrt(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fsin(int a){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);f_sin(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fcos(int a){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);f_cos(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int ftan(int a){return fdiv(fsin(a),fcos(a));}
  struct vec3f{
    int x;int y;int z;
  };
  vec3f vec3f(int x,int y,int z){vec3f t;t.x=x;t.y=y;t.z=z;return t;}

  vec3f fsub3(vec3f a,vec3f b){return vec3f(fsub(a.x,b.x),fsub(a.y,b.y),fsub(a.z,b.z));}
  int fdot3(vec3f a,vec3f b){
    return fadd(fadd(fmul(a.x,b.x),fmul(a.y,b.y)),fmul(a.z,b.z));
  }
  vec3f fcross3(vec3f a,vec3f b){
    return vec3f(
      fsub(fmul(a.y,b.z),fmul(a.z,b.y)),
      fsub(fmul(a.z,b.x),fmul(a.x,b.z)),
      fsub(fmul(a.x,b.y),fmul(a.y,b.x))
    );
  }
  vec3f fnorm3(vec3f v){
    int len=fsqrt(fdot3(v,v));
    return vec3f(fdiv(v.x,len),fdiv(v.y,len),fdiv(v.z,len));
  }
  struct mat4{
    int m00;int m01;int m02;int m03;
    int m10;int m11;int m12;int m13;
    int m20;int m21;int m22;int m23;
    int m30;int m31;int m32;int m33;
  };
  mat4 mat4_identity(){
    int z=fconst_0();int o=fconst_1();
    mat4 m;
    m.m00=o;m.m01=z;m.m02=z;m.m03=z;
    m.m10=z;m.m11=o;m.m12=z;m.m13=z;
    m.m20=z;m.m21=z;m.m22=o;m.m23=z;
    m.m30=z;m.m31=z;m.m32=z;m.m33=o;
    return m;
  }

  mat4 mat4_rot_y(int angle){
    int c=fcos(angle);int s=fsin(angle);
    int z=fconst_0();int o=fconst_1();
    mat4 m;
    m.m00=c;         m.m01=z; m.m02=fneg(s); m.m03=z;
    m.m10=z;         m.m11=o; m.m12=z;          m.m13=z;
    m.m20=s;         m.m21=z; m.m22=c;          m.m23=z;
    m.m30=z;         m.m31=z; m.m32=z;          m.m33=o;
    return m;
  }

  mat4 mat4_look_at_lh(vec3f eye,vec3f at,vec3f up){
    vec3f zaxis=fnorm3(fsub3(at,eye));
    vec3f xaxis=fnorm3(fcross3(up,zaxis));
    vec3f yaxis=fcross3(zaxis,xaxis);
    int z=fconst_0();int o=fconst_1();
    mat4 m;
    m.m00=xaxis.x;m.m01=yaxis.x;m.m02=zaxis.x;m.m03=z;
    m.m10=xaxis.y;m.m11=yaxis.y;m.m12=zaxis.y;m.m13=z;
    m.m20=xaxis.z;m.m21=yaxis.z;m.m22=zaxis.z;m.m23=z;
    m.m30=fneg(fdot3(xaxis,eye));
    m.m31=fneg(fdot3(yaxis,eye));
    m.m32=fneg(fdot3(zaxis,eye));
    m.m33=o;
    return m;
  }

  mat4 mat4_perspective_fov_lh(int fovy,int aspect,int zn,int zf){
    int yScale=fdiv(fconst_1(),ftan(fmul(fovy,fconst_half())));
    int xScale=fdiv(yScale,aspect);
    int dz=fsub(zf,zn);
    int zq=fdiv(zf,dz);
    int tz=fneg(fdiv(fmul(zn,zf),dz));
    int z=fconst_0();int o=fconst_1();
    mat4 m;
    m.m00=xScale;m.m01=z;     m.m02=z;  m.m03=z;
    m.m10=z;     m.m11=yScale;m.m12=z;  m.m13=z;
    m.m20=z;     m.m21=z;     m.m22=zq; m.m23=o;
    m.m30=z;     m.m31=z;     m.m32=tz; m.m33=z;
    return m;
  }
  struct vector_char{
    int p=0;int n=0;int cap=0;
    /*int reserve(int c){p=alloc(c/4+1);n=0;cap=c;return 0;}
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int add(int c){
      QapAssert(n<cap);int v=get_int(p+n-1);...n++;return n;
    }
    ...
    int set(int addr,int c){
      return get_int(addr);
    }
    int at(int id){
      return get(p+(id-n)*3);
    }*/
  };
  struct qap_msg{
    int color=4278190080;
    vec2i pos;
    vector_char text;
  };
  struct vector_qap_msg{
    int p;int n;int cap;
    int reserve(int c){p=alloc(6*c);n=0;cap=c;return 0;}
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int sys_add(vec2i ref){sys_add(ref.x);sys_add(ref.y);return p;}
    int sys_add(vector_char text){QapAssert(!text.n);sys_add(0);sys_add(0);sys_add(0);return p;}
    int add(qap_msg ref){sys_add(ref.color);sys_add(ref.pos);sys_add(ref.text);return p;}
    int add(int color,vec2i pos,vector_char text){
      QapAssert(n<cap);
      sys_add(pos);
      sys_add(color);
      sys_add(text);
      n++;
      return p;
    }
  };
  struct qap_vertex3f{
    vec3f pos;
    int color;
  };
  qap_vertex3f qap_vertex3f(vec3f pos,int color){qap_vertex3f r;r.pos=pos;r.color=color;return r;}
  int fmax(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_max(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fmin(int a,int b){
    int r=0;
    __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_min(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
    return r;
  }
  int fclamp01(int x){
    return fmax(fconst_0(),fmin(fconst_1(),x));
  }
  int fto_byte(int x01){
    int v=0;
    int s=fmul(fclamp01(x01),ffrom_int(255));
    __asm("mov(eax,var_s);f_mov(xmm0,eax);f_f2i(eax,xmm0);mov(var_v,eax);");
    return clamp(0,255,v);
  }
  int pack_argb(int a,int r,int g,int b){
    return (a<<24)+(r<<16)+(g<<8)+b;
  }
  int unpack_a(int c){return (c>>24)&255;}
  int unpack_r(int c){return (c>>16)&255;}
  int unpack_g(int c){return (c>>8)&255;}
  int unpack_b(int c){return c&255;}

  vec3f fadd3(vec3f a,vec3f b){
    return vec3f(fadd(a.x,b.x),fadd(a.y,b.y),fadd(a.z,b.z));
  }
  vec3f fscale3(vec3f v,int s){
    return vec3f(fmul(v.x,s),fmul(v.y,s),fmul(v.z,s));
  }
  struct vector_qap_vertex3f{
    int p;int n;int cap;
    int reserve(int c){p=alloc(4*c);n=0;cap=c;return 0;}
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int sys_add(vec3f ref){sys_add(ref.x);sys_add(ref.y);sys_add(ref.z);return p;}
    int add(int color,vec3f pos){QapAssert(n<cap);sys_add(pos);sys_add(color);n++;return p;}
    int add(vec3f pos,int color){QapAssert(n<cap);sys_add(pos);sys_add(color);n++;return p;}
    int add(qap_vertex3f v){QapAssert(n<cap);sys_add(v.pos);sys_add(v.color);n++;return p;}
    vec3f get_vec3f(int addr){
      return vec3f(get_int(addr),get_int(addr+1),get_int(addr+2));
    }
    qap_vertex3f get(int addr){
      return qap_vertex3f(get_vec3f(addr),get_int(addr+3));
    }
    qap_vertex3f at(int id){
      return get(p+(id-n)*4);
    }
    vec3f pos_at(int id){
      return get_vec3f(p+(id-n)*4);
    }
    vector_int to_vector_int(){
      vector_int tmp;tmp.p=p;tmp.n=n*4;tmp.cap=cap*4;
      return tmp;
    }
    int set_at(int id,qap_vertex3f v){
      int addr=p+(id-n)*4;
      set_int(addr+0,v.pos.x);
      set_int(addr+1,v.pos.y);
      set_int(addr+2,v.pos.z);
      set_int(addr+3,v.color);
      return 0;
    }
  };
  struct TOurMatrics{
    mat4 proj;
    mat4 world;
    mat4 view;
  };

  vec3f rot_y_vec3(vec3f v,int angle){
    int c=fcos(angle);
    int s=fsin(angle);
    int nx=fsub(fmul(v.x,c),fmul(v.z,s));
    int nz=fadd(fmul(v.x,s),fmul(v.z,c));
    return vec3f(nx,v.y,nz);
  }
  vec3f add_vec3(vec3f a,vec3f b){
    return vec3f(fadd(a.x,b.x),fadd(a.y,b.y),fadd(a.z,b.z));
  }
  int g_cam_addr(){return 1024*(64+7)+32;}

  struct t_fps_cam{
    int x; int y; int z; // float-биты
    int yaw; int pitch;  // радианы в float-битах
    int godmode;         // 1 = свободный полёт (3D), 0 = горизонтальная плоскость (XZ)
  };

  int f_pitch_limit(){return 1069101957;} // ~1.45f

  int f_clamp_pitch(int p){
    int lim=f_pitch_limit();
    int nlim=fneg(lim);
    // если p > lim -> lim; если p < nlim -> nlim
    int over=0;  __asm("mov(eax,param_p);mov(ebx,var_lim);f_mov(xmm0,eax);f_mov(xmm1,ebx);f_cmpgt(eax,xmm0,xmm1);mov(var_over,eax);");
    if(over)return lim;
    int under=0; __asm("mov(eax,param_p);mov(ebx,var_nlim);f_mov(xmm0,eax);f_mov(xmm1,ebx);f_cmplt(eax,xmm0,xmm1);mov(var_under,eax);");
    if(under)return nlim;
    return p;
  }

  t_fps_cam load_cam(){
    int base=g_cam_addr();
    t_fps_cam c;
    if(!get_int(base+0)){
      c.x=fconst_0();
      c.y=ffrom_int(2);
      c.z=fneg(ffrom_int(8));
      c.yaw=fconst_0();
      c.pitch=fneg(1045220557); // ~-0.15f
      c.godmode=1;
      set_int(base+0,1);
      set_int(base+1,c.x);
      set_int(base+2,c.y);
      set_int(base+3,c.z);
      set_int(base+4,c.yaw);
      set_int(base+5,c.pitch);
      set_int(base+6,c.godmode);
      return c;
    }
    c.x=get_int(base+1);
    c.y=get_int(base+2);
    c.z=get_int(base+3);
    c.yaw=get_int(base+4);
    c.pitch=get_int(base+5);
    c.godmode=get_int(base+6);
    return c;
  }

  int save_cam(t_fps_cam c){
    int base=g_cam_addr();
    set_int(base+1,c.x);
    set_int(base+2,c.y);
    set_int(base+3,c.z);
    set_int(base+4,c.yaw);
    set_int(base+5,c.pitch);
    set_int(base+6,c.godmode);
    return 0;
  }

  t_fps_cam update_fps_cam(t_input inp){
    t_fps_cam c=load_cam();

    if(inp.kb_on_down('F')){
      c.godmode=!c.godmode;
    }

    int sens_x=1000593162;  // ~0.005f
    int sens_y=1000593162;  // ~0.005f
    int speed=1040187392;   // ~0.12f

    c.yaw=fmul(ffrom_int(inp.acc_mpos.x),fdiv(sens_x,ffrom_int(2)));
    c.pitch=f_clamp_pitch(fneg(fmul(ffrom_int(-inp.acc_mpos.y),fdiv(sens_y,ffrom_int(2)))));
    if(inp.zDelta){
      c.pitch=f_clamp_pitch(fadd(c.pitch,fmul(ffrom_int(inp.zDelta),1036831949))); // ~0.05f
    }

    int sy=fsin(c.yaw); int cy=fcos(c.yaw);
    int sp=fsin(c.pitch); int cp=fcos(c.pitch);

    int fx=sy; int fz=cy;
    int rx=cy; int rz=fneg(sy);

    int vx=fx; int vy=fconst_0(); int vz=fz;
    if(c.godmode){
      vx=fmul(fx,cp);
      vy=sp;
      vz=fmul(fz,cp);
    }

    if(inp.kb_down.at('W')){
      c.x=fadd(c.x,fmul(vx,speed));
      c.y=fadd(c.y,fmul(vy,speed));
      c.z=fadd(c.z,fmul(vz,speed));
    }
    if(inp.kb_down.at('S')){
      c.x=fsub(c.x,fmul(vx,speed));
      c.y=fsub(c.y,fmul(vy,speed));
      c.z=fsub(c.z,fmul(vz,speed));
    }
    if(inp.kb_down.at('D')){
      c.x=fadd(c.x,fmul(rx,speed));
      c.z=fadd(c.z,fmul(rz,speed));
    }
    if(inp.kb_down.at('A')){
      c.x=fsub(c.x,fmul(rx,speed));
      c.z=fsub(c.z,fmul(rz,speed));
    }
    int VK_CONTROL=0;__asm("mov(var_VK_CONTROL,VK_CONTROL);");
    if(inp.kb_down.at(' ')){c.y=fadd(c.y,speed);}
    if(inp.kb_down.at(VK_CONTROL)){c.y=fsub(c.y,speed);}

    save_cam(c);
    return c;
  }

  struct t_light3f{
    vec3f pos;
    vec3f color;     // RGB в f_* битах (0..1+)
    int intensity;   // f_* бит
  };
  struct vector_t_light3f{
    int p;int n;int cap;
    int reserve(int c){p=alloc(7*c);n=0;cap=c;return 0;}
    int sys_add(int ref){p=set_int(p,ref);return p;}
    int sys_add(vec3f ref){sys_add(ref.x);sys_add(ref.y);sys_add(ref.z);return p;}
    int add(vec3f pos,vec3f color,int intensity){QapAssert(n<cap);sys_add(pos);sys_add(color);sys_add(intensity);n++;return p;}
    int add(t_light3f s){QapAssert(n<cap);sys_add(s.pos);sys_add(s.color);sys_add(s.intensity);n++;return p;}
    vec3f get_vec3f(int addr){
      return vec3f(get_int(addr),get_int(addr+1),get_int(addr+2));
    }
    t_light3f get(int id){
      t_light3f s;
      int offset=(id-n)*7;
      s.pos=get_vec3f(p+offset);
      s.color=get_vec3f(p+offset+3);
      s.intensity=get_int(p+offset+6);
      return s;
    }
  };

struct qap_geom3f_sobj{
  int sobj_id;
  vector_qap_vertex3f VA;
  vector_int IA;
  int shared;
};
qap_geom3f_sobj qap_geom3f_sobj(int id,vector_qap_vertex3f va,vector_int ia,int shared){
  qap_geom3f_sobj t;t.sobj_id=id;t.VA=va;t.IA=ia;t.shared=shared;return t;
}
//struct t_dev;
struct vector_qap_geom3f_sobj{
  int p;int n;int cap;

  int reserve(int c){
    // sobj_id(1) + VA(hdr + 4*nV) + IA(hdr + nI) + shared(1)
    // Но т.к. VA/IA — переменной длины, резервируем "слоты" по фиксированному размеру
    // через максимум? Проще: p=alloc(c) — это адрес массива структур фикс. размера,
    // но у нас вложенные вектора. Поэтому alloc под "слот" = 4 слова (id, VA.p, VA.n, IA.p, IA.n, shared) = 6 слов.
    // Минимальный слот: id(1) + VA.p(1) + VA.n(1) + VA.cap(1) + IA.p(1) + IA.n(1) + IA.cap(1) + shared(1) = 8 слов.
    p=alloc(8*c);
    n=0;cap=c;
    return 0;
  }

  // Добавляет ссылки на VA/IA (сами данные уже лежат в куче, слот хранит только заголовки)
  int sys_add(int sobj_id,vector_qap_vertex3f VA,vector_int IA,int shared){
    QapAssert(n<cap);
    int a=p; // как в vector_int: p+(id-n)*1 - слот от конца
    set_int(a+0,sobj_id);
    set_int(a+1,VA.p); set_int(a+2,VA.n); set_int(a+3,VA.cap);
    set_int(a+4,IA.p); set_int(a+5,IA.n); set_int(a+6,IA.cap);
    set_int(a+7,shared);
    p+=8;
    return a;
  }

  int add(qap_geom3f_sobj s){
    sys_add(s.sobj_id,s.VA,s.IA,s.shared);
    n++;
    return 0;
  }

  int addr_at(int id){return p+(id-n)*8;}

  qap_geom3f_sobj at(int id){
    int a=addr_at(id);
    qap_geom3f_sobj t;
    t.sobj_id=get_int(a+0);
    t.VA.p=get_int(a+1); t.VA.n=get_int(a+2); t.VA.cap=get_int(a+3);
    t.IA.p=get_int(a+4); t.IA.n=get_int(a+5); t.IA.cap=get_int(a+6);
    t.shared=get_int(a+7);
    return t;
  }

  // Перезаписать слот (обновление)
  int set_at(int id,qap_geom3f_sobj s){
    int a=addr_at(id);
    set_int(a+0,s.sobj_id);
    set_int(a+1,s.VA.p); set_int(a+2,s.VA.n); set_int(a+3,s.VA.cap);
    set_int(a+4,s.IA.p); set_int(a+5,s.IA.n); set_int(a+6,s.IA.cap);
    set_int(a+7,s.shared);
    return 0;
  }

  // Создать пустой sobj с новым id (VA/IA пустые)
  int add_empty(int sobj_id,int shared){
    vector_qap_vertex3f VA;VA.p=0;VA.n=0;VA.cap=0;
    vector_int IA;IA.p=0;IA.n=0;IA.cap=0;
    sys_add(sobj_id,VA,IA,shared);
    n++;
    return 0;
  }

  // Удаление: помечаем "пустой IA" (по твоему правилу: пустой IA = удаление)
  int kill(int id){
    int a=addr_at(id);
    set_int(a+5,0); // IA.n = 0
    set_int(a+6,0); // IA.cap = 0
    set_int(a+4,0); // IA.p = 0
    return 0;
  }

  // Сериализация для t_dev
  t_dev write_to(int p){
    t_dev dev;dev.p=p;
    for(int i=0;i<n;i++){
      qap_geom3f_sobj s=at(i);
      dev.write(s.sobj_id);
      dev.write(s.VA.n);
      for(int k=0;k<s.VA.n;k++)dev.write(s.VA.at(k));
      dev.write(s.IA.n);
      for(int k=0;k<s.IA.n;k++)dev.write(s.IA.at(k));
      dev.write(s.shared);
    }
    return dev;
  }
};
struct qap_geom3f_dobj{
  int dobj_id;
  vector_qap_vertex3f VA;
  vector_int IA;
  int keep_geom;
  mat4 mat;
};
qap_geom3f_dobj qap_geom3f_dobj(int id,vector_qap_vertex3f va,vector_int ia,int keep,mat4 m){
  qap_geom3f_dobj t;t.dobj_id=id;t.VA=va;t.IA=ia;t.keep_geom=keep;t.mat=m;return t;
}

struct vector_qap_geom3f_dobj{
  int p;int n;int cap;

  // Слот: dobj_id(1) + VA.hdr(3) + IA.hdr(3) + keep_geom(1) + mat(16) = 24 слова
  int reserve(int c){p=alloc(24*c);n=0;cap=c;return 0;}

  int sys_add(int dobj_id,vector_qap_vertex3f VA,vector_int IA,int keep,mat4 m){
    QapAssert(n<cap);
    int a=p;
    set_int(a+0,dobj_id);
    set_int(a+1,VA.p); set_int(a+2,VA.n); set_int(a+3,VA.cap);
    set_int(a+4,IA.p); set_int(a+5,IA.n); set_int(a+6,IA.cap);
    set_int(a+7,keep);
    // mat: 16 слов
    set_int(a+8+0, m.m00); set_int(a+8+1, m.m01); set_int(a+8+2, m.m02); set_int(a+8+3, m.m03);
    set_int(a+8+4, m.m10); set_int(a+8+5, m.m11); set_int(a+8+6, m.m12); set_int(a+8+7, m.m13);
    set_int(a+8+8, m.m20); set_int(a+8+9, m.m21); set_int(a+8+10,m.m22); set_int(a+8+11,m.m23);
    set_int(a+8+12,m.m30); set_int(a+8+13,m.m31); set_int(a+8+14,m.m32); set_int(a+8+15,m.m33);
    p+=24;
    return a;
  }

  int add(qap_geom3f_dobj d){
    sys_add(d.dobj_id,d.VA,d.IA,d.keep_geom,d.mat);
    n++;
    return n-1;
  }

  int addr_at(int id){return p+(id-n)*24;}

  qap_geom3f_dobj at(int id){
    int a=addr_at(id);
    qap_geom3f_dobj t;
    t.dobj_id=get_int(a+0);
    t.VA.p=get_int(a+1); t.VA.n=get_int(a+2); t.VA.cap=get_int(a+3);
    t.IA.p=get_int(a+4); t.IA.n=get_int(a+5); t.IA.cap=get_int(a+6);
    t.keep_geom=get_int(a+7);
    t.mat.m00=get_int(a+8+0);  t.mat.m01=get_int(a+8+1);  t.mat.m02=get_int(a+8+2);  t.mat.m03=get_int(a+8+3);
    t.mat.m10=get_int(a+8+4);  t.mat.m11=get_int(a+8+5);  t.mat.m12=get_int(a+8+6);  t.mat.m13=get_int(a+8+7);
    t.mat.m20=get_int(a+8+8);  t.mat.m21=get_int(a+8+9);  t.mat.m22=get_int(a+8+10); t.mat.m23=get_int(a+8+11);
    t.mat.m30=get_int(a+8+12); t.mat.m31=get_int(a+8+13); t.mat.m32=get_int(a+8+14); t.mat.m33=get_int(a+8+15);
    return t;
  }

  int set_at(int id,qap_geom3f_dobj d){
    int a=addr_at(id);
    set_int(a+0,d.dobj_id);
    set_int(a+1,d.VA.p); set_int(a+2,d.VA.n); set_int(a+3,d.VA.cap);
    set_int(a+4,d.IA.p); set_int(a+5,d.IA.n); set_int(a+6,d.IA.cap);
    set_int(a+7,d.keep_geom);
    set_int(a+8+0, d.mat.m00); set_int(a+8+1, d.mat.m01); set_int(a+8+2, d.mat.m02); set_int(a+8+3, d.mat.m03);
    set_int(a+8+4, d.mat.m10); set_int(a+8+5, d.mat.m11); set_int(a+8+6, d.mat.m12); set_int(a+8+7, d.mat.m13);
    set_int(a+8+8, d.mat.m20); set_int(a+8+9, d.mat.m21); set_int(a+8+10,d.mat.m22); set_int(a+8+11,d.mat.m23);
    set_int(a+8+12,d.mat.m30); set_int(a+8+13,d.mat.m31); set_int(a+8+14,d.mat.m32); set_int(a+8+15,d.mat.m33);
    return 0;
  }

  // Проверка "матрица занулена" (для удаления dobj по твоему правилу)
  int mat_is_zero(mat4 m){
    if(m.m00)return 0; if(m.m01)return 0; if(m.m02)return 0; if(m.m03)return 0;
    if(m.m10)return 0; if(m.m11)return 0; if(m.m12)return 0; if(m.m13)return 0;
    if(m.m20)return 0; if(m.m21)return 0; if(m.m22)return 0; if(m.m23)return 0;
    if(m.m30)return 0; if(m.m31)return 0; if(m.m32)return 0; if(m.m33)return 0;
    return 1;
  }

  // Удаление: зануляем матрицу (твой способ)
  int kill(int id){
    int a=addr_at(id);
    for(int i=0;i<16;i++)set_int(a+8+i,0);
    // также можно занулить VA/IA, чтобы хост не пытался рисовать
    set_int(a+1,0);set_int(a+2,0);set_int(a+3,0);
    set_int(a+4,0);set_int(a+5,0);set_int(a+6,0);
    return 0;
  }

  t_dev write_to(int p){
    t_dev dev;dev.p=p;
    for(int i=0;i<n;i++){
      qap_geom3f_dobj d=at(i);
      dev.write(d.dobj_id);
      dev.write(d.VA.n);
      for(int k=0;k<d.VA.n;k++)dev.write(d.VA.at(k));
      dev.write(d.IA.n);
      for(int k=0;k<d.IA.n;k++)dev.write(d.IA.at(k));
      dev.write(d.keep_geom);
      dev.write(d.mat);
    }
    return dev;
  }
};
struct qap_geom3f_sobjm{
  int sobjm_id;
  int sobj_id;
  int color;
  int need_use_color;
  int need_kill;
  mat4 mat;
};
qap_geom3f_sobjm qap_geom3f_sobjm(int id,int sid,int col,int nuc,int nk,mat4 m){
  qap_geom3f_sobjm t;t.sobjm_id=id;t.sobj_id=sid;t.color=col;
  t.need_use_color=nuc;t.need_kill=nk;t.mat=m;return t;
}

struct vector_qap_geom3f_sobjm{
  int p;int n;int cap;

  // Слот: sobjm_id(1) + sobj_id(1) + color(1) + nuc(1) + nk(1) + mat(16) = 21 слово
  int reserve(int c){p=alloc(21*c);n=0;cap=c;return 0;}

  int sys_add(int sobjm_id,int sobj_id,int color,int nuc,int nk,mat4 m){
    QapAssert(n<cap);
    int a=p;
    set_int(a+0,sobjm_id);
    set_int(a+1,sobj_id);
    set_int(a+2,color);
    set_int(a+3,nuc);
    set_int(a+4,nk);
    set_int(a+5+0, m.m00); set_int(a+5+1, m.m01); set_int(a+5+2, m.m02); set_int(a+5+3, m.m03);
    set_int(a+5+4, m.m10); set_int(a+5+5, m.m11); set_int(a+5+6, m.m12); set_int(a+5+7, m.m13);
    set_int(a+5+8, m.m20); set_int(a+5+9, m.m21); set_int(a+5+10,m.m22); set_int(a+5+11,m.m23);
    set_int(a+5+12,m.m30); set_int(a+5+13,m.m31); set_int(a+5+14,m.m32); set_int(a+5+15,m.m33);
    p+=21;
    return a;
  }

  int add(qap_geom3f_sobjm m){
    sys_add(m.sobjm_id,m.sobj_id,m.color,m.need_use_color,m.need_kill,m.mat);
    n++;
    return n-1;
  }

  int addr_at(int id){return p+(id-n)*21;}

  qap_geom3f_sobjm at(int id){
    int a=addr_at(id);
    qap_geom3f_sobjm t;
    t.sobjm_id=get_int(a+0);
    t.sobj_id=get_int(a+1);
    t.color=get_int(a+2);
    t.need_use_color=get_int(a+3);
    t.need_kill=get_int(a+4);
    t.mat.m00=get_int(a+5+0);  t.mat.m01=get_int(a+5+1);  t.mat.m02=get_int(a+5+2);  t.mat.m03=get_int(a+5+3);
    t.mat.m10=get_int(a+5+4);  t.mat.m11=get_int(a+5+5);  t.mat.m12=get_int(a+5+6);  t.mat.m13=get_int(a+5+7);
    t.mat.m20=get_int(a+5+8);  t.mat.m21=get_int(a+5+9);  t.mat.m22=get_int(a+5+10); t.mat.m23=get_int(a+5+11);
    t.mat.m30=get_int(a+5+12); t.mat.m31=get_int(a+5+13); t.mat.m32=get_int(a+5+14); t.mat.m33=get_int(a+5+15);
    return t;
  }

  int set_at(int id,qap_geom3f_sobjm m){
    int a=addr_at(id);
    set_int(a+0,m.sobjm_id);
    set_int(a+1,m.sobj_id);
    set_int(a+2,m.color);
    set_int(a+3,m.need_use_color);
    set_int(a+4,m.need_kill);
    set_int(a+5+0, m.mat.m00); set_int(a+5+1, m.mat.m01); set_int(a+5+2, m.mat.m02); set_int(a+5+3, m.mat.m03);
    set_int(a+5+4, m.mat.m10); set_int(a+5+5, m.mat.m11); set_int(a+5+6, m.mat.m12); set_int(a+5+7, m.mat.m13);
    set_int(a+5+8, m.mat.m20); set_int(a+5+9, m.mat.m21); set_int(a+5+10,m.mat.m22); set_int(a+5+11,m.mat.m23);
    set_int(a+5+12,m.mat.m30); set_int(a+5+13,m.mat.m31); set_int(a+5+14,m.mat.m32); set_int(a+5+15,m.mat.m33);
    return 0;
  }

  // need_kill==1: "применить и удалить после" — ставим флаг, хост сам удалит
  int kill_after(int id){
    int a=addr_at(id);
    set_int(a+4,1);
    return 0;
  }

  // need_kill==2: "удалить и не применять"
  int kill_now(int id){
    int a=addr_at(id);
    set_int(a+4,2);
    return 0;
  }

  t_dev write_to(int p){
    t_dev dev;dev.p=p;
    for(int i=0;i<n;i++){
      qap_geom3f_sobjm m=at(i);
      dev.write(m.sobjm_id);
      dev.write(m.sobj_id);
      dev.write(m.color);
      dev.write(m.need_use_color);
      dev.write(m.need_kill);
      dev.write(m.mat);
    }
    return dev;
  }
};
  struct qap_cursor{
    int hide=0;
    int setpos=0;
    vec2i newpos;
    int rawinput=0;
  };
  struct qap_geom3f{
    int version=52;
    int color=4291348680;//0xffc8c8c8;
    TOurMatrics our_mats;
    vector_qap_vertex3f VA;
    vector_int IA;
    vector_qap_msg msgs;
    qap_mesh geom2i;
    qap_cursor cursor;
    vector_t_light3f lights;
    int use_lights=0;
    int ambient=0;
    vector_qap_geom3f_sobj update_sobjs;
    vector_qap_geom3f_dobj update_dobjs;
    vector_qap_geom3f_sobjm update_sobjms;
    int add_cube3f(vec3f center,int half_size,int angle,int color){
      int h=half_size;
      int nh=fneg(h);
      int base=VA.n;

      // 8 углов локального куба
      vec3f p0=rot_y_vec3(vec3f(nh,nh,nh),angle);
      vec3f p1=rot_y_vec3(vec3f(h ,nh,nh),angle);
      vec3f p2=rot_y_vec3(vec3f(h ,h ,nh),angle);
      vec3f p3=rot_y_vec3(vec3f(nh,h ,nh),angle);
      vec3f p4=rot_y_vec3(vec3f(nh,nh,h ),angle);
      vec3f p5=rot_y_vec3(vec3f(h ,nh,h ),angle);
      vec3f p6=rot_y_vec3(vec3f(h ,h ,h ),angle);
      vec3f p7=rot_y_vec3(vec3f(nh,h ,h ),angle);

      VA.add(add_vec3(center,p0),color);
      VA.add(add_vec3(center,p1),color);
      VA.add(add_vec3(center,p2),color);
      VA.add(add_vec3(center,p3),color);
      VA.add(add_vec3(center,p4),color);
      VA.add(add_vec3(center,p5),color);
      VA.add(add_vec3(center,p6),color);
      VA.add(add_vec3(center,p7),color);

      // 6 граней * 2 треугольника = 36 индексов
      IA.push_idx3(base,0,2,1); IA.push_idx3(base,0,3,2); // -Z
      IA.push_idx3(base,4,5,6); IA.push_idx3(base,4,6,7); // +Z
      IA.push_idx3(base,0,4,7); IA.push_idx3(base,0,7,3); // -X
      IA.push_idx3(base,1,2,6); IA.push_idx3(base,1,6,5); // +X
      IA.push_idx3(base,3,7,6); IA.push_idx3(base,3,6,2); // +Y
      IA.push_idx3(base,0,1,5); IA.push_idx3(base,0,5,4); // -Y
      return 0;
    }
    int add_box3f(vec3f center,vec3f half_ext,int angle,int color){
      int hx=half_ext.x; int hy=half_ext.y; int hz=half_ext.z;
      int nhx=fneg(hx); int nhy=fneg(hy); int nhz=fneg(hz);
      int base=VA.n;

      VA.add(xform_pos_y(vec3f(nhx,nhy,nhz),angle,center),color);
      VA.add(xform_pos_y(vec3f(hx ,nhy,nhz),angle,center),color);
      VA.add(xform_pos_y(vec3f(hx ,hy ,nhz),angle,center),color);
      VA.add(xform_pos_y(vec3f(nhx,hy ,nhz),angle,center),color);
      VA.add(xform_pos_y(vec3f(nhx,nhy,hz ),angle,center),color);
      VA.add(xform_pos_y(vec3f(hx ,nhy,hz ),angle,center),color);
      VA.add(xform_pos_y(vec3f(hx ,hy ,hz ),angle,center),color);
      VA.add(xform_pos_y(vec3f(nhx,hy ,hz ),angle,center),color);

      IA.push_idx3(base,0,2,1); IA.push_idx3(base,0,3,2); // -Z
      IA.push_idx3(base,4,5,6); IA.push_idx3(base,4,6,7); // +Z
      IA.push_idx3(base,0,4,7); IA.push_idx3(base,0,7,3); // -X
      IA.push_idx3(base,1,2,6); IA.push_idx3(base,1,6,5); // +X
      IA.push_idx3(base,3,7,6); IA.push_idx3(base,3,6,2); // +Y
      IA.push_idx3(base,0,1,5); IA.push_idx3(base,0,5,4); // -Y
      return 0;
    }
    int add_tank3f(vec3f pos,int hull_yaw,int turret_yaw,int col_hull,int col_track,int col_turret){
      int f_0   =fconst_0();
      int f_025 =1048576000;   // 0.25f
      int f_05  =fhalf();
      int f_07  =1060320051;   // ~0.7f
      int f_08  =1061997773;   // ~0.8f
      int f_10  =fconst_1();
      int f_12  =1067030938;   // ~1.2f
      int f_16  =1069879706;   // ~1.6f
      int f_018 =1043207291;   // ~0.18f

      // Гусеницы (левая и правая)
      vec3f l_off=xform_pos_y(vec3f(fneg(f_10),f_025,f_0),hull_yaw,pos);
      vec3f r_off=xform_pos_y(vec3f(f_10,      f_025,f_0),hull_yaw,pos);
      add_box3f(l_off,vec3f(f_025,f_025,f_16),hull_yaw,col_track);
      add_box3f(r_off,vec3f(f_025,f_025,f_16),hull_yaw,col_track);

      // Корпус
      vec3f hull_pos=f_add3(pos,vec3f(f_0,f_05,f_0));
      add_box3f(hull_pos,vec3f(f_08,f_025,f_12),hull_yaw,col_hull);

      // Башня (крутится независимо от корпуса)
      vec3f turret_pos=f_add3(pos,vec3f(f_0,f_10,f_0));
      add_box3f(turret_pos,vec3f(f_05,f_025,f_05),turret_yaw,col_turret);

      // Ствол (смещён вперёд по локальному +Z башни)
      int barrel_dist=f_10;
      vec3f barrel_pos=xform_pos_y(vec3f(f_0,f_0,barrel_dist),turret_yaw,turret_pos);
      add_box3f(barrel_pos,vec3f(f_018,f_018,f_08),turret_yaw,col_track);
      return 0;
    }
    int apply_vertex_lighting(t_light3f l0,t_light3f l1,int ambient_bits){
      int vn=VA.n;
      int in=IA.n;
      if(vn<=0)return 0;

      // Буфер накопления нормалей: 3 слова (x, y, z) на вершину, обнуляем
      int n_base=alloc(vn*3);
      for(int i=0;i<vn*3;i++)set_int(n_base+i,0);
      vector_int idx;idx.reserve(3);
      // 1. Накапливаем нормали треугольников по IA (считаем, что IA хранит тройки индексов)
      for(int t=0;t+2<in;t+=3){
        int i0=IA.at(t+0);
        int i1=IA.at(t+1);
        int i2=IA.at(t+2);
        vec3f p0=VA.pos_at(i0);
        vec3f p1=VA.pos_at(i1);
        vec3f p2=VA.pos_at(i2);

        vec3f e1=fsub3(p1,p0);
        vec3f e2=fsub3(p2,p0);
        vec3f fn=fcross3(e2,e1); // при необходимости поменяй порядок (e2, e1)

        //int idx[3]; idx[0]=i0; idx[1]=i1; idx[2]=i2;
        idx.set_at(0,i0);idx.set_at(1,i1);idx.set_at(2,i2);
        for(int k=0;k<3;k++){
          int id=idx.at(k);
          int a=n_base+id*3;
          set_int(a+0,fadd(get_int(a+0),fn.x));
          set_int(a+1,fadd(get_int(a+1),fn.y));
          set_int(a+2,fadd(get_int(a+2),fn.z));
        }
      }

      // 2. Обновляем цвет каждой вершины в VA
      int fone=fconst_1();
      int f255=ffrom_int(255);
      for(int i=0;i<vn;i++){
        qap_vertex3f v=VA.at(i);
        int a=n_base+i*3;
        vec3f n=fnorm3(vec3f(get_int(a+0),get_int(a+1),get_int(a+2)));

        // Свет 0
        vec3f d0=fnorm3(fsub3(l0.pos,v.pos));
        int ndl0=fclamp01(fdot3(n,d0));
        int k0=fmul(ndl0,l0.intensity);

        // Свет 1
        vec3f d1=fnorm3(fsub3(l1.pos,v.pos));
        int ndl1=fclamp01(fdot3(n,d1));
        int k1=fmul(ndl1,l1.intensity);

        int br=fdiv(ffrom_int(unpack_r(v.color)),f255);
        int bg=fdiv(ffrom_int(unpack_g(v.color)),f255);
        int bb=fdiv(ffrom_int(unpack_b(v.color)),f255);

        int lr=fadd(ambient_bits,fadd(fmul(l0.color.x,k0),fmul(l1.color.x,k1)));
        int lg=fadd(ambient_bits,fadd(fmul(l0.color.y,k0),fmul(l1.color.y,k1)));
        int lb=fadd(ambient_bits,fadd(fmul(l0.color.z,k0),fmul(l1.color.z,k1)));

        int out_r=fto_byte(fmul(br,lr));
        int out_g=fto_byte(fmul(bg,lg));
        int out_b=fto_byte(fmul(bb,lb));
        int out_a=unpack_a(v.color);

        v.color=pack_argb(out_a,out_r,out_g,out_b);
        VA.set_at(i,v);
      }
      return 0;
    }
    int add_torus3f(vec3f center, int R, int r, int angle, int seg, int tube, int color){
      int base=VA.n;
      int fR=fconst_0();  // placeholder, используем R/r напрямую
      for(int i=0;i<seg;i++){
        int a0=fdiv(fmul(ffrom_int(i),   fconst_tau()),ffrom_int(seg));
        int a1=fdiv(fmul(ffrom_int(i+1), fconst_tau()),ffrom_int(seg));
        for(int j=0;j<tube;j++){
          int b0=fdiv(fmul(ffrom_int(j),   fconst_tau()),ffrom_int(tube));
          int b1=fdiv(fmul(ffrom_int(j+1), fconst_tau()),ffrom_int(tube));
          // 4 вершины квада на (i,j)
          // p = ((R+r*cos b)*cos a, r*sin b, (R+r*cos b)*sin a)
          for(int k=0;k<4;k++){
            //int aa=(k==0||k==3)?a0:a1;
            //int bb=(k==0||k==1)?b0:b1;
            int aa=a0;
            if(!(k==0||k==3))aa=a1;
            int bb=b0;
            if(!(k==0||k==1))bb=b1;
            int ca=fcos(aa); int sa=fsin(aa);
            int cb=fcos(bb); int sb=fsin(bb);
            int rr=fadd(R,fmul(r,cb));
            vec3f p=vec3f(fmul(rr,ca), fmul(r,sb), fmul(rr,sa));
            p=xform_pos_y(p,angle,center);
            VA.add(p,color);
          }
          int v=base+i*tube*4+j*4;
          IA.push_idx3(v+1,   v, v+2);
          IA.push_idx3(v+2,   v, v+3);
        }
      }
      return 0;
    }

    // Октаэдр (кристалл) — 6 вершин, 8 граней
    int add_octa3f(vec3f center, int s, int angle, int color){
      int base=VA.n;
      int ns=fneg(s);
      vec3f top   =xform_pos_y(vec3f(fconst_0(), s, fconst_0()),angle,center);
      vec3f bot   =xform_pos_y(vec3f(fconst_0(), ns,fconst_0()),angle,center);
      vec3f px    =xform_pos_y(vec3f(s, fconst_0(), fconst_0()),angle,center);
      vec3f nx    =xform_pos_y(vec3f(ns,fconst_0(), fconst_0()),angle,center);
      vec3f pz    =xform_pos_y(vec3f(fconst_0(),fconst_0(), s),angle,center);
      vec3f nz    =xform_pos_y(vec3f(fconst_0(),fconst_0(), ns),angle,center);
      VA.add(top,color); VA.add(bot,color);
      VA.add(px,color);  VA.add(nx,color);
      VA.add(pz,color);  VA.add(nz,color);
      // 8 граней
      IA.push_idx3(base,0,4,2); IA.push_idx3(base,0,2,5);
      IA.push_idx3(base,0,5,3); IA.push_idx3(base,0,3,4);
      IA.push_idx3(base,1,2,4); IA.push_idx3(base,1,5,2);
      IA.push_idx3(base,1,3,5); IA.push_idx3(base,1,4,3);
      return 0;
    }

    // Панель (тонкий бокс) с произвольной ориентацией
    int add_panel3f(vec3f center, int w, int h, int t, int ay, int ax, int az, int color){
      int hw=fmul(w,fconst_025());
      int hh=fmul(h,fconst_025());
      int ht=fmul(t,fconst_025());
      int base=VA.n;

      int sz=alloc(6);
      set_int(sz+0, fneg(hw)); set_int(sz+1, hw);   // X: -/+
      set_int(sz+2, fneg(hh)); set_int(sz+3, hh);   // Y: -/+
      set_int(sz+4, fneg(ht)); set_int(sz+5, ht);   // Z: -/+

      for(int a=0;a<2;a++){
        for(int b=0;b<2;b++){
          for(int c=0;c<2;c++){
            int X=get_int(sz+0+a);
            int Y=get_int(sz+2+b);
            int Z=get_int(sz+4+c);
            vec3f p=xform_pos_yxz(vec3f(X,Y,Z),ay,ax,az,center);
            VA.add(p,color);
          }
        }
      }

      IA.push_idx3(base,0,1,3); IA.push_idx3(base,0,3,2);
      IA.push_idx3(base,4,6,7); IA.push_idx3(base,4,7,5);
      IA.push_idx3(base,0,4,5); IA.push_idx3(base,0,5,1);
      IA.push_idx3(base,2,3,7); IA.push_idx3(base,2,7,6);
      IA.push_idx3(base,0,2,6); IA.push_idx3(base,0,6,4);
      IA.push_idx3(base,1,5,7); IA.push_idx3(base,1,7,3);
      return 0;
    }
  };
  struct t_dev{
    int p;
    int read_int(){int v=get_int(p);p++;return v;}
    vec2i read_vec2i(){return vec2i(read_int(),read_int());}
    vector_int read_vector_int(){vector_int tmp;tmp.n=read_int();p+=tmp.n;tmp.p=p;return tmp;}
    vector_int read_IA(){return read_vector_int();}
    vector_qap_vertex read_VA(){vector_qap_vertex tmp;tmp.n=read_int();p+=tmp.n*3;tmp.p=p;return tmp;}
    qap_mesh read_geom(){qap_mesh od;od.VA=read_VA();od.IA=read_IA();return od;}
    vector_vec2i read_vector_vec2i(){vector_vec2i tmp;tmp.n=read_int();p+=tmp.n*2;tmp.p=p;return tmp;}
    int write(int ref){p=set_int(p,ref);return p;}
    int write(int c,int x,int y){write(c);write(x);write(y);return p;}
    int write(vec2i pos){write(pos.x);write(pos.y);return p;}
    int write(int c,vec2i pos){write(c);write(pos.x);write(pos.y);return p;}
    int write(qap_vertex v){write(v.color);write(v.pos);return p;}
    int write(qap_mesh dev)
    {
      write(dev.VA.n);
      for(int i=0;i<dev.VA.n;i++)write(dev.VA.at(i));
      write(dev.IA.n);
      for(int i=0;i<dev.IA.n;i++)write(dev.IA.at(i));
    }
    int write(qap_cursor c){
      write(c.hide);
      write(c.setpos);
      write(c.newpos);
      write(c.rawinput);
    }
    int write(mat4 m){
      write(m.m00);write(m.m01);write(m.m02);write(m.m03);
      write(m.m10);write(m.m11);write(m.m12);write(m.m13);
      write(m.m20);write(m.m21);write(m.m22);write(m.m23);
      write(m.m30);write(m.m31);write(m.m32);write(m.m33);
      return p;
    }
    int write3(qap_mesh geom2i)
    {
      write(52);
      write(4291348680);//0xffc8c8c8;
      for(int i=0;i<16*3;i++)write(0);//our_matrics
      write(0);//VA
      write(0);//IA
      write(1);//num of msgs
      qap_msg msg;
      write(msg.color);
      write(-300);//msg.x
      write(0);//msg.y
      write(4);//msg.text.n in bytes
      write(('A'<<24)+('B'<<16)+('C'<<8)+'D'); // печатает на экран DCBA
      write(geom2i);
      //write(dev.geom2i);
    }
    int write(vector_vec2i arr){
      write(arr.n);
      for(int i=0;i<arr.n;i++)write(arr.at(i));
    }
    int write2(qap_mesh geom2i, int msg_word)
    {
      write(52);
      write(4291348680);//0xffc8c8c8;
      for(int i=0;i<16*3;i++)write(0);//our_matrics
      write(0);//VA
      write(0);//IA
      write(1);//num of msgs
      qap_msg msg;
      write(msg.color);
      write(-300);//msg.x
      write(0);//msg.y
      write(4);//msg.text.n in bytes
      write(msg_word);
      write(geom2i);
    }
    int write2(qap_mesh geom2i)
    {
      return write2(geom2i, ('A'<<24)+('B'<<16)+('C'<<8)+'D');
    }
    int write(vec3f v){
      write(v.x);
      write(v.y);
      write(v.z);
      return p;
    }
    int write(qap_vertex3f v){
      write(v.pos);
      write(v.color);
      return p;
    }
    int write(t_light3f s){
      write(s.pos);
      write(s.color);
      write(s.intensity);
      return p;
    }
    int write(vector_qap_geom3f_sobj v){
      write(v.n);
      auto dev=v.write_to(p);
      return dev.p;
    }
    int write(vector_qap_geom3f_dobj v){
      write(v.n);
      auto dev=v.write_to(p);
      return dev.p;
    }
    int write(vector_qap_geom3f_sobjm v){
      write(v.n);
      auto dev=v.write_to(p);
      return dev.p;
    }
    int write(qap_geom3f od,int text){
      write(52);
      write(od.color);//0xffc8c8c8;
      write(od.our_mats.proj);
      write(od.our_mats.world);
      write(od.our_mats.view);
      write(od.VA.n);
      for(int i=0;i<od.VA.n;i++)write(od.VA.at(i));
      write(od.IA.n);
      for(int i=0;i<od.IA.n;i++)write(od.IA.at(i));
      //msgs
      {
        write(1);//num of msgs
        qap_msg msg;
        write(msg.color);
        write(-300);//msg.x
        write(-200);//msg.y
        write(4);//msg.text.n in bytes
        if(text){write(text);}else{write(('D'<<24)+('C'<<16)+('B'<<8)+'A');}
      }
      write(od.geom2i);
      write(od.cursor);
      //write(od.lights);
      write(od.lights.n);
      for(int i=0;i<od.lights.n;i++)write(od.lights.get(i));
      write(od.use_lights);
      write(od.ambient);
      write(od.update_sobjs);
      write(od.update_dobjs);
      write(od.update_sobjms);
      return p;
    }
  };

  int pack_test_msg(int v)
  {
    if(v<0)return ('-'<<24)+('G'<<16)+('E'<<8)+'N';
    if(v>9999)return ('+'<<24)+('V'<<16)+('O'<<8)+'R';
    int d0='0'+(v/1000)%10;
    int d1='0'+(v/100)%10;
    int d2='0'+(v/10)%10;
    int d3='0'+v%10;
    return (d3<<24)+(d2<<16)+(d1<<8)+d0;
  }
  struct t_mem{
    int ptr;
    int size;
  };
  int limit255(int v){return max(0,min(255,v));}
  int sqrmag(int x,int y){return x*x+y*y;}
  int sqr(int x){return x*x;}
  qap_mesh gen_grid(vec2i mpos,int zoom)
  {
    auto od=new_geom(64*4*16*2);
    auto cell_size=1*zoom;
    auto t=16;auto h=t/2;
    for(int x=0;x<t;x++)for(int y=0;y<t;y++)
    {
      auto c=((y*255/t)<<16)+((x*255/t)<<8);
      auto a=limit255(255-sqr(sqrmag(x-h,y-h))*255/sqr(h*h));
      c=(0<<16)+(a<<8)+0;
      od.color=(a<<24)+c;
      od.add_wo(od.GenGeomQuad(cell_size,cell_size),add(sub(mpos,vec2i(h*cell_size,h*cell_size)),mul(vec2i(x,y),cell_size)));
    }
    return od;
  }
  qap_mesh get_grid(vec2i mpos,int zoom)
  {
    t_dev dev;
    dev.p=get_int(g_mem_addr());
    if(!dev.read_int())
    {
      int dev_p=dev.p;
      dev.write(gen_grid(mpos,zoom));
      int size=dev.p-dev_p;
      set_int(dev_p-1,size);
      dev.p=dev_p;
    }
    return dev.read_geom();
  }
  vector_vec2i get_arr(vec2i mpos,int zoom)
  {
    t_dev dev;
    dev.p=get_int(g_arr_addr());
    if(!dev.read_int())
    {
      /*int dev_p=dev.p;
      dev.write(get_points(mpos.x,mpos.y,zoom));
      int size=dev.p-dev_p;
      set_int(dev_p-1,size);
      dev.p=dev_p;*/
    }
    return dev.read_vector_vec2i();
  }
  int f_const_half_pi(){return 1070141403;}  // ~1.5707963f
  int f_const_pi2(){return 1086918619;}    // ~6.2831853f

  vec3f f_add3(vec3f a,vec3f b){
    return vec3f(fadd(a.x,b.x),fadd(a.y,b.y),fadd(a.z,b.z));
  }

  // Поворот вокруг Y, затем сдвиг на center
  vec3f xform_pos_y(vec3f local,int angle,vec3f center){
    int c=fcos(angle);
    int s=fsin(angle);
    int rx=fsub(fmul(local.x,c),fmul(local.z,s));
    int rz=fadd(fmul(local.x,s),fmul(local.z,c));
    return f_add3(vec3f(rx,local.y,rz),center);
  }
// ============================================================
//  ORBITAL FOUNDRY — расширения
// ============================================================

// ---- float-константы (биты IEEE754) ----


// ---- дополнительные float-операции через __asm ----
int fhypot(int a,int b){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_hypot(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fatan2(int y,int x){
  int r=0;
  __asm("mov(eax,param_y);f_mov(xmm0,eax);mov(eax,param_x);f_mov(xmm1,eax);f_atan2(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fpow(int a,int b){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_pow(xmm0,xmm0,xmm1);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fabs(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_abs(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int ffloor(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_floor(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fround(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_round(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fexp(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_exp(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int flog(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_log(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fatan(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_atan(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int facos(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_acos(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}
int fasin(int a){
  int r=0;
  __asm("mov(eax,param_a);f_mov(xmm0,eax);f_asin(xmm0,xmm0);f_mov(eax,xmm0);mov(var_r,eax);");
  return r;
}

// ---- float-сравнения (возвращают int 0/1) ----
int fgt(int a,int b){int r=0;__asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_cmpgt(eax,xmm0,xmm1);mov(var_r,eax);");return r;}
int flt(int a,int b){int r=0;__asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_cmplt(eax,xmm0,xmm1);mov(var_r,eax);");return r;}
int feq(int a,int b){int r=0;__asm("mov(eax,param_a);f_mov(xmm0,eax);mov(eax,param_b);f_mov(xmm1,eax);f_cmpeq(eax,xmm0,xmm1);mov(var_r,eax);");return r;}

// ---- float lerp ----
int flerp(int a,int b,int t){
  return fadd(a,fmul(t,fsub(b,a)));
}

// ---- векторные хелперы ----
vec3f fvec_scale(vec3f v,int s){ return vec3f(fmul(v.x,s),fmul(v.y,s),fmul(v.z,s)); }
vec3f fvec_add(vec3f a,vec3f b){ return f_add3(a,b); }
vec3f fvec_sub(vec3f a,vec3f b){ return fsub3(a,b); }
int   fvec_len(vec3f v){ return fsqrt(fdot3(v,v)); }

// Поворот вокруг X
vec3f xform_pos_x(vec3f local,int angle,vec3f center){
  int c=fcos(angle); int s=fsin(angle);
  int ry=fsub(fmul(local.y,c),fmul(local.z,s));
  int rz=fadd(fmul(local.y,s),fmul(local.z,c));
  return f_add3(vec3f(local.x,ry,rz),center);
}
// Поворот вокруг Z
vec3f xform_pos_z(vec3f local,int angle,vec3f center){
  int c=fcos(angle); int s=fsin(angle);
  int rx=fsub(fmul(local.x,c),fmul(local.y,s));
  int ry=fadd(fmul(local.x,s),fmul(local.y,c));
  return f_add3(vec3f(rx,ry,local.z),center);
}
// Полный поворот: Y -> X -> Z+сдвиг
vec3f xform_pos_yxz(vec3f local,int ay,int ax,int az,vec3f center){
  vec3f p=local;
  { int c=fcos(ay); int s=fsin(ay);
    p=vec3f(fsub(fmul(p.x,c),fmul(p.z,s)), p.y, fadd(fmul(p.x,s),fmul(p.z,c))); }
  { int c=fcos(ax); int s=fsin(ax);
    p=vec3f(p.x, fsub(fmul(p.y,c),fmul(p.z,s)), fadd(fmul(p.y,s),fmul(p.z,c))); }
  { int c=fcos(az); int s=fsin(az);
    p=vec3f(fsub(fmul(p.x,c),fmul(p.y,s)), fadd(fmul(p.x,s),fmul(p.y,c)), p.z); }
  return f_add3(p,center);
}

// ============================================================
//  Процедурные примитивы
// ============================================================

// Тор (кольцо) в плоскости XZ, ось Y. R — большой радиус, r — малый, seg — сегментов по кругу, tube — по трубке.


// ============================================================
//  Сцена
// ============================================================

struct t_scene_state{
  int frame;      // счётчик кадров
  int time_bits;  // время в float-битах (сек)
  vec3f cam_pos;
  int yaw; int pitch;
};

int g_scene_addr(){return 1024*(64+7)+40;}

t_scene_state load_scene(){
  int base=g_scene_addr();
  t_scene_state s;
  if(!get_int(base+0)){
    s.frame=0;
    s.time_bits=fconst_0();
    set_int(base+0,1);
    set_int(base+1,0);
    set_int(base+2,s.time_bits);
    return s;
  }
  s.frame=get_int(base+1);
  s.time_bits=get_int(base+2);
  return s;
}

int save_scene(t_scene_state s){
  int base=g_scene_addr();
  set_int(base+1,s.frame);
  set_int(base+2,s.time_bits);
  return 0;
}

// ============================================================
//  Главная функция рендера
// ============================================================

t_mem cr_test(t_input inp)
{
  auto mbLeft=257;auto mbRight=258;auto mbMiddle=259;
  auto zoom=4;
  vec2i mpos=mul(inp.mpos,zoom);

  qap_mesh od=new_geom(256);
  od.color=(255<<24)+(128<<8);

  // --- FPS камера ---
  t_fps_cam cam=update_fps_cam(inp);

  // --- состояние сцены ---
  t_scene_state st=load_scene();
  st.frame++;
  // dt ~ 1/60 сек
  st.time_bits=fadd(st.time_bits, 1008981770); // ~0.0166f
  save_scene(st);

  int T=st.time_bits;

  // --- свет: два источника движутся по орбитам ---
  int light_ang0=fmul(T, 1048576000); // ~0.25 рад/с
  int light_ang1=fadd(fmul(T, 1069547520), fconst_pi()); // ~0.5 рад/с+PI

  t_light3f l0;
  l0.pos=vec3f(
    fmul(fconst_6(), fcos(light_ang0)),
    fadd(fconst_4(), fmul(fconst_3(), fsin(fmul(T, 1069547520)))),
    fmul(fconst_6(), fsin(light_ang0))
  );
  // тёплый оранжевый
  l0.color=vec3f(fconst_1(), fconst_075(), fconst_025());
  l0.intensity=fconst_1();

  t_light3f l1;
  l1.pos=vec3f(
    fmul(fconst_5(), fcos(light_ang1)),
    fadd(fneg(fconst_2()), fmul(fconst_4(), fcos(fmul(T, 1008981770)))),
    fmul(fconst_5(), fsin(light_ang1))
  );
  // холодный синий
  l1.color=vec3f(fconst_025(), fconst_05(), fconst_1());
  l1.intensity=fconst_1();

  int ambient=1045220557; // ~0.15f

  // --- 3D сцена ---
  qap_geom3f g3;
  g3.version=52;
  g3.color=4291348680;

  // камера
  vec3f eye=vec3f(cam.x,cam.y,cam.z);
  int cp=fcos(cam.pitch);
  vec3f dir=vec3f(fmul(fsin(cam.yaw),cp), fsin(cam.pitch), fmul(fcos(cam.yaw),cp));
  vec3f at=f_add3(eye,dir);
  vec3f up=vec3f(fconst_0(),fconst_1(),fconst_0());
  g3.our_mats.view=mat4_look_at_lh(eye,at,up);

  int fovy=fdiv(fmul(fconst_pi(),fconst_70()),fconst_180());
  int aspect=fdiv(ffrom_int(8),ffrom_int(5));
  g3.our_mats.proj=mat4_perspective_fov_lh(fovy,aspect,fconst_zn(),ffrom_int(64));
  g3.our_mats.world=mat4_identity();

  // ---- резервы ----
  g3.VA.reserve(4096*16);
  g3.IA.reserve(8192*16);

  // ============ 1. Центральный тор (кольцо станции) ============
  {
    int ring_ang=fmul(T, 1048576000); // медленно вращается
    int R=ffrom_int(3);
    int r=fmul(fconst_025(),fconst_1()); // 0.25
    g3.add_torus3f( vec3f(fconst_0(),fconst_0(),fconst_0()),
                R, r, ring_ang, 48, 12, 4294940672); // оранжевый металл
  }

  // ============ 2. Второе кольцо (перпендикулярное, пульсирует) ============
  {
    int pulse=fadd(fconst_025(), fmul(fconst_025(), fsin(fmul(T, fconst_3()))));
    int R2=fadd(ffrom_int(2), pulse);
    int r2=fmul(fconst_0125(), fconst_1());
    // повернём на 90° вокруг X
    int base=g3.VA.n;
    g3.add_torus3f(vec3f(fconst_0(),fconst_0(),fconst_0()),
                R2, r2, fmul(T, 1069547520), 32, 8, 4286578688); // голубой
    // повернём все новые вершины на 90° вокруг X
    for(int i=base;i<g3.VA.n;i++){
      qap_vertex3f v=g3.VA.at(i);
      v.pos=xform_pos_x(v.pos, fconst_pi_half(), vec3f(fconst_0(),fconst_0(),fconst_0()));
      g3.VA.set_at(i,v);
    }
  }

  // ============ 3. Центральное ядро (октаэдр, пульсирует) ============
  {
    int pulse=fadd(fconst_075(), fmul(fconst_025(), fsin(fmul(T, fconst_4()))));
    int s=fmul(fconst_1(), pulse);
    g3.add_octa3f( vec3f(fconst_0(),fconst_0(),fconst_0()),
               s, fmul(T, 1048576000), 4294967295); // белый
  }

  // ============ 4. Орбитальные кристаллы (8 штук) ============
  for(int i=0;i<8;i++){
    int a=fadd(fmul(ffrom_int(i), fdiv(fconst_tau(),ffrom_int(8))),
               fmul(T, 1048576000));
    int rad=fconst_5();
    vec3f pos=vec3f(fmul(rad,fcos(a)), fmul(fconst_1(),fsin(fmul(T, fconst_3()))), fmul(rad,fsin(a)));
    //int col=(i&1)? 4278255615 : 4294959104; // cyan / magenta
    int col=4294959104;
    if(i&1)col=4278255615;
    g3.add_octa3f( pos, fconst_025(), fmul(a, fconst_2()), col);
  }

  // ============ 5. Солнечные панели (4 штуки на кольце) ============
  for(int i=0;i<4;i++){
    int a=fadd(fmul(ffrom_int(i), fconst_pi_half()),
               fmul(T, 1048576000));
    int rad=ffrom_int(4);
    vec3f pos=vec3f(fmul(rad,fcos(a)), fconst_0(), fmul(rad,fsin(a)));
    // панель ориентирована радиально
    g3.add_panel3f( pos, fconst_4(), fconst_025(), fconst_1(),
                a, fconst_0(), fmul(T, 1048576000), 4278190335); // синий
  }

  // ============ 6. Сетка-пол (3D) ============
  {
    int grid_y=fneg(ffrom_int(3));
    int size=10;
    int cell=fconst_1();
    int col=4286611584; // серый
    int base=g3.VA.n;
    for(int ix=-size;ix<size;ix++){
      for(int iz=-size;iz<size;iz++){
        int x0=fmul(ffrom_int(ix),cell);
        int x1=fmul(ffrom_int(ix+1),cell);
        int z0=fmul(ffrom_int(iz),cell);
        int z1=fmul(ffrom_int(iz+1),cell);
        int v=base+(ix+size)*2*size*4+(iz+size)*4;
        g3.VA.add(vec3f(x0,grid_y,z0),col);
        g3.VA.add(vec3f(x1,grid_y,z0),col);
        g3.VA.add(vec3f(x1,grid_y,z1),col);
        g3.VA.add(vec3f(x0,grid_y,z1),col);
        g3.IA.push_idx3(v,  v+2,v+1);
        g3.IA.push_idx3(v,  v+3,v+2);
      }
    }
  }

  // ============ 7. Освещение ============
  //g3.apply_vertex_lighting(l0,l1,ambient);
  g3.use_lights=1;
  g3.lights.reserve(2);
  g3.lights.add(l0);
  g3.lights.add(l1);
  g3.ambient=ambient;
  // ============ 8. HUD ============
  g3.geom2i=od;
  g3.cursor.rawinput=0;
  g3.cursor.hide=0;
  if(inp.kb_on_down('H')){
    g3.cursor.setpos=1;g3.cursor.newpos=vec2i(0,0);
    g3.cursor.rawinput=1;g3.cursor.hide=0;
  }

  // --- сериализация ---
  t_mem mem;
  mem.ptr=alloc(1024*1024);
  t_dev out;
  out.p=mem.ptr;
  // HUD: показываем счётчик кадров и позицию камеры
  int hud_val=st.frame;
  out.write(g3, pack_test_msg(hud_val));
  mem.size=out.p-mem.ptr;
  return mem;
}
int main(int ptr)
{
  set_int(g_ptr_addr(),0);
  set_int(g_mem_addr(),alloc(1024*512));
  set_int(g_arr_addr(),alloc(1024*16));
  t_input inp;t_dev dev;dev.p=ptr;
  inp.mpos=dev.read_vec2i();
  inp.zDelta=dev.read_int();
  inp.kb_down=dev.read_vector_int();
  inp.kb_changed=dev.read_vector_int();
  inp.acc_mpos=dev.read_vec2i();inp.acc_mpos=inp.mpos;
  inp.sm_wh=dev.read_vec2i();
  inp.viewport.pos=dev.read_vec2i();
  inp.viewport.size=dev.read_vec2i();
  t_mem out=cr_test(inp);
  setebx(out.size);
  __asm("mov(ecx,1);");
  return out.ptr;
}
}