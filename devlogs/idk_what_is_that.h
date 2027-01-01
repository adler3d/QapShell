---
2026.12.30 12:04:59.195
  struct t_pod_vector{
    int p;int n;int cap;int elem_size;
    int addr_at(int id){return p+elem_size*id;}
  };
  //struct vec2i_ptr{int p;};
  struct TYPE_ptr{int p;};
  struct vector_TYPE{
    t_pod_vector v;
    int reserve(int size){v.elem_size=sizeof(TYPE);v.p=alloc(size*v.elem_size);}
    int add(TYPE_ptr src_ptr){
      int src=src_ptr.p;
      __asm("lea(edi,field_v);mov(esi,var_src);mov(err,-1031456);");
      return 0;
    }
    int addr_at(int id){return v.p+v.elem_size*id;}
    int get_ecx(){int ecx;__asm("mov(var_ecx,ecx);");return ecx;}
    void go(t_save_dev_ptr ptr){
      int ecx=get_ecx();
      int p=v.p;
      for(int i=0;i<v.n;i++){
        __asm("push(var_p);");
        __asm("mov(ecx,param_ptr[\"p\"]);");
        __asm("call(\"func_t_save_dev::use(TYPE_ptr);\");");
        __asm("inc(esp);");
        __asm("mov(ecx,var_ecx);");
        p+=v.elem_size;
      }
    }
  };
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
    void use(vector_TYPE_ptr v){__call_v_go_with_sd();}
    void use(TYPE_ptr v){__call_v_go_with_sd();}
    void use(vec2i_ptr v){
      //__call_v_go_with_sd();
      __asm("push(ecx);");
      __asm("mov(ecx,param_v[\"p\"]);");
      __asm("call(\"func_vec2i::go(t_save_dev_ptr)\");");
      __asm("pop(ecx);");
      //__asm("mov(edi,field_dev[\"p\"]);");
      //__asm("add(edi,field_dev[\"n\"]);");
      //__asm("mov(esi,param_v[\"p\"]);");
      //__asm("push(ecx);");
      //__asm("mov(ecx,2);");
      //__asm("rep_movsd_inc();");
      //__asm("pop(ecx);");
      //dev.n+=2;
    }
    t_save_dev_ptr get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_save_dev_ptr(ecx);}
  };
  struct TOurMatrics{
    mat4 proj;
    mat4 world;
    mat4 view;
  };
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
  struct qap_geom3f{
    int version=68;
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
  };