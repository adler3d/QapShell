{
  int g_ptr_addr(){return 1024*(64+7);}
  int alloc(int size){
    int a=g_ptr_addr();
    int p=get_int(a);
    if(!p)p=1024*(64+8);
    set_int(a,p+size);
    return p;
  }
  int get_int(int addr){
    int out=0;
    __asm("mov(eax,param_addr);mov(var_out,ptr[eax]);");
    return out;
  }
  int set_int(int addr,int v){
    __asm("mov(eax,param_addr);mov(ptr[eax],param_v);");
    return addr+1;
  }
  int hypot(int x,int y){int out=0;__asm("mov(eax,param_x);mov(ebx,param_y);hypot(eax,ebx);mov(var_out,eax);");return out;}
  int sqrt(int v){int out=0;__asm("sqrt(eax,param_v);mov(var_out,eax);");return out;}
  int sys_read(int addr,int max_len){
    int out=0;__asm("mov(eax,param_addr);mov(ebx,param_max_len);mov(err,31456);mov(var_out,eax);");return out;
  }
  int sys_write(int addr,int len){
    int out=0;__asm("mov(eax,param_addr);mov(ebx,param_len);mov(err,31457);mov(var_out,eax);");return out;
  }

  struct t_pod_vector{
    int p;int n;int cap;int elem_size;
    int addr_at(int id){return p+elem_size*id;}
  };
  struct vector_qap_msg_ptr{int p;};
  struct vector_qap_msg{
    t_pod_vector v;
    int reserve(int size){
      __asm("MOV_EDX_SIZEOF(\"qap_msg\");mov(field_v[\"elem_size\"],edx);");
      v.p=alloc(size*v.elem_size);
    }
    /*int add(qap_msg_ptr src_ptr){
      int src=src_ptr.p;
      __asm("lea(edi,field_v);mov(esi,var_src);mov(err,-1031456);");
      return 0;
    }*/
    qap_msg at(int id){
      int addr=addr_at(id);
      __asm("MOV_EDX_SIZEOF(\"qap_msg\");");
      __asm("mov(esi,var_addr);");
      __asm("mov(edi,result);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
    void add(qap_msg src){
      int addr=addr_at(v.n);
      __asm("MOV_EDX_SIZEOF(\"qap_msg\");");
      __asm("mov(edi,var_addr);");
      __asm("lea(esi,param_src);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
      v.n++;
    }
    void add(vector_qap_msg src){
      for(int i=0;i<src.v.n;i++)add(src.at(i));
    }
    int int_at(int id){
      int addr=addr_at(id);
      return get_int(addr);
      /*
      __asm("MOV_EDX_SIZEOF(\"qap_msg\");");
      __asm("mov(esi,var_addr);");
      __asm("lea(edi,result);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");*/
    }
    int addr_at(int id){return v.p+v.elem_size*id;}
    int get_ecx(){int ecx;__asm("mov(var_ecx,ecx);");return ecx;}
    void go(t_save_dev_ptr ptr){
      int p=v.p;
      __asm("pushlea(field_v[\"n\"]);");
      __asm("mov(ecx,param_ptr[\"p\"]);");
      __asm("call(\"func_t_save_dev::use(int_ptr)\");");
      __asm("inc(esp);");
      __asm("mov(ecx,this_ptr);");
      for(int i=0;i<v.n;i++){
        __asm("push(var_p);");
        __asm("mov(ecx,param_ptr[\"p\"]);");
        __asm("call(\"func_t_save_dev::use(qap_msg_ptr)\");");
        __asm("inc(esp);");
        __asm("mov(ecx,this_ptr);");
        p+=v.elem_size;
      }
    }
  };
  struct vector_int_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("int"));
  struct vector_t_light3f_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("t_light3f"));
  struct vector_qap_vertex_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("qap_vertex"));
  struct vector_qap_vertex3f_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("qap_vertex3f"));
  struct vector_qap_geom3f_sobj_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("qap_geom3f_sobj"));
  struct vector_qap_geom3f_dobj_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("qap_geom3f_dobj"));
  struct vector_qap_geom3f_sobjm_ptr{int p;};
  __emit(vector_qap_msg.to_string().split("qap_msg").join("qap_geom3f_sobjm"));
  struct mat4{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int m00;int m01;int m02;int m03;
    int m10;int m11;int m12;int m13;
    int m20;int m21;int m22;int m23;
    int m30;int m31;int m32;int m33;
    int get_ecx(){int ecx;__asm("mov(var_ecx,ecx);");return ecx;}
  }
  struct vec2i{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int x;int y;
    int mag(){return hypot(x,y);}
    int get_ecx(){int ecx;__asm("mov(var_ecx,ecx);");return ecx;}
  };
  vec2i vec2i(int x,int y){vec2i tmp;tmp.x=x;tmp.y=y;return tmp;};
  int add(int addr,int v){return set_int(addr,v);}
  int hypot(vec2i v){return hypot(v.x,v.y);}
  vec2i sub(vec2i a,vec2i b){return vec2i(a.x-b.x,a.y-b.y);}
  vec2i add(vec2i a,vec2i b){return vec2i(a.x+b.x,a.y+b.y);}
  vec2i mul(vec2i a,int k){return vec2i(a.x*k,a.y*k);}
  vec2i div(vec2i a,int k){return vec2i(a.x/k,a.y/k);}
  int QapAssert(int cond){if(!cond){__asm("label(\"Run-time error!\");mov(err,-1);");};}
  int QapAssert(int A,int B){if(A!=B){__asm("label(\"Run-time error!\");mov(err,-1);");};}
  int min(int a,int b){if(a<b)return a;return b;}
  int max(int a,int b){if(a>b)return a;return b;}
  int clamp(int low,int top,int value){return min(max(low,value),top);}
  struct t_quad{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    vec2i pos;
    vec2i size;
  };
  struct vec3f_ptr{int p;};
  struct vec3f{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int x;int y;int z;
    //flat_copy_to_addr
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"vec3f\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  vec3f vec3f(int x,int y,int z){vec3f t;t.x=x;t.y=y;t.z=z;return t;}
  struct qap_vertex3f_ptr{int p;};
  struct qap_vertex3f{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    vec3f pos;
    int color;
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_vertex3f\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct t_light3f_ptr{int p;};
  struct t_light3f{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    vec3f pos;
    vec3f color;     // RGB в f_* битах (0..1+)
    int intensity;   // f_* бит
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"t_light3f\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct qap_geom3f_sobj_ptr{int p;};
  struct qap_geom3f_sobj{
    // >: compiler this struct is not POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int sobj_id;
    vector_qap_vertex3f VA;
    vector_int IA;
    int shared;
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_geom3f_sobj\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct qap_geom3f_dobj_ptr{int p;};
  struct qap_geom3f_dobj{
    // >: compiler this struct is not POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int dobj_id;
    vector_qap_vertex3f VA;
    vector_int IA;
    int keep_geom;
    mat4 mat;
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_geom3f_dobj\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct qap_geom3f_sobjm_ptr{int p;};
  struct qap_geom3f_sobjm{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int sobjm_id;
    int sobj_id;
    int color;
    int need_use_color;
    int need_kill;
    mat4 mat;
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_geom3f_sobjm\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  int g_itos_addr(){return 1024*(64+7)+1;}
  int g_putc_addr(){return 1024*(64+7)+1+16*2*2+1;}
  struct string_ptr{int p;};
  struct string{
    int p;
    int n;
    int cap;
    int reserve(int c){if(c==cap)return 0;p=alloc(c);n=0;cap=c;return 0;}
    int push(int ch){if(n>=cap)return -1;set_int(p+n,ch);n++;return 0;}
    int at(int i){if(i<0||i>=n)return 0;return get_int(p+i);}
    int set_at(int i,int ch){if(i<0||i>=n)return -1;set_int(p+i,ch);return 0;}
    int consume(int k){if(k<=0)return 0;if(k>=n){n=0;return 0;}for(int i=k;i<n;i++)set_int(p+(i-k),get_int(p+i));n-=k;return 0;}
    int append_from_stdin(){if(n>=cap)return 0;int got=sys_read(p+n,cap-n);if(got>0)n+=got;return got;}
    int write_to_stdout(){if(n)return sys_write(p,n);return 0;}
    int read_from_stdin(){n=sys_read(p,cap);return n;}
    void go(t_save_dev_ptr ptr){
      __asm("pushlea(field_n);");
      __asm("mov(ecx,param_ptr[\"p\"]);");
      __asm("call(\"func_t_save_dev::use(int_ptr)\");");
      __asm("inc(esp);");
      __asm("mov(ecx,this_ptr);");
      int pcur=p;
      for(int i=0;i<n;i++){
        __asm("push(var_pcur);");
        __asm("mov(ecx,param_ptr[\"p\"]);");
        __asm("call(\"func_t_save_dev::use(int_ptr)\");");
        __asm("inc(esp);");
        __asm("mov(ecx,this_ptr);");
        pcur++;
      }
    }
  };
  int putc(int ch){int tmp=g_putc_addr();set_int(tmp,ch);return sys_write(tmp,1);}
  int print(string s){return s.write_to_stdout();}
  string IToS(int v){
    string s;
    s.p=g_itos_addr();s.n=0;s.cap=16;
    if(v==0){s.push('0');return s;}
    int neg=0;
    if(v<0){neg=1;v=-v;}
    int tmp=g_itos_addr()+16;
    int len=0;
    for(;v>0;){int d=v-(v/10)*10;set_int(tmp+len,'0'+d);len++;v=v/10;}
    if(neg)s.push('-');
    for(int i=len-1;i>=0;i--)s.push(get_int(tmp+i));
    return s;
  }
  int print(int v){
    return print(IToS(v));
  }
  struct t_dev_ptr{int p=0;};
  t_dev_ptr t_dev_ptr(int p){t_dev_ptr ptr;ptr.p=p;return ptr;}
  
  struct t_dev_v2{
    int p;int n;int cap;
    t_dev_ptr get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_dev_ptr(ecx);}
  };
  struct t_save_dev_ptr{int p;};
  t_save_dev_ptr t_save_dev_ptr(int p){t_save_dev_ptr ptr;ptr.p=p;return ptr;}
  
  struct qap_msg_ptr{int p;};
  struct qap_msg{
    // >: compiler this struct is not POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int color=4278190080;
    vec2i pos;
    string text;
    //flat_copy_to_addr
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_msg\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct TOurMatrics_ptr{int p;};
  struct TOurMatrics{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    mat4 proj;
    mat4 world;
    mat4 view;
  };
  struct qap_vertex_ptr{int p;};
  struct qap_vertex{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int color;
    vec2i pos;
    void pod_copy_to(int addr){
      __asm("MOV_EDX_SIZEOF(\"qap_vertex\");");
      __asm("mov(edi,param_addr);");
      __asm("mov(esi,ecx);");
      __asm("mov(ecx,edx);");
      __asm("rep_movsd_inc();");
      __asm("mov(ecx,this_ptr);");
    }
  };
  struct qap_mesh_ptr{int p;};
  struct qap_mesh{
    // >: compiler this struct is not POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    vector_qap_vertex VA;
    vector_int IA;
  }
  struct qap_cursor_ptr{int p;};
  struct qap_cursor{
    // >: compiler this struct is POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int hide=0;
    int setpos=0;
    vec2i newpos;
    int rawinput=0;
  };
  struct qap_geom3f_ptr{int p;};
  struct qap_geom3f{
    // >: compiler this struct is not POD
    // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
    int version=75;
    int color=4291348680;//0xffc8c8c8;
    TOurMatrics our_mats;
    vector_qap_vertex3f VA;
    vector_int IA;
    vector_qap_msg msgs;
    qap_mesh geom2i;
    qap_cursor cursor;
    vector_t_light3f lights;
    int use_lights=0;
    int ambient=1056964608;
    vector_qap_geom3f_sobj update_sobjs;
    vector_qap_geom3f_dobj update_dobjs;
    vector_qap_geom3f_sobjm update_sobjms;
  };
  struct int_ptr{int p;};
  struct vec2i_ptr{int p;};
  struct mat4_ptr{int p;};
  struct t_save_dev{
    t_dev_v2 dev;
    //void use(ptr_to_vector{T} ptr){}
    void use(int_ptr v){
      //set_int(dev.p+dev.n,*v);
      __asm("mov(edi,field_dev[\"p\"]);");
      __asm("add(edi,field_dev[\"n\"]);");
      __asm("mov(esi,param_v[\"p\"]);");
      __asm("movsd_inc();");
      dev.n++;
    }
    void use(vec2i_ptr v){
      __call_v_go_with_sd();
      /*__asm("push(ecx);");
      __asm("mov(ecx,param_v[\"p\"]);");
      __asm("call(\"func_vec2i::go(t_save_dev_ptr)\");");
      __asm("pop(ecx);");*/
      //__asm("mov(edi,field_dev[\"p\"]);");
      //__asm("add(edi,field_dev[\"n\"]);");
      //__asm("mov(esi,param_v[\"p\"]);");
      //__asm("push(ecx);");
      //__asm("mov(ecx,2);");
      //__asm("rep_movsd_inc();");
      //__asm("pop(ecx);");
      //dev.n+=2;
    }
    void use(qap_cursor_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_msg_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_msg_ptr v){
      __call_v_go_with_sd();
    }
    void use(string_ptr v){
      __call_v_go_with_sd();
    }
    void use(mat4_ptr v){
      __call_v_go_with_sd();
    }
    void use(TOurMatrics_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_vertex_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_mesh_ptr v){
      __call_v_go_with_sd();
    }
    void use(vec3f_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_vertex3f_ptr v){
      __call_v_go_with_sd();
    }
    void use(t_light3f_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_geom3f_sobj_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_geom3f_dobj_ptr v){
      __call_v_go_with_sd();
    }
    void use(qap_geom3f_sobjm_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_int_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_vertex3f_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_t_light3f_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_geom3f_sobj_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_geom3f_dobj_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_geom3f_sobjm_ptr v){
      __call_v_go_with_sd();
    }
    void use(vector_qap_vertex_ptr v){
      __call_v_go_with_sd();
    }
    t_save_dev_ptr get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_save_dev_ptr(ecx);}
  };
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
  int fcpi(){return 1078530011;}       // 3.14159265f
  int fc0(){return 0;}                 // 0.0f
  int fc1(){return 1065353216;}        // 1.0f
  int fcneg1(){return -1082130432;}     // -1.0f
  int fchalf(){return 1056964608;}      // 0.5f
  int fc2(){return 1073741824;}         // 2.0f
  int fc180(){return 1127481344;}       // 180.0f
  int fc70(){return 1116471296;}        // 70.0f
  int fc64(){return 1115684864;}        // 64.0f
  int fczn(){return 1015021568;}        // 1.0f / 64.0f
  int fcneg5(){return -1069547520;}     // -5.0f

  int fcneg2(){return -1073741824;}   // -2.0f
  int fc3(){return 1077936128;}       // 3.0f
  int fc4(){return 1082130432;}       // 4.0f
  int fc5(){return 1084227584;}       // 5.0f
  int fc6(){return 1086324736;}       // 6.0f
  int fc8(){return 1090519040;}       // 8.0f
  int fc10(){return 1092616192;}      // 10.0f
  int fc05(){return 1056964608;}     // 0.5f
  int fc025(){return 1048576000;}     // 0.25f
  int fc075(){return 1061158912;}     // 0.75f
  int fc0125(){return 1040187392;}    // 0.125f
  int fcpi_half(){return 1070141403;} // 1.5707963f
  int fctau(){return 1086918619;}     // 6.2831853f
  int fhalf(){return 1056964608;}     // 0.5f
  int fneg_half(){return -1090519040;} // -0.5f

  int fcneg05(){return -1090519040;}
  int fcneg025(){return -1082130432;}

  int fc1f(){return 1065353216;}
  int fcneg1f(){return -1082130432;}
  int fcpi4(){return 1056964608;}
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
  int fneg(int a){return fsub(fc0(),a);}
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
  vec3f rot_y_vec3(vec3f v,int angle){
    int c=fcos(angle);
    int s=fsin(angle);
    int nx=fsub(fmul(v.x,c),fmul(v.z,s));
    int nz=fadd(fmul(v.x,s),fmul(v.z,c));
    return vec3f(nx,v.y,nz);
  }
  vec3f add(vec3f a,vec3f b){
    return vec3f(fadd(a.x,b.x),fadd(a.y,b.y),fadd(a.z,b.z));
  }
  vec3f add_vec3(vec3f a,vec3f b){
    return vec3f(fadd(a.x,b.x),fadd(a.y,b.y),fadd(a.z,b.z));
  }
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
  int g_cam_addr(){return 1024*(64+7)+32;}

  struct t_fps_cam{
    int x; int y; int z; // float-биты
    int yaw; int pitch;  // радианы в float-битах
    int godmode;         // 1=свободный полёт (3D), 0=горизонтальная плоскость (XZ)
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
  
  mat4 mat4_identity(){
    int z=fc0();int o=fc1();
    mat4 m;
    m.m00=o;m.m01=z;m.m02=z;m.m03=z;
    m.m10=z;m.m11=o;m.m12=z;m.m13=z;
    m.m20=z;m.m21=z;m.m22=o;m.m23=z;
    m.m30=z;m.m31=z;m.m32=z;m.m33=o;
    return m;
  }

  mat4 mat4_rot_y(int angle){
    int c=fcos(angle);int s=fsin(angle);
    int z=fc0();int o=fc1();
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
    int z=fc0();int o=fc1();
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
    int yScale=fdiv(fc1(),ftan(fmul(fovy,fchalf())));
    int xScale=fdiv(yScale,aspect);
    int dz=fsub(zf,zn);
    int zq=fdiv(zf,dz);
    int tz=fneg(fdiv(fmul(zn,zf),dz));
    int z=fc0();int o=fc1();
    mat4 m;
    m.m00=xScale;m.m01=z;     m.m02=z;  m.m03=z;
    m.m10=z;     m.m11=yScale;m.m12=z;  m.m13=z;
    m.m20=z;     m.m21=z;     m.m22=zq; m.m23=o;
    m.m30=z;     m.m31=z;     m.m32=tz; m.m33=z;
    return m;
  }
  
/*
  t_fps_cam load_cam(){
    int base=g_cam_addr();
    t_fps_cam c;
    if(!get_int(base+0)){
      c.x=fc0();
      c.y=ffrom_int(2);
      c.z=fneg(ffrom_int(8));
      c.yaw=fc0();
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
  }*/
  int CatmullRomEx(int p1,int p2,int p3,int p4,int t,int z){
    int a=p2;
    int b=p3-p1;
    int c=2*p1-5*p2+4*p3-p4;
    int d=3*(p2-p3)+p4-p1;
    d=(d*t)/z;
    d+=c;
    d=(d*t)/z;
    d+=b;
    d=(d*t)/z;
    return a+d/2;
  }
  vec2i VCatmullRom(vec2i a_,vec2i b,vec2i c,vec2i d_,int t,int z)
  {
    vec2i a=a_;vec2i d=d_;
    int m=hypot(sub(b,c));
    {
      vec2i v=sub(a,b);
      int D=hypot(v);
      if(D)
      {
        a=add(b,div(mul(v,m),D));
      }
    }
    {
      vec2i v=sub(d,c);
      int D=hypot(v);
      if(D)
      {
        d=add(c,div(mul(v,m),D));
      }
    }
    return vec2i(
      CatmullRomEx(a.x,b.x,c.x,d.x,t,z),
      CatmullRomEx(a.y,b.y,c.y,d.y,t,z)
    );
  }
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
    int CatmullRom(vector_vec2i arr,int id){
      QapAssert(arr.n>=2);
      int n=arr.n;
      vec2i a=arr.at(clamp(0,n-1,id-1));
      vec2i b=arr.at(clamp(0,n-1,id+0));
      vec2i c=arr.at(clamp(0,n-1,id+1));
      vec2i d=arr.at(clamp(0,n-1,id+2));
      int point_count=hypot(sub(b,c))/32;int z=point_count;
      for(int i=0;i<point_count;i++)
      {
        int t=(i*z)/point_count;
        add(VCatmullRom(a,b,c,d,t,z));
      }
      add(VCatmullRom(a,b,c,d,z,z));
      return p;
    }
  };
  struct t_out_dev{
    vector_qap_vertex VA;
    vector_int IA;
    int color;
    void AddTris(int a,int b,int c){IA.add(a);IA.add(b);IA.add(c);}
    void AddVertex(qap_vertex qv){VA.add(qv);}
    void AddVertex(int x,int y){
      qap_vertex v;
      v.color=color;
      v.pos=vec2i(x,y);
      VA.add(v);
    }
    void AddVertex(vec2i pos){
      qap_vertex v;
      v.color=color;
      v.pos=pos;
      VA.add(v);
    }
    int AddVertexAndRetVID(vec2i pos){
      qap_vertex v;
      v.color=color;
      v.pos=pos;
      VA.add(v);
      return VA.v.n-1;
    }
    int add(t_out_dev geom)
    {
      QapAssert(0==geom.IA.v.n%3);
      for(int i=0;i<geom.IA.v.n;i++)IA.add(VA.v.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.v.n);
      VA.add(geom.VA);
      return 0;
    }/*
    int add_wo(t_out_dev geom,vec2i offset)
    {
      QapAssert(0==geom.IA.v.n%3);
      int vpos=VA.v.n;
      for(int i=0;i<geom.VA.v.n;i++){auto tmp=geom.VA.at(i);tmp.pos=add(tmp.pos,offset);VA.add(tmp);}
      for(int i=0;i<geom.IA.v.n;i++)IA.add(vpos+geom.IA.at(i));
      return 0;
    }
    int add_with_offset(t_out_dev geom,vec2i offset)
    {
      QapAssert(VA.v.n<1024*16*4);
      QapAssert(0==geom.IA.v.n%3);
      for(int i=0;i<geom.IA.v.n;i++)IA.add(VA.v.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.v.n);
      VA.add_with_offset(geom.VA,offset);
      return 0;
    }
    int add_with_color(t_out_dev geom,vec2i offset)
    {
      QapAssert(VA.v.n<1024*16*4);
      QapAssert(0==geom.IA.v.n%3);
      for(int i=0;i<geom.IA.v.n;i++)IA.add(VA.v.n+geom.IA.at(i));
      //IA.add_mega_fast(geom.IA,VA.v.n);
      VA.add_with_color(geom.VA,color,offset);
      return 0;
    }
    int add_wc(t_out_dev geom,vec2i offset)
    {
      QapAssert(0==geom.IA.v.n%3);
      int vpos=VA.v.n;
      for(int i=0;i<geom.VA.v.n;i++){auto tmp=geom.VA.at(i);tmp.color=color;tmp.pos=add(tmp.pos,offset);VA.add(tmp);}
      for(int i=0;i<geom.IA.v.n;i++)IA.add(vpos+geom.IA.at(i));
      return 0;
    }*/
    t_out_dev GenGeomQuad(int w,int h){return GenGeomQuad(0,0,w,h);}
    t_out_dev GenGeomQuad(vec2i p,int w,int h){return GenGeomQuad(p.x,p.y,w,h);}
    t_out_dev GenGeomQuad(int x,int y,int w,int h)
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
    t_out_dev GenGeomLine(vec2i a,vec2i b,int hls){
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
  t_out_dev new_geom(int n)
  {
    t_out_dev tmp;
    tmp.color=255<<24;
    tmp.VA.reserve(4*n);
    tmp.IA.reserve(6*n);
    return tmp;
  }
  int set_vec2i(int addr,vec2i v){set_int(addr,v.x);set_int(addr+1,v.y);return 0;}
  vector_vec2i get_points(int mposx,int mposy,int zoom){
    auto a=mul(vec2i(450, 50),zoom);
    auto b=mul(vec2i(650,150),zoom); b.x=mposx; b.y=mposy;
    auto c=mul(vec2i(300,500),zoom);
    auto d=mul(vec2i(390,550),zoom);
    vector_vec2i arr;arr.p=alloc(1024);arr.n=0;
    {
      arr.add(vec2i(0,0));
      arr.add(a);
      arr.add(b);
      arr.add(c);
      arr.add(d);
      arr.add(mul(vec2i(450,550),zoom));
    }
    {vec2i sum;for(int i=0;i<arr.n;i++)if(i!=2)sum=add(sum,arr.at(i));sum=div(sum,arr.n);
    for(int i=0;i<arr.n;i++)if(i!=2)set_vec2i(arr.addr_at(i),sub(arr.at(i),sum));}
    return arr;
  }
  t_out_dev GenGeomCatmullRom(vector_vec2i arr,int zoom,int color,int ls){
    vector_vec2i dev;dev.p=alloc(1024*16);dev.n=0;
    for(int i=0;i+1<arr.n;i++)dev.CatmullRom(arr,i);
    auto od=new_geom(1024*4);
    int n=dev.n;
    od.color=color;
    for(int i=1;i<n;i++){
      od.add(od.GenGeomLine(dev.at(i-1),dev.at(i-0),zoom*ls));
    }
    return od;
  }
  //template{class TYPE}struct vector{int p;int n;int cap;int elem_size;};
  struct t_app20261230{
    int inited=0;
    t_input inp;
    qap_geom3f g;
    t_fps_cam cam;
    int color=2147483647;
    qap_geom3f_sobj sobj;
    int camera_far=164;
    int camera_fov=70;
    int aspect_x=8;
    int aspect_y=5;
    int tick=0;
    void sobj_add(vec3f pos){
      //color=rgb(255,255,255);
      auto addr=sobj.VA.addr_at(sobj.VA.v.n);
      pos.pod_copy_to(addr);
      set_int(addr+3,color);
      sobj.VA.v.n++;
    }
    void sobj_add_tris(int base,int a,int b,int c){
      a+=base;b+=base;c+=base;
      auto addr=sobj.IA.addr_at(sobj.IA.v.n);
      set_int(addr,a);addr++;
      set_int(addr,b);addr++;
      set_int(addr,c);
      sobj.IA.v.n+=3;
    }
    void sobj_add_cube3f(vec3f center,int half_size,int angle){
      int h=half_size;
      int nh=fneg(h);
      int base=sobj.VA.v.n;

      // 8 углов локального куба
      vec3f p0=rot_y_vec3(vec3f(nh,nh,nh),angle);
      vec3f p1=rot_y_vec3(vec3f(h ,nh,nh),angle);
      vec3f p2=rot_y_vec3(vec3f(h ,h ,nh),angle);
      vec3f p3=rot_y_vec3(vec3f(nh,h ,nh),angle);
      vec3f p4=rot_y_vec3(vec3f(nh,nh,h ),angle);
      vec3f p5=rot_y_vec3(vec3f(h ,nh,h ),angle);
      vec3f p6=rot_y_vec3(vec3f(h ,h ,h ),angle);
      vec3f p7=rot_y_vec3(vec3f(nh,h ,h ),angle);

      sobj_add(add(center,p0));
      sobj_add(add(center,p1));
      sobj_add(add(center,p2));
      sobj_add(add(center,p3));
      sobj_add(add(center,p4));
      sobj_add(add(center,p5));
      sobj_add(add(center,p6));
      sobj_add(add(center,p7));

      sobj_add_tris(base,0,2,1); sobj_add_tris(base,0,3,2); // -Z
      sobj_add_tris(base,4,5,6); sobj_add_tris(base,4,6,7); // +Z
      sobj_add_tris(base,0,4,7); sobj_add_tris(base,0,7,3); // -X
      sobj_add_tris(base,1,2,6); sobj_add_tris(base,1,6,5); // +X
      sobj_add_tris(base,3,7,6); sobj_add_tris(base,3,6,2); // +Y
      sobj_add_tris(base,0,1,5); sobj_add_tris(base,0,5,4); // -Y
    }
    void update_fps_cam(){
      if(inp.kb_on_down('F')){
        cam.godmode=!cam.godmode;
      }

      int sens_x=1000593162;  // ~0.005f
      int sens_y=1000593162;  // ~0.005f
      int speed=1040187392;   // ~0.12f

      cam.yaw=fmul(ffrom_int(inp.mpos.x),fdiv(sens_x,ffrom_int(2)));
      cam.pitch=f_clamp_pitch(fneg(fmul(ffrom_int(-inp.mpos.y),fdiv(sens_y,ffrom_int(2)))));
      if(inp.zDelta){
        cam.pitch=f_clamp_pitch(fadd(cam.pitch,fmul(ffrom_int(inp.zDelta),1036831949))); // ~0.05f
      }

      int sy=fsin(cam.yaw); int cy=fcos(cam.yaw);
      int sp=fsin(cam.pitch); int cp=fcos(cam.pitch);

      int fx=sy; int fz=cy;
      int rx=cy; int rz=fneg(sy);

      int vx=fx; int vy=fc0(); int vz=fz;
      if(cam.godmode){
        vx=fmul(fx,cp);
        vy=sp;
        vz=fmul(fz,cp);
      }

      if(inp.kb_down.at('W')){
        cam.x=fadd(cam.x,fmul(vx,speed));
        cam.y=fadd(cam.y,fmul(vy,speed));
        cam.z=fadd(cam.z,fmul(vz,speed));
      }
      if(inp.kb_down.at('S')){
        cam.x=fsub(cam.x,fmul(vx,speed));
        cam.y=fsub(cam.y,fmul(vy,speed));
        cam.z=fsub(cam.z,fmul(vz,speed));
      }
      if(inp.kb_down.at('D')){
        cam.x=fadd(cam.x,fmul(rx,speed));
        cam.z=fadd(cam.z,fmul(rz,speed));
      }
      if(inp.kb_down.at('A')){
        cam.x=fsub(cam.x,fmul(rx,speed));
        cam.z=fsub(cam.z,fmul(rz,speed));
      }
      int VK_CONTROL=0;__asm("mov(var_VK_CONTROL,VK_CONTROL);");
      int VK_SHIFT=0;__asm("mov(var_VK_SHIFT,VK_SHIFT);");
      if(inp.kb_down.at(' ')){cam.y=fadd(cam.y,speed);}
      if(inp.kb_down.at(VK_CONTROL)||inp.kb_down.at(VK_SHIFT)){cam.y=fsub(cam.y,speed);}
    }
    void update_cursor(){
      inp.mpos=inp.acc_mpos;
      g.cursor.setpos=1;
      g.cursor.newpos=vec2i(0,0);
      g.cursor.hide=1;
      g.cursor.rawinput=1;
    }
    void update_mats(){
      vec3f eye=vec3f(cam.x,cam.y,cam.z);
      int cp=fcos(cam.pitch);
      vec3f dir=vec3f(fmul(fsin(cam.yaw),cp), fsin(cam.pitch), fmul(fcos(cam.yaw),cp));
      vec3f at=add(eye,dir);
      vec3f up=vec3f(fc0(),fc1(),fc0());
      g.our_mats.view=mat4_look_at_lh(eye,at,up);

      int fovy=fdiv(fmul(fcpi(),ffrom_int(camera_fov)),fc180());
      int aspect=fdiv(ffrom_int(aspect_x),ffrom_int(aspect_y));
      g.our_mats.proj=mat4_perspective_fov_lh(fovy,aspect,fczn(),ffrom_int(camera_far));
      g.our_mats.world=mat4_identity();
    }
    int update(){
      update_cursor();
      update_fps_cam();
      update_mats();
    }
    int rgb(int r,int g,int b){return (255<<24)+(r<<16)+(g<<8)+b;}
    void add_sobj(int id){
      sobj.sobj_id=id;
      sobj.shared=0;// этот флаг на самом деле для скрытия геометри только нужен
      auto addr=g.update_sobjs.addr_at(g.update_sobjs.v.n);
      g.update_sobjs.v.n++;
      sobj.pod_copy_to(addr);
      qap_geom3f_sobj empty;
      sobj=empty;
    }
    void add_shared_sobj(int id){
      sobj.sobj_id=id;
      sobj.shared=1;
      auto addr=g.update_sobjs.addr_at(g.update_sobjs.v.n);
      g.update_sobjs.v.n++;
      sobj.pod_copy_to(addr);
      qap_geom3f_sobj empty;
      sobj=empty;
    }
    void add(qap_geom3f_sobjm tmp){
      auto addr=g.update_sobjms.addr_at(g.update_sobjms.v.n);
      g.update_sobjms.v.n++;
      tmp.pod_copy_to(addr);
    }
void render_2d_splines(){
  //g.color=rgb(25,25,25);
  int zoom=4;
  if(tick==0){
    //auto arr=get_points(inp.mpos.x,inp.mpos.y,zoom);
    auto arr=get_points(0,0,zoom);
    auto od=new_geom(1024*16);
    od.color=rgb(0,255,0);
    od.add(GenGeomCatmullRom(arr,zoom,od.color,4));
    g.geom2i.VA=od.VA;
    g.geom2i.IA=od.IA;
  }
  for(int i=0;i<g.geom2i.VA.v.n;i++){
    auto v=g.geom2i.VA.at(i);
    v.pos.x/=zoom;
    v.pos.y/=zoom;
    auto addr=g.geom2i.VA.addr_at(i);
    v.pod_copy_to(addr);
  }
  g.msgs.reserve(1024);g.msgs.v.n=0;
  //{auto msg3=" ";add_msg(-500,+350,cat(IToS(inp.acc_mpos.x),cat(msg3,IToS(inp.acc_mpos.y))),rgb(0,255,0));}
  {auto msg="x=";add_msg(-500,+350,cat(msg,IToS(inp.acc_mpos.x)),rgb(0,255,0));}
  {auto msg="y=";add_msg(-500,+250,cat(msg,IToS(inp.acc_mpos.y)),rgb(0,255,0));}
}
int render(){
  render_orig();
  render_2d_splines();
  ds_render_splines_in_3d();
}
int ds_render_splines_in_3d(){
  if(tick != 0) return 0;  // только на первом кадре
  if(g.geom2i.VA.v.n == 0) return 0;

  // --- сохраняем резерв для статики ---
  //g.update_sobjs.reserve(4);
  qap_geom3f_sobj empty;
  sobj=empty;

  // --- резервируем место под 3D-геометрию ---
  // каждый 2D-треугольник - 8 3D-треугольников (2 грани + 6 боковых)
  // вершин: 6 на треугольник (A, B, C, A', B', C')
  int tri_count=g.geom2i.IA.v.n / 3;
  sobj.VA.reserve(tri_count * 6 + 64);
  sobj.IA.reserve(tri_count * 8 * 3 + 64);

  // --- высота выдавливания ---
  // H=2.0f (константа) или функция от x,y
  int H=ffrom_int(8+2);
  int h0=ffrom_int(8);

  int zoom=fdiv(ffrom_int(1),ffrom_int(7));
  // --- проходим по всем 2D-треугольникам ---
  for(int t=0; t < tri_count; t++){
    int iA=g.geom2i.IA.at(t*3 + 0);
    int iB=g.geom2i.IA.at(t*3 + 1);
    int iC=g.geom2i.IA.at(t*3 + 2);

    qap_vertex vA=g.geom2i.VA.at(iA);
    qap_vertex vB=g.geom2i.VA.at(iB);
    qap_vertex vC=g.geom2i.VA.at(iC);

    // 2D (x, y) - 3D (x, z) на плоскости y=0 (пол)
    // «Y» 2D-геометрии — это «Z» в 3D
    int ax=fmul(ffrom_int(vA.pos.x),zoom);
    int az=fmul(ffrom_int(vA.pos.y),zoom);
    int bx=fmul(ffrom_int(vB.pos.x),zoom);
    int bz=fmul(ffrom_int(vB.pos.y),zoom);
    int cx=fmul(ffrom_int(vC.pos.x),zoom);
    int cz=fmul(ffrom_int(vC.pos.y),zoom);

    // цвет — из 2D-вершины, но с затемнением для стен
    color=vA.color;

    int base=sobj.VA.v.n;

    // --- 6 вершин: A, B, C (низ, y=0) и A', B', C' (верх, y=H) ---
    sobj_add(vec3f(ax, h0, az));   // 0: A
    sobj_add(vec3f(bx, h0, bz));   // 1: B
    sobj_add(vec3f(cx, h0, cz));   // 2: C
    sobj_add(vec3f(ax, H,    az));   // 3: A'
    sobj_add(vec3f(bx, H,    bz));   // 4: B'
    sobj_add(vec3f(cx, H,    cz));   // 5: C'

    // --- верхняя грань: (A', B', C') ---
    sobj_add_tris(base, 3, 4, 5);

    // --- нижняя грань: (A, B, C) — обратный порядок для нормали вниз ---
    sobj_add_tris(base, 0, 2, 1);

    // --- боковые грани: (A,B,B',A'), (B,C,C',B'), (C,A,A',C') ---
    // каждая — два треугольника
    // (A, B, B') и (A, B', A')
    //sobj_add_tris(base, 0, 1, 4);
    //sobj_add_tris(base, 0, 4, 3);
    // (B, C, C') и (B, C', B')
    sobj_add_tris(base, 1, 2, 5);
    sobj_add_tris(base, 5, 1, 4);
    // (C, A, A') и (C, A', C')
    //sobj_add_tris(base, 2, 0, 3);
    //sobj_add_tris(base, 2, 3, 5);
  }

  add_sobj(-2);  // id=-2 — статика сплайна
}
    int render_orig(){
      g.update_sobjs.v.n=0;
      g.update_dobjs.v.n=0;
      g.update_sobjms.v.n=0;
      //int f1=1065353216;int f3=1077936128;
      color=rgb(255,128,0);
      g.lights.reserve(3);
      g.lights.v.n=0;
      g.use_lights=0;
      vec3f L1;vec3f L2;
      t_light3f L;
      L.color.x=fc1();L.color.y=fc1();L.color.z=fc1();
      L.pos.y=ffrom_int(3);
      L.intensity=fc1();
      int angle=fmul(ffrom_int(tick), fdiv(fctau(), ffrom_int(360))); // tick * 2?/360
      int angle2=fadd(angle, fcpi());
      if(0){
        int R=ffrom_int(34*3/2);  // радиус
        int k=ffrom_int(34*3*3/2);
        int cx=fmul(fcos(angle), R);auto x=fsub(k,cx);
        int cz=fmul(fsin(angle), R);auto z=fsub(k,cz);
          auto od3=fdiv(fc1(),fc3());
          int yoff=fadd(
            fmul(fsin(fmul(fmul(x,od3), fc025())), fc05()),  // 0.5*sin(i*0.25)
            fmul(fsin(fmul(fmul(z,od3), fc025())), fc05())   // 0.5*sin(j*0.25)
          );
        L.pos.x=fadd(R,cx);
        L.pos.z=fadd(R,cz);
        L.pos.y=fmul(fc10(),yoff);//ffrom_int(3);
        L1=L.pos;
      }
// --- свет 0: ходит по окружности над статикой, yoff по координатам ---
{
  int angle=fmul(ffrom_int(tick), fdiv(fctau(), ffrom_int(360)));
  int R=ffrom_int(34*3/2);
  int center_xz=ffrom_int(49*0);  // центр сетки: (34-1)*3/2 ? 49.5
  int cx=fmul(fcos(angle), R);
  int cz=fmul(fsin(angle), R);
  int wx=fadd(center_xz, cx);   // мировая x света
  int wz=fadd(center_xz, cz);   // мировая z света
  // yoff как у куба в (i,j)=(wx/3, wz/3)
  int inv3=fdiv(fc1(), ffrom_int(3));
  int i_f=fmul(wx, inv3);
  int j_f=fmul(wz, inv3);
  int yoff=fadd(
    fmul(fsin(fmul(i_f, fc025())), fc05()),
    fmul(fsin(fmul(j_f, fc025())), fc05())
  );
  L.pos.x=wx;
  L.pos.z=wz;
  L.pos.y=fadd(fmul(ffrom_int(5), yoff),fc2());  // высота=10 * yoff (как у статики)
  L1=L.pos;
}
      {
        g.use_lights=1;
        auto addr=g.lights.addr_at(0);g.lights.v.n++;L.pod_copy_to(addr);
      }
      L.color.x=fc1();L.color.y=fc05();L.color.z=fc05();
      L.pos.x=ffrom_int(3);
      L.intensity=fc1();
      {
        int R=ffrom_int(34*3/2);  // радиус
        int cx=fmul(fcos(angle2), R);
        int cz=fmul(fsin(angle2), R);
        L.pos.x=cx;//fadd(R,cx);
        L.pos.z=cz;//fadd(R,cz);
        L.pos.y=ffrom_int(3);
        L2=L.pos;
      }
      if(0){
        g.use_lights=1;
        auto addr=g.lights.addr_at(1);g.lights.v.n++;L.pod_copy_to(addr);
      }
      g.update_sobjs.reserve(16);
      qap_geom3f_sobj empty;
      sobj=empty;
      if(tick==0){ // sobj(-1) рисуем только на нулвеом кадре, чтобы не гонять статику каждый кадр.
        int n=34;
        sobj.VA.reserve(36*n*n+1024);
        sobj.IA.reserve(36*n*n+1024);
        for(int x=0;x<n;x++)for(int y=0;y<n;y++){
          int i=x-n/2;int j=y-n/2;
          color=rgb(128+x*128/n,128+y*128/n,0);
          int yoff=fadd(
            fmul(fsin(fmul(ffrom_int(i), fc025())), fc05()),  // 0.5*sin(i*0.25)
            fmul(fsin(fmul(ffrom_int(j), fc025())), fc05())   // 0.5*sin(j*0.25)
          );
          sobj_add_cube3f(vec3f(ffrom_int(i*3),fmul(yoff,ffrom_int(5)),ffrom_int(j*3)),ffrom_int(1),fc1());
        }
        add_sobj(-1);// id не такой же как у всех остальных(мы будем перерисовывать их каждый кадр) кубов.
      }
      sobj.VA.reserve(1024*16);
      sobj.IA.reserve(1024*16);
      color=rgb(255,128,tick);
      //sobj_add_cube3f(vec3f(fc3(),fc3(),fc3()),fc1(),fc1());
      sobj_add_cube3f(vec3f(fneg(fc3()),fc3(),fc3()),fc1(),fc1());
      //sobj_add_cube3f(vec3f(fc3(),fc3(),fneg(fc3())),fc1(),fc1());
      color=rgb(128,255,tick);
      sobj_add_cube3f(vec3f(fc3(),fneg(fc3()),fc3()),fc1(),fc1());
      add_sobj(1);// если id тот же, то геометрия на хосте обновляется новой иначе рисутеся старая.
      g.color=rgb(99,99,99);
      //
      sobj.VA.reserve(1024*16);
      sobj.IA.reserve(1024*16);
      color=rgb(255,255,255);
      sobj_add_cube3f(L1,fc1(),fc1());
      sobj_add_cube3f(L2,fc1(),fc1());
      add_sobj(2);// если id тот же, то геометрия на хосте обновляется новой иначе рисутеся старая.
      g.color=rgb(99,99,99);
      //
      g.update_sobjms.reserve(2+64);
      if(0){
        qap_geom3f_sobjm tmp;
        tmp.sobjm_id=0;
        tmp.sobj_id=-1;// используем статику с первого кадра, хоть она и не расшарена.
        tmp.color=rgb(255,255,255);
        tmp.need_use_color=1;
        tmp.need_kill=0;
        tmp.mat=mat4_identity();
        //tmp.mat.m11=fc3();// растянул вверх и получил z-файтинг
        auto od64=fmul(fc0125(),fc0125());
        auto t=fmul(od64,ffrom_int(tick));
        tmp.mat.m31=fadd(ffrom_int(12),fmul(fc2(),fsin(t)));// растянул вверх и получил z-файтинг
        add(tmp);
      }
{
  qap_geom3f_sobjm tmp;
  tmp.sobjm_id=0;
  tmp.sobj_id=-1;
  tmp.color=rgb(255,255,255);
  tmp.need_use_color=1;
  tmp.need_kill=0;

  // центр масс сетки
  int cx=ffrom_int(49*0);   // (34-1)*3/2
  int cz=ffrom_int(49*0);
  int cy=fc0();

  // угол вращения: tick * 2?/360
  int angle=fmul(fmul(fc025(),ffrom_int(tick)), fdiv(fctau(), ffrom_int(360)));
  int c=fcos(angle*0);
  int s=fsin(angle*0);
  auto od64=fmul(fc0125(), fc0125());
  auto t=fmul(od64, ffrom_int(tick));
  int y=fadd(ffrom_int(19), fmul(fc2(), fsin(t)));
  // R=mat4_rot_y(angle)
  tmp.mat=mat4_rot_y(angle);

  // t=c - R*c
  // t.x=cx - (c*cx - s*cz)
  // t.z=cz - (s*cx + c*cz)
  int rcx=fsub(fmul(c, cx), fmul(s, cz));
  int rcz=fadd(fmul(s, cx), fmul(c, cz));
  tmp.mat.m30=fsub(cx, rcx);
  tmp.mat.m31=y;              // + опционально yoff
  tmp.mat.m32=fsub(cz, rcz);

  // опционально: yoff как у статики (можно добавить)
  // int yoff=...; tmp.mat.m31=fadd(cy, yoff);

  add(tmp);
}
      //
  // --- второй массив: shared-куб + инстансы ---
  /*sobj.VA.reserve(64);
  sobj.IA.reserve(64);
  color=rgb(0,128,255);
  sobj_add_cube3f(vec3f(fc0(),fc0(),fc0()), ffrom_int(1), fc1());
  add_shared_sobj(2);

  //g.update_sobjms.reserve(64);
  for(int i=0;i<8;i++)for(int j=0;j<8;j++){
    qap_geom3f_sobjm tmp;
    tmp.sobjm_id=1+i+j*8;
    tmp.sobj_id=2;
    tmp.color=rgb(0, 128+i*16, 255-j*16);
    tmp.need_use_color=1;
    tmp.need_kill=0;
    int yoff=fadd(
      fmul(fsin(fmul(ffrom_int(i), fc025())), fc05()),
      fmul(fsin(fmul(ffrom_int(j), fc025())), fc05())
    );
    tmp.mat=mat4_identity();
    tmp.mat.m30=ffrom_int(i*4 - 14);
    tmp.mat.m31=yoff;
    tmp.mat.m32=ffrom_int(j*4 - 14);
    add(tmp);
  }*/
      //
      g.msgs.reserve(1024);g.msgs.v.n=0;
      auto msg="text inside qap_msg::text";
      if(inp.kb_down.int_at('A')){
        auto s2="key A pressed";
        msg=s2;
      }
      add_msg(-400,-200,msg,rgb(0,128,0));
      auto msg2="Hi from cpplike lang";
      add_msg(-400,-350,msg2,rgb(0,255,0));
      auto msg3="tick=";
      add_msg(-400,+350,cat(msg3,IToS(tick)),rgb(0,255,0));
      g.version=75;
      //g.ambient=1056964608;
      //g.cursor.newpos.x=-9;
    }
    string cat(string a,string b){
      string c;c.reserve(a.n+b.n);
      for(int i=0;i<a.n;i++)c.push(a.at(i));
      for(int i=0;i<b.n;i++)c.push(b.at(i));
      return c;
    }
    void add_msg(int x,int y,string text,int color){
      qap_msg tmp;
      tmp.text=text;
      tmp.pos.x=x;tmp.pos.y=y;
      tmp.color=color;
      auto p0=g.msgs.addr_at(g.msgs.v.n);g.msgs.v.n++;
      tmp.pod_copy_to(p0);
    }
    int main(){
      update();
      render();
      tick++;
      return 0;
    }
  };
  void setebx(int value){__asm("mov(ebx,param_value);");}
  int main(int ptr){
    int need_skip=false;
    __asm("MOV_EDX_SIZEOF(\"t_app20261230\");");
    __asm("lea(eax,var_need_skip);sub(eax,edx);mov(eax,ptr[eax]);mov(var_need_skip,eax);");
    /*
    need_skip==истина если app.inited==1
    надо прочитать первый инт из app
    самый первый байт app будет на edx интов от текущего esp влево(к нулевому адресу)
    */
    if(need_skip){__asm("sub(esp,edx);jmp(\"t_app20261230::without_init\");");}
    t_app20261230 app;
    app.inited=777;
    __asm("label(\"t_app20261230::without_init\");");
    __asm("lea(edi,var_app[\"inp\"]);mov(err,-2000031456);");//просим хоста пошарить инпут
    if(app.inited!=777){setebx(0);return 0;}
    set_int(g_ptr_addr(),0);
    app.main();
    t_save_dev sd;
    sd.dev.p=1024*1024*16;
    sd.dev.n=0;//1024*1024;
    sd.dev.cap=1024*1024;
    {auto psd=sd.get_ptr();app.g.go(psd);}
    setebx(sd.dev.n);
    __asm("mov(ecx,1);");
    return sd.dev.p;
  }
}