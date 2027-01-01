// в попытке обойти невозможность нормально передать ссылку на себя сделал такое:
struct t_dev_ptr{int p=0;};
t_dev_ptr t_dev_ptr(int p){t_dev_ptr ptr;ptr.p=p;return ptr;}
struct t_dev{
  int p;int n;int cap;
  t_dev_ptr get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_dev_ptr(ecx);}
};
t_save_dev_ptr t_save_dev_ptr(int p){t_save_dev_ptr ptr;ptr.p=p;return ptr;}
struct t_save_dev{
  t_dev dev;
  void use(ptr_to_vector{T} ptr){

  }
  void use(int v){set_int(dev.p+n,v);n++;}*(dev.p)=v;dev.p++;
  t_save_dev get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_save_dev_ptr(ecx);}
};
struct mat4{
  // >: compiler this struct is POD
  // >: compiler please emit go(t_save_dev_ptr) and go(t_load_dev_ptr) methods for this struct.
  int m00;int m01;int m02;int m03;
  int m10;int m11;int m12;int m13;
  int m20;int m21;int m22;int m23;
  int m30;int m31;int m32;int m33;
  //UNI_version
  void go(t_save_dev_ptr ptr){
    //if(!check_cap(ptr,sizeof(mat4)))return 0;
    pushlea(field);
    mov(ecx,ptr["p"]);
    call("func_t_save_dev::use("+field_type+"_ptr)");
    ... and so on for each field 
  }
  //POD_version5
  void go(t_save_dev_ptr ptr){
    //int n=4;
    mov(eax,param_ptr["p"]);
    mov(edi,ptr[eax]);
    mov(esi,ecx);
    mov(ecx,4);
    rep_movsd_inc();//4+1?
    add(ptr[eax+1],4);// ??? compile time winner?
    //vs
    mov(eax,param_ptr["p"]);
    mov(edi,ptr[eax]);
    mov(esi,ecx);
    movsd_inc();
    movsd_inc();
    movsd_inc();
    movsd_inc();
    add(ptr[eax+1],4);// winner
  }
  //POD_version4
  void go(t_save_dev_ptr ptr){
    //int n=3;
    mov(esi,param_ptr["p"]);
    mov(edi,ptr[esi]);
    mov(eax,ptr[ecx]);
    mov(ptr[edi],eax);
    mov(eax,ptr[ecx+1]);
    mov(ptr[edi+1],eax);
    mov(eax,ptr[ecx+2]);
    mov(ptr[edi+2],eax);
    add(ptr[esi+1],3);// loser
    //vs
    mov(eax,param_ptr["p"]);
    mov(edi,ptr[eax]);
    mov(esi,ecx);
    movsd_inc();
    movsd_inc();
    movsd_inc();
    add(ptr[eax+1],3);// winner
  }
  //POD_version3
  void go(t_save_dev_ptr ptr){
    //int n=2;
    mov(esi,param_ptr["p"]);
    mov(edi,ptr[esi]);
    mov(eax,ptr[ecx]);
    mov(ptr[edi],eax);
    mov(eax,ptr[ecx+1]);
    mov(ptr[edi+1],eax);
    add(ptr[esi+1],2);// 7==loser
    //vs
    mov(eax,param_ptr["p"]);
    mov(edi,ptr[eax]);
    mov(esi,ecx);
    movsd_inc();
    movsd_inc();
    add(ptr[eax+1],2);// 6==winner
  }
  //POD_version3
  void go(t_save_dev_ptr ptr){
    //int n=1;
    /*
    auto&dev=(t_save_dev&)ptr;
    *(int*)(dev.p++)=*this;
    */
    mov(esi,param_ptr["p"]);
    mov(edi,ptr[esi]);
    mov(eax,ptr[ecx]);
    mov(ptr[edi],eax);
    inc(ptr[esi+1]);
  }
  //POD_version2
  void go(t_save_dev_ptr ptr){
    int n=sizeof(mat4);
    mov(edi,param_ptr["p"]);
    mov(eax,ptr[ecx+field_offset]);
    mov(ptr[edi],eax);
    __asm("mov(edi,var_ptr[\"p\"]);mov(eax,var_n);mov(esi,ecx);mov(err,-31456);");
    //or
    __asm("mov(edi,var_ptr[\"p\"]);mov(edi,ptr[edi]);mov(eax,ecx);mov(esi,ecx);mov(ecx,var_n);rep_movsd_inc();mov(ecx,eax);");
    //TODO: add inc(dev.n); and checking cap
  }
  //POD_version1
  void go(t_save_dev_ptr ptr){
    int n=sizeof(mat4);
    __asm("mov(edi,var_ptr[\"p\"]);mov(eax,var_n);mov(esi,ecx);mov(err,-31456);");
    //or
    __asm("mov(edi,var_ptr[\"p\"]);mov(edi,ptr[edi]);mov(eax,ecx);mov(esi,ecx);mov(ecx,var_n);rep_movsd_inc();mov(ecx,eax);");
    //TODO: add inc(dev.n); and checking cap
  }
  int save_to_v0(t_dev_ptr ptr){
    int p=ptr.p;
    int n=sizeof(mat4);
    int do_it_on_vm_side=true;
    //do it on host side
    __asm("lea(edx,var_do_it_on_vm_side);mov(edi,var_p);mov(eax,var_n);mov(esi,ecx);mov(err,-31456);");
    if(do_it_on_vm_side){
      __asm("mov(edi,var_p);mov(edi,ptr[edi]);mov(eax,ecx);mov(esi,ecx);mov(ecx,var_n);rep_movsd_inc();mov(ecx,eax);");
      int fail=0;
      __asm("mov(edi,var_p);inc(edi);mov(eax,ptr[edi]);add(eax,var_n);");
      __asm("inc(edi);mov(ebx,ptr[edi]);more(ebx,eax);mov(var_fail,ebx);");
      if(fail)QapAssert(fail);
      __asm("mov(ptr[edi],eax);");
    }else{
      // already done by host
    }
    return 0;
  }
};
struct t_pod_vector{
  int p;int n;int cap;int elem_size;
  int addr_at(int id){return p+elem_size*id;}
};
struct vec2i_ptr{int p;};
struct vector_vec2i{
  t_pod_vector v;
  int reserve(int size){elem_size=2;p=alloc(size*v.elem_size);}
  int add(vec2i_ptr src_ptr){
    int src=src_ptr.p;
    __asm("lea(edi,field_v);mov(esi,var_src);mov(err,-1031456);");
    return 0;
  }
  int copy_by_id_from(int id,vec2i_ptr src_ptr){}
  int copy_by_id_from(int id,vec2i src){
    return set(id,src.get_ptr());
  }
  int add(vec2i elem){
    return add(elem.get_ptr());
  }
  int copy_by_id_to(int id,vec2i_ptr dest_ptr){
    int dest=dest_ptr.p;
    __asm("lea(esi,field_v);lea(eax,param_id);mov(edi,var_dest);mov(err,-2031456);");
    return 0;
  }
  vec2i at(int id){
    vec2i tmp;
    copy_by_id_to(id,tmp.get_ptr());
    return tmp;
  }
  int addr_at(int id){return v.p+v.elem_size*id;}
  t_dev_ptr get_ptr(){int ecx;__asm("mov(var_ecx,ecx);");return t_dev_ptr(ecx);}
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
};
struct t_app20261229{
  t_cam cam;
  t_input inp;
  qap_geom3f g;
  int update(){handle_inp_here(inp);}
  int render(){fill_geom_here(g);}
  int main(){
    __asm("lea(edi,field_inp);mov(err,-2000031456)");//просим хоста пошарить инпут
    update();
    render();
    __asm("lea(esi,field_g);mov(err,-1000031456)");// вообще ничего не сериализовать, хост сам всё обойдёт и обработает.
    return 0;
  }
};
int test_this(){
  mat4 m;
  
}