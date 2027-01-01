//#include "StdAfx.h"

#ifdef DEF_BUILD_MACRO
  #include "../Macro/main_2016_03_29.h"
#else
//=====>>>>>main_2016_03_29
//#include "Entity/OutDeviceBase.inl"
//#include "IsSameVisitor.inl"
//#include "t_error_tool.inl"
//#include "QapLexer.inl"
//#include "t_config.inl"
//#include "t_poly_tool.inl"
//#include "raw_cpp_lexem.inl"
//#include "t_line_lexer.inl"
#define t_ast2json_conv t_ast2json_conv_tacl
#define t_ast_vistor t_ast_vistor_tacl
#include "../Sgon/tacl2016.inl"
#undef t_ast_vistor
#undef t_ast2json_conv
//#include "t_asmcpplike2016_lexer.inl"
//<<<<<=====main_2016_03_29
#endif //DEF_BUILD_MACRO//
/*
#define PRO_FUNCGEN_OVERLOAD_VEC(func)template<class TYPE>void func(const vector<TYPE>&arr){for(int i=0;i<arr.size();i++)func(arr[i]);}

#define PRO_FUNCGEN_GETP_BY_FIELD(rettype,getp,arr,field_type,field)\
  rettype*getp(field_type value)\
  {\
    rettype*p=nullptr;\
    for(int i=0;i<arr.size();i++){\
      auto&ex=arr[i];\
      if(ex.field!=value)continue;\
      QapAssert(!p);\
      p=&ex;\
    }\
    return p;\
  }

#define PRO_FUNCGEN_CHECK_BY_FIELD(check_vec_obj_field_value,arr,field_type,field)\
  bool check_vec_obj_field_value(field_type value)\
  {\
    for(int i=0;i<arr.size();i++){\
      auto&ex=arr[i];\
      if(ex.field!=value)continue;\
      return true;\
    }\
    return false;\
  }
  */
#define I_PARAM_LIST(F)\
F(t_char_param)\
F(t_str_param)\
F(t_num_param)\
F(t_ptr_reg_soft_param)\
F(t_ptr_reg_raw_param)\
F(t_reg_param)\
F(t_ptr_raw_param)\
F(t_mem_param)\
F(t_raw_param)\
F(t_ptr_reg_offset_param)\
F(t_ptr_reg_param)\
F(t_ptr_num_param)\
F(t_name_param)\
F(t_freg_param)\
F(t_fptr_reg_soft_param)\
F(t_fptr_raw_param)\
F(t_fmem_param)\
F(t_fraw_param)\
F(t_fptr_reg_param)\
F(t_fptr_num_param)\
// I_PARAM_LIST //

#define I_STAT_LIST(F)\
F(t_cmd_stat)\
F(t_block_stat)\
F(t_sep_stat)\
// I_STAT_LIST //

#define I_ITEM_LIST(F)\
F(t_proc_item)\
F(t_sep_item)\
F(t_struct_item)\
// I_ITEM_LIST //
struct t_ctti{
  struct t_field{
    string type;
    string name;
    int offset;
    t_field():offset(-1){}
    void set(const string&t,const string&n){type=t;name=n;}
  };
  struct t_struct{
    string name;
    int size;
    vector<t_field> fields;
    t_struct():size(-1){}
    PRO_FUNCGEN_GETP_BY_FIELD(t_field,name2field,fields,const string&,name);
  };
  vector<t_struct> structs;
  PRO_FUNCGEN_GETP_BY_FIELD(t_struct,name2struct,structs,const string&,name);
  t_field*field2field(const string&struct_type,const string&field)
  {
    auto*p=name2struct(struct_type);QapAssert(p);
    auto*pf=p->name2field(field);QapAssert(pf);
    return pf;
  }
  string field2type(const string&struct_type,const string&field)
  {
    return field2field(struct_type,field)->type;
  }
  int field2offset(const string&struct_type,const string&field)
  {
    return field2field(struct_type,field)->offset;
  }
  int type2size(const string&type)
  {
    if(type=="int")return 1;
    auto*p=name2struct(type);
    if(!p){QapDebugMsg("look like undefined type: "+type);return -1;}
    if(p->size==-1){
      calc_size(*p);
    }else{QapAssert(p->size>0);}
    return p->size;
  }
  void calc_size(t_struct&ref){
    static const int WIP=-2;
    ref.size=WIP;
    int out=0;auto&arr=ref.fields;
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      ex.offset=out;
      auto tmp_size=type2size(ex.type);
      if(WIP==tmp_size)QapDebugMsg("recursion detected:\n  type: "+ex.type);
      if(-1==tmp_size)
      {
        calc_size(*name2struct(ex.type));
        tmp_size=type2size(ex.type);
      }
      out+=tmp_size;
    }
    ref.size=out;
  }
  void calc_size()
  {
    auto&arr=structs;
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      if(-1!=ex.size)continue;
      calc_size(ex);
    }
  }
  int get_params_size(const vector<string>&arr){
    int out=0;
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      out+=type2size(ex);
    }
    return out;
  }
  int get_params_size(const string&s){return get_params_size(split(s,","));}
};

bool is_ok(string s);
static string IntToStrWithSign(int i){return (i<0?"-":"+")+IToS(abs(i));}

struct t_asm_core:t_asmcpplike2016,t_asmcpplike2016::i_stat_visitor,t_asmcpplike2016::i_param::i_visitor,t_asmcpplike2016::i_item::i_visitor{
  typedef t_asmcpplike2016::i_param i_param;
  typedef t_asmcpplike2016::i_item i_item;
  static const int int_size=1;
  static const int phs=int_size+int_size;
  template<class TYPE>std::string_view lex2str(TYPE&ref){
    return cl_code.substr(ref.beg,ref.end-ref.beg);
    string out;
    save_obj(ref,out);
    return out;
  }
  template<class TYPE>std::string_view lex2str(TAutoPtr<TYPE>&ref){
    return lex2str(*ref.get());
  }
  template<class TYPE>void EstimateFuncIsNoImplForLexer(TAutoPtr<TYPE>&ref){
    string out=string(lex2str(ref));
    //QapDebugMsg("no impl. TYPE = \""+Sys$$<TYPE>::GetRTTI(Env)->GetFullName()+"\"\nContent:\n"+out);
    QapDebugMsg("no impl. TYPE = \""+TYPE::ProxySys$$::GetFullName()+"\"\nContent:\n"+out);
  }
  template<class TYPE>void EstimateFuncIsNoImplForLexer(TYPE&ref){
    string out=string(lex2str(ref));
    //QapDebugMsg("no impl. TYPE = \""+Sys$$<TYPE>::GetRTTI(Env)->GetFullName()+"\"\nContent:\n"+out);
    QapDebugMsg("no impl. TYPE = \""+TYPE::ProxySys$$::GetFullName()+"\"\nContent:\n"+out);
  }
  //------------------------------------------------------------------------------
  template<class TYPE>void use(TYPE*ptr){if(!ptr)return;use(*ptr);}
  template<class TYPE>void use(TAutoPtr<TYPE>&ap){auto*ptr=ap.get();use(ptr);}
  template<class TYPE>void use_arr(vector<TYPE>&arr){
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      use(ex);
    }
  }
  template<class TYPE>void use_arr(vector<TAutoPtr<TYPE>>&arr){
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      auto*ptr=ex.get();
      if(!ptr)continue;
      use(*ptr);
    }
  }
  struct t_type_and_name{string type;string name;void set(const string&t,const string&n){type=t;name=n;}};
  struct t_cmd_param{
    string type;
    string_view ast;//ast=expr.toAST();
    string expr;
    void set(const string&t,const string_view&a,const string&e){type=t;ast=a;expr=e;}
    void set(const string&t,const string_view&a,const string_view&e){type=t;ast=a;expr=e;}
  };
  struct t_param{
    t_type_and_name tn;
    int pos_param;
    void set(t_asm_core&core,const t_type_and_name&tn){pos_param=core.pos_param;this->tn=tn;}
    string get_param(int offset=0)const{QapAssert(phs+pos_param>=0);return "ptr[ebp+"+IToS(phs+pos_param+offset)+"]";}
  };
  struct t_member{
    t_type_and_name tn;
    int pos_member;
    void set(t_asm_core&core,const t_type_and_name&tn){pos_member=core.pos_member;this->tn=tn;}
    string get_param(int offset=0)const{return "ptr[ecx+"+IToS(pos_member+offset)+"]";}
  };
  struct t_var_scope{
    t_type_and_name tn;
    int size;
    int pos_var;
    void set_and_start(t_asm_core&core,t_type_and_name type_and_name){
      tn=type_and_name;
      size=core.ctti.type2size(tn.type);
      start(core);
      pos_var=core.pos_var;
    }
    string get_param(int offset=0)const{return "ptr[ebp-"+IToS(pos_var-offset)+"]";}
    void start(t_asm_core&core){
      core.pos_var+=size;
      core.emit(1==size?"dec(esp);":"sub(esp,"+IToS(size)+");");
    }
    void finish(t_asm_core&core){
      core.pos_var-=size;
      core.emit(1==size?"inc(esp);":"add(esp,"+IToS(size)+");");
    }
  };
  struct t_loop_scope{
    int beg_eip;
    void start(t_asm_core&core){
      beg_eip=core.out.size();
    }
    void finish(t_asm_core&core){
      core.emit("loop("+IToS(beg_eip)+");");
    }
  };
  struct t_caller_scope{
    int old_pos;
    void start(t_asm_core&core){
      old_pos=core.pos_var;
      core.esp_info.caller_scope_bef();
    }
    void finish(t_asm_core&core){
      core.esp_info.caller_scope_aft();
      QapAssert(core.pos_var==old_pos);
      core.emit("add(esp,"+IToS(old_pos-core.pos_var+core.esp_info.n)+");");
    }
  };
  #define NAME2PTR(t_field,field)                   \
  t_field*get_##field##_by_name(const string&name){ \
    auto*p=top.name2##field(name);                  \
    if(p)return p;                                  \
    for(int i=frames.size()-1;i>=0;i--){            \
      auto&ex=frames[i];                            \
      if(p=ex.name2##field(name))break;             \
    }                                               \
    return p;                                       \
  }                                                 \
  // NAME2PTR //
  NAME2PTR(t_var_scope,var);
  NAME2PTR(t_param,param);
  NAME2PTR(t_member,member);
  #undef NAME2PTR
  struct t_frame{
    vector<t_loop_scope> loops;
    vector<t_caller_scope> callers;
    vector<t_var_scope> vars;
    //
    vector<t_param> params;
    vector<t_member> members;
    void finish(t_asm_core&core)
    {
      {auto&arr=vars;while(arr.size()){arr.back().finish(core);arr.pop_back();}}
      {auto&arr=loops;while(arr.size()){arr.back().finish(core);arr.pop_back();}}
      {auto&arr=callers;while(arr.size()){arr.back().finish(core);arr.pop_back();}}
    }
    PRO_FUNCGEN_GETP_BY_FIELD(t_var_scope,name2var,vars,const string&,tn.name);
    PRO_FUNCGEN_GETP_BY_FIELD(t_param,name2param,params,const string&,tn.name);
    PRO_FUNCGEN_GETP_BY_FIELD(t_member,name2member,members,const string&,tn.name);
  };
  void frames_push(){
    qap_add_back(frames)=std::move(top);top=t_frame();
  }
  void frames_pop(){
    QapAssert(frames.size());
    top.finish(*this);
    top=std::move(frames.back());
    frames.pop_back();
  }
  struct t_esp_info{
    bool inside_call_scope;
    vector<string>*parr;
    int n;
    t_esp_info():inside_call_scope(false),parr(nullptr),n(0){};
    void caller_scope_bef(){
      QapAssert(!inside_call_scope);inside_call_scope=true;
      static auto allowed=split("push,pushlea,nop,call,label,mov,lea",",");
      parr=&allowed;
      n=0;
    }
    void caller_scope_aft(){QapAssert(inside_call_scope);inside_call_scope=false;parr=nullptr;}
  };
  struct t_result{
    string type;
    int offset;
    void set_and_start(t_asm_core&core,const string&type){this->type=type;start(core);}
    void reserve_mem_for_result(t_asm_core&core,const string&type){core.pos_param+=core.ctti.type2size(type);}
    void start(t_asm_core&core){
      reserve_mem_for_result(core,"int");
      core.pos_param-=core.ctti.type2size("int");
      offset=core.pos_param;
    }
    string get_presult(){
      return "ptr[ebp"+IntToStrWithSign(phs+offset)+"]";//.set_type("int");
    }
  };
  struct t_label{
    int pos;
    string name;
    void set(int id,const string&n){pos=id;name=n;}
  };
  //------------------------------------------------------------------------------
  t_ctti ctti;
  int pos_member;int pos_var;int pos_param;
  vector<string> regs,fregs;
  vector<string> cmds;
  t_frame top;
  vector<t_frame> frames;
  vector<t_cmd_param> cmd_params;
  vector<string> out;
  vector<t_label> labels;
  t_esp_info esp_info;
  t_result result;
  string proc_name;
  string fails;
  t_asm_core(){init();}
  //------------------------------------------------------------------------------
  PRO_FUNCGEN_GETP_BY_FIELD(t_label,name2label,labels,const string&,name);
  //unordered_map<string,int> name2label_v3;
  struct t_name2label_rv{t_label*p=0;int n=0;};
  t_name2label_rv name2label_v2(const std::string_view&value){
    t_name2label_rv rv;//p=nullptr;
    /*auto it=name2label_v3.find(string(value));
    if(it==name2label_v3.end()){
      //name2label_v3[value]=
      return rv;
    }else{
      rv.p=&labels[it->second];
      rv.n++;
      return rv;
    }*/
    for(int i=0;i<labels.size();i++){
      auto&ex=labels[i];
      if(ex.name!=value)continue;
      rv.p=&ex;
      rv.n++;
    }
    return rv;
  }
  void pos_to_zeros(){pos_member=0;pos_var=0;pos_param=0;}
  void init(){
    pos_to_zeros();load_regs_and_cmds();
  };
  void load_regs_and_cmds()
  {
    auto f=[](auto&&s){return join(split(s,"\r"),"");};
    static const auto arr=split(f(file_get_contents("regs_and_cmds.txt")),"\n");
    static const auto arr3f=split(f(file_get_contents("cmds_3f.txt")),"\n");
    cmds=arr;
    QapAssert(cmds.size()>1);
    regs=split(cmds[0],",");
    fregs=split("xmm0,xmm1,xmm2,xmm3,xmm4,xmm5,xmm6,xmm7",",");
    {int i=0;for(auto&ex:regs)reg_ids[ex]=to_string(i++);}
    {int i=0;for(auto&ex:fregs)reg_ids[ex]=to_string(i++);}
    QapPopFront(cmds);
    for(int i=0;i<arr3f.size();i++){
      if(i<cmds.size())QapAssert(arr3f[i]==cmds[i]);
    }
    cmds=arr3f;
  }
  //------------------------------------------------------------------------------ 
  //void use(i_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  // === I_PARAM === //
  void use(t_asmcpplike2016::i_param&ref){
    ref.Use(*this);
    //#define F(T)if(auto*ptr=T::UberCast(&ref))return use(*ptr);
    //I_PARAM_LIST(F);
    //#undef F
  }
  #define F(TYPE)typedef t_asmcpplike2016::TYPE TYPE;
  I_PARAM_LIST(F)
  #undef F
  void Do(t_char_param&r)override{use(r);}
  void Do(t_str_param&r)override{use(r);}
  void Do(t_num_param&r)override{use(r);}
  void Do(t_ptr_reg_soft_param&r){use(r);}
  void Do(t_ptr_reg_raw_param&r)override{use(r);}
  void Do(t_reg_param&r)override{use(r);}
  void Do(t_ptr_raw_param&r)override{use(r);}
  void Do(t_mem_param&r)override{use(r);}
  void Do(t_raw_param&r)override{use(r);}
  void Do(t_ptr_reg_offset_param&r)override{use(r);}
  void Do(t_ptr_reg_param&r)override{use(r);}
  void Do(t_ptr_num_param&r)override{use(r);}
  void Do(t_name_param&r)override{use(r);}
  void Do(t_fptr_reg_soft_param&r)override{use(r);}
  void Do(t_freg_param&r)override{use(r);}
  void Do(t_fptr_raw_param&r)override{use(r);}
  void Do(t_fmem_param&r)override{use(r);}
  void Do(t_fraw_param&r)override{use(r);}
  void Do(t_fptr_reg_param&r)override{use(r);}
  void Do(t_fptr_num_param&r)override{use(r);}
  void use(t_char_param&ref){EstimateFuncIsNoImplForLexer(ref);qap_add_back(cmd_params).set("char","raw",lex2str(ref));}
  /*int debug_work(){
    static int counter=0;
    return counter++;
  }
  void debug_step(){
    static int debug_point=6088;
    if(cmd_params.size()==debug_point){
      debug_point=debug_work();
      int gg=1;
    }
  }*/
  void use(t_str_param&ref){
    //debug_step();counter++;
    qap_add_back(cmd_params).set("string","raw",lex2str(ref));
  }
  void use(t_num_param&ref){
    //debug_step();counter++;
    qap_add_back(cmd_params).set("int","raw",lex2str(ref));
  }
  int counter=0;
  void use(t_ptr_reg_soft_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_reg_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_reg_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_mem_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_reg_offset_param&ref){
    qap_add_back(cmd_params).set("int","ptr|reg|raw",lex2str(ref));
  }
  void use(t_ptr_reg_param&ref){
    qap_add_back(cmd_params).set("int","ptr|reg",lex2str(ref));
  }
  void use(t_ptr_num_param&ref){
    qap_add_back(cmd_params).set("int","ptr|raw",lex2str(ref));
  }
  /*void use(t_fptr_reg_soft_param&r){}
  void use(t_freg_param&r){}
  void use(t_fptr_raw_param&r){}
  void use(t_fmem_param&r){}
  void use(t_fraw_param&r){}
  void use(t_fptr_reg_param&r){}
  void use(t_fptr_num_param&r){}*/
// Пока не реализованные в оценщике/эмиттере (как у int-собратьев)
  void use(t_fptr_reg_soft_param& ref) { qap_add_back(cmd_params).set("float", "fptr|reg", lex2str(ref)); }
  void use(t_fptr_raw_param&      ref) { EstimateFuncIsNoImplForLexer(ref); }

  // Реально заводим в cmd_params (тип "float", категория как у int, но с f-префиксом)
  void use(t_freg_param& ref) {
    qap_add_back(cmd_params).set("float", "freg", lex2str(ref));
  }
  void use(t_fmem_param& ref) {
    qap_add_back(cmd_params).set("float", "fmem", lex2str(ref));
  }
  void use(t_fraw_param& ref) {
    qap_add_back(cmd_params).set("float", "fraw", lex2str(ref));
  }
  void use(t_fptr_reg_param& ref) {
    qap_add_back(cmd_params).set("float", "fptr|reg", lex2str(ref));
  }
  void use(t_fptr_num_param& ref) {
    qap_add_back(cmd_params).set("float", "fptr|raw", lex2str(ref));
  }
  template<class TYPE>void add_param_by_ptr(t_name_param&ref,TYPE*p)
  {
    auto&b=qap_add_back(cmd_params);
    auto type=p->tn.type;
    int offset=0;
    for(int i=0;i<ref.arr.size();i++){
      auto&ex=ref.arr[i];
      offset+=ctti.field2offset(type,ex.field);
      type=ctti.field2type(type,ex.field);
    }
    b.set(type,"ptr|reg|raw",p->get_param(offset));
  }
  void use(t_name_param&ref){
    //if(ref.arr.empty())
    auto n=ref.name.value;
    if(auto*p=get_var_by_name(n)){add_param_by_ptr(ref,p);return;}
    if(auto*p=get_param_by_name(n)){add_param_by_ptr(ref,p);return;}
    if(auto*p=get_member_by_name(n)){add_param_by_ptr(ref,p);return;}
    if(n=="result"){qap_add_back(cmd_params).set(result.type,"result",result.get_presult());return;}
    bool is_reg=qap_find_str(regs,n).size()==1;
    if(!is_reg)if(qap_find_str(fregs,n).size()==1){qap_add_back(cmd_params).set("float","freg",lex2str(ref));return;}
    if(!is_reg)
    {
      #define F(C)if(#C==n){qap_add_back(cmd_params).set("int","raw",IToS(C));return;}
      F(VK_LEFT);F(VK_RIGHT);F(VK_UP);F(VK_DOWN);F(VK_SHIFT);F(VK_CONTROL);F(VK_MENU);
      #undef F
      auto lex=lex2str(ref);
      QapDebugMsg("unknow param: '"+string(lex)+"'.\ncur cmds:\n"+join(this->out,"\n")+"\n\nunknow param: "+string(lex));
      EstimateFuncIsNoImplForLexer(ref);
    }
    qap_add_back(cmd_params).set("int","reg",lex2str(ref));
  }
  // I_PARAM //
  // === I_STAT === //
  void use(t_asmcpplike2016::i_stat&ref){
    ref.Use(*this);
    //#define F(T)if(auto*ptr=T::UberCast(&ref))return use(*ptr);
    //I_STAT_LIST(F);
    //#undef F
  }
  #define F(TYPE)typedef t_asmcpplike2016::TYPE TYPE;
  I_STAT_LIST(F)
  #undef F
  void Do(t_asmcpplike2016::t_cmd_stat&r)override{use(r);}
  void Do(t_asmcpplike2016::t_block_stat&r)override{use(r);}
  void Do(t_asmcpplike2016::t_sep_stat&r)override{use(r);}
  static t_type_and_name get_type_and_name(vector<TAutoPtr<i_param>>&arr){
    t_type_and_name out;
    QapAssert(arr.size()==2);
    auto*pt=t_str_param::UberCast(arr[0].get());QapAssert(pt);
    out.type=get(pt->value);
    auto*pn=t_name_param::UberCast(arr[1].get());QapAssert(pn);
    QapAssert(pn->arr.empty());
    out.name=pn->name.value;
    return out;
  }
  static string get_type(vector<TAutoPtr<i_param>>&arr){
    t_type_and_name out;
    QapAssert(arr.size()==1);
    auto*pt=t_str_param::UberCast(arr[0].get());
    QapAssert(pt);
    return get(pt->value);
  }
  //
  void check_pop_allowed(){QapAssert(!esp_info.inside_call_scope);}
  //
  void use(t_cmd_stat&ref)
  {
    auto cmd=ref.cmd;
    if(!proc_name.empty())if(cmd=="ret")
    {
      emit("jmp("+toCpp(proc_name+"::ret")+");");
      return;
    }
    if(cmd=="PARAM_RESULT")
    {
      QapAssert(ref.arr.size()==1);
      auto*pt=t_str_param::UberCast(ref.arr[0].get());QapAssert(pt);
      auto type=get(pt->value);
      result.set_and_start(*this,type);
      return;
    }
    if(cmd=="VAR")
    {
      QapAssert(ref.arr.size()==2);
      auto tn=get_type_and_name(ref.arr);
      qap_add_back(top.vars).set_and_start(*this,tn);
      return;
    }
    if(cmd=="LOOP_SCOPE")
    {
      QapAssert(ref.arr.size()==0);
      qap_add_back(top.loops).start(*this);
      return;
    }
    if(cmd=="CALLER_SCOPE")
    {
      QapAssert(ref.arr.size()==0);
      qap_add_back(top.callers).start(*this);
      return;
    }
    if(cmd=="VAR_THIS_PTR")
    {
      QapAssert(ref.arr.size()==0);
      emit("VAR(\"int\",this_ptr);mov(this_ptr,ecx);");
      return;
    }
    if(cmd=="PARAM")
    {
      QapAssert(ref.arr.size()==2);
      auto tn=get_type_and_name(ref.arr);
      pos_param-=ctti.type2size(tn.type);QapAssert(pos_param>=0);
      qap_add_back(top.params).set(*this,tn);
      return;
    }
    if(cmd=="MEMBER")
    {
      QapAssert(ref.arr.size()==2);
      auto tn=get_type_and_name(ref.arr);
      qap_add_back(top.members).set(*this,tn);
      pos_member+=ctti.type2size(tn.type);
      return;
    }
    if(cmd=="MOV_EDX_SIZEOF")
    {
      QapAssert(ref.arr.size()==1);
      auto tn=get_type(ref.arr);
      emit("mov(edx,"+to_string(ctti.type2size(tn))+");");
      return;
    }
    //
    cmd_params.clear();
    use_arr(ref.arr);
    //
    if(cmd=="push")
    {
      QapAssert(ref.arr.size()==1);
      QapAssert(cmd_params.size()==1);
      auto&dest=cmd_params[0];
      if(dest.type!="int"&&dest.ast=="ptr|reg|raw")
      {
        auto n=ctti.type2size(dest.type);
        TAutoPtr<t_ptr_reg_offset_param> obj;
        auto r=load_obj_full_v2(obj,dest.expr);
        if(!r.ok){QapDebugMsg(r.msg);TerminateProcess(GetCurrentProcess(),2);}
        int offset=SToI(obj->offset)+n;
        for(int i=0;i<n;i++)
        {
          offset--;
          emit("push(ptr["+obj->reg+IntToStrWithSign(offset)+"]);");
        }
        return;
      }
      if(dest.type!="int")if(dest.ast=="ptr|reg"||dest.ast=="ptr|raw")EstimateFuncIsNoImplForLexer(ref);
    }
    if(cmd=="pop")
    {
      QapAssert(ref.arr.size()==1);
      QapAssert(cmd_params.size()==1);
      auto&dest=cmd_params[0];
      check_pop_allowed();
      auto n=ctti.type2size(dest.type);
      if(dest.ast=="result"){/*qap_add_back(out)="mov(edx,"+dest.expr+");";*/dest.ast="ptr|reg|raw";dest.expr="ptr[edx+0]";}
      if(n>1&&dest.type!="int"&&dest.ast=="ptr|reg|raw")
      {
        TAutoPtr<t_ptr_reg_offset_param> obj;
        string result=load_obj_ex(obj,dest.expr);
        if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
        int offset=SToI(obj->offset);
        for(int i=n-1;i>=0;i--){
          emit("pop(ptr["+obj->reg+IntToStrWithSign(offset)+"]);");
          offset++;
        }
        return;
      }
      if(dest.type!="int")if(dest.ast=="ptr|reg"||dest.ast=="ptr|raw")EstimateFuncIsNoImplForLexer(ref);
    }
    if(cmd=="copy")
    {
      QapAssert(ref.arr.size()==2);
      QapAssert(cmd_params.size()==2);
      auto&dest=cmd_params[0];
      auto&src=cmd_params[1];
      for(;;)
      {
        #define F(T)
        if(dest.ast=="ptr|reg|raw"){
          //if(qap_is_unique_str_from("raw|reg","|",src.ast))
          if("raw"==src.ast||src.ast=="reg")
          {
            if(is_same_str(dest.type,src.type,"int")){
              cmd="mov";break;
            }
          }
        }
        if(dest.ast=="result"){qap_add_back(out)="mov(edx,"+dest.expr+");";dest.ast="ptr|reg|raw";dest.expr="ptr[edx+0]";continue;}
        if(dest.ast=="ptr|reg|raw"&&dest.ast==src.ast){
          auto dest=lex2str(ref.arr[0]);
          auto src=lex2str(ref.arr[1]);
          emit("push("+string(src)+");pop("+string(dest)+");");
          return;
        }
        #undef F
        return;
      }
    }
    if(cmd=="label")
    {
      QapAssert(ref.arr.size()==1);
      QapAssert(cmd_params.size()==1);
      qap_add_back(labels).set(out.size(),cmd_params[0].expr);
      //cmd_params.clear();
    }
    if(cmd=="pushlea"||cmd=="push"){esp_info.n++;}
    qap_add_back(out)=cmd+"("+get_cmd_params_exprs_str()+");";
    /*t_name = ptr_reg_offset or reg or const;
    t_ptr_num = ptr_const
    t_ptr_reg = ptr_reg*/
  }
  static bool qap_is_unique_str_from(const string&s,const string&needle,const string&value){
    return qap_find_str(split(s,needle),value).size()==1;
  }
  static bool is_same_str(const string&a,const string&b,const string&c){return a==b&&b==c;}
  string get_cmd_params_exprs_str()const{
    vector<string> out;
    auto&arr=cmd_params;
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      qap_add_back(out)=ex.expr;
    }
    return join(out,",");
  }
  array<const string*,4> get_cmd_params_exprs_str_v2()const{
    static const string zero="0";
    auto&arr=cmd_params;
    const auto n=arr.size();
    QapAssert(n);
    array<const string*,4> out={
      &arr[0].expr,
      n<2?&zero:&arr[1].expr,
      n<3?&zero:&arr[2].expr,
      n<4?&zero:&arr[3].expr
    };
    return out;
  }
  string norm(const string&cmd)
  {
    auto a=split(cmd,",");
    if(a.size()>4){
      fails+=cmd;
      return "error happen: "+cmd;
    }
    a.resize(4);
    for(int i=0;i<a.size();i++){
      auto&ex=a[i];
      ex=ex.empty()?"0":IToS(SToI(ex));
    }
    return join(a,",");
  }
  string get_cmd_params_exprs_str_v4() {
    const auto& arr = cmd_params;
    const size_t n = arr.size();
    QapAssert(n > 0);

    // Оценка размера с запасом под запятые и добивку нулями до 4 полей
    size_t total_len = 16;
    for (size_t i = 0; i < n; ++i) {
      total_len += arr[i].expr.size() + 1;
    }

    string out;
    out.reserve(total_len);

    int fields = 0;
    bool has_any_delim = false;

    auto append_expr = [&](const string& s) -> bool {
      const char* p = s.data();
      const char* const end = p + s.size();
      bool wrote_any = false;

      while (p < end) {
        // Ищем ближайший '+' или ',' одним сканом
        const char* q = p;
        while (q < end && *q != '+' && *q != ',') {
          ++q;
        }
        if (q > p) {
          out.append(p, static_cast<size_t>(q - p));
          wrote_any = true;
        }
        if (q == end) break;

        has_any_delim = true;
        if (*q == ',') {
          ++fields;
          if (fields >= 4) {
            return false; // > 4 элементов — уходим в общий fallback/norm
          }
          out.push_back(',');
        }
        // '+' просто пропускаем (не копируем)
        p = q + 1;
      }

      if (wrote_any) {
        ++fields;
      }
      return true;
    };

    for (size_t i = 0; i < n; ++i) {
      if (i > 0) {
        if (fields >= 4) {
          return norm(get_cmd_params_exprs_str());
        }
        out.push_back(',');
      }
      if (!append_expr(arr[i].expr)) {
        return norm(get_cmd_params_exprs_str());
      }
    }

    // Если внутри было ',' и нужен строгий формат 4 чисел (как в norm),
    // можно добить нулями до 4 полей; в обычном случае просто дописываем ",0"
    while (fields < 4) {
      out.append(",0", 2);
      ++fields;
    }

    // Если нужно сохранить точное поведение norm() при наличии запятых внутри expr:
    // if (has_any_delim) return norm(out);
    (void)has_any_delim;
    return out;
  }
  string get_cmd_params_exprs_str_v3(){
    auto&arr=cmd_params;
    const auto n=arr.size();
    QapAssert(n);
    for(auto&ex:arr)if(string::npos!=ex.expr.find(",")||string::npos!=ex.expr.find("+")){
      return norm(get_cmd_params_exprs_str());
    }
    string out=arr[0].expr;
    if(n>=2)out+=","+arr[1].expr;else return out+",0,0,0";
    if(n>=3)out+=","+arr[2].expr;else return out+",0,0";
    if(n>=4)return ","+out+arr[3].expr;else return out+",0";
  }
  string get_cmd_params_ast_str()const{
    vector<string> out;
    auto&arr=cmd_params;
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      qap_add_back(out)=ex.ast;
    }
    return join(out,",");
  }
  void use(t_block_stat&ref){frames_push();use_arr(ref.arr);frames_pop();}
  void use(t_sep_stat&ref){int nothing=1;}
  // I_STAT //
  // === I_ITEM === //
  void use(i_item&ref){
    ref.Use(*this);
    //#define F(T)if(auto*ptr=T::UberCast(&ref))return use(*ptr);
    //I_ITEM_LIST(F);
    //#undef F
  }
  #define F(T)typedef t_asmcpplike2016::T T;
  I_ITEM_LIST(F);
  #undef F
  void Do(t_proc_item&r)override{use(r);}
  void Do(t_sep_item&r)override{use(r);}
  void Do(t_struct_item&r)override{use(r);}
  void use(t_proc_item&ref){
    pos_to_zeros();
    auto name=get(ref.name);
    if(split(name,"(").size()>1)
    {
      pos_param=ctti.get_params_size(split(split(name,"(")[1],")")[0]);
    }
    QapAssert(proc_name.empty());
    proc_name=name;
    emit("label("+toCpp(name)+");push(ebp);mov(ebp,esp);");
    frames_push();
    use_arr(ref.arr);
    frames_pop();
    pos_to_zeros();
    QapAssert(!proc_name.empty());
    proc_name.clear();
    emit("label("+toCpp(name+"::ret")+");mov(esp,ebp);pop(ebp);ret();");
  }
  void use(t_sep_item&ref){int nothing=1;}
  void use(t_struct_item&ref){
    auto name=get(ref.name);
    qap_add_back(ctti.structs).name=name;
    use_arr(ref.arr);
  }
  static string get(t_str_item&ref){return BinString::fullCppStr2RawStr(ref.value);}
  static string toCpp(const string&s){return "\""+CppString(s).data+"\"";}
  void use(t_field&ref)
  {
    auto name=get(ref.name);
    auto type=get(ref.type);
    auto&b=ctti.structs.back();
    auto&f=qap_add_back(b.fields);
    f.name=name;
    f.type=type;
  }
  // I_ITEM //
  // === MAIN === //
  void use(t_asmcpplike2016&ref)
  {
    use_arr(ref.arr);
  }
public:
  typedef t_asmcpplike2016::i_stat i_stat;
  void emit(const string&code)
  {
    vector<TAutoPtr<i_stat>> arr;
    auto r=load_obj_full_v2(arr,code);
    if(!r.ok){QapDebugMsg(r.msg);TerminateProcess(GetCurrentProcess(),2);}
    struct t_string_holder{
      std::string_view&var;
      std::string_view old;
      t_string_holder(std::string_view&cl_code,const std::string&nc):var(cl_code),old(cl_code){var=nc;}
     ~t_string_holder(){var=old;}
    } string_holder(cl_code,code);
    use_arr(arr);
    int gg=1;
  }
public:
  //stage2
  vector<string> lines;
  unordered_map<string,string> cmds_types;
  unordered_map<string,string> reg_ids;
  std::string_view src_line;std::string_view cl_code;
  void update_cmds()
  {
    if(cmds_types.size())return;
    for(int i=0;i<cmds.size();i++)
    {
      auto&ex=cmds[i];
      TAutoPtr<t_asm_core::t_cmd_stat> obj;
      //auto result=load_obj_ex(obj,ex+";");
      //if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
      auto r=load_obj_full_v2(obj,ex+";",true);
      if(!r.ok){QapDebugMsg(r.msg);break;}
      auto&arr=obj->arr;
      vector<string> params;
      qap_add_back(params)=obj->cmd;
      for(int i=0;i<arr.size();i++)
      {
        auto*ptr=arr[i].get();
        string t;
        struct t_param2type:i_param::i_visitor{
          const char*ptype=nullptr;
          void Do(t_char_param&r)override{}
          void Do(t_str_param&r)override{}
          void Do(t_num_param&r)override{}
          void Do(t_ptr_reg_soft_param&r){ptype="ptr|reg";}
          void Do(t_ptr_reg_raw_param&r)override{ptype="ptr|reg|raw";}
          void Do(t_reg_param&r)override{ptype="reg";}
          void Do(t_ptr_raw_param&r)override{ptype="ptr|raw";}
          void Do(t_mem_param&r)override{ptype="ptr|raw";}
          void Do(t_raw_param&r)override{ptype="raw";}
          void Do(t_ptr_reg_offset_param&r)override{}
          void Do(t_ptr_reg_param&r)override{}
          void Do(t_ptr_num_param&r)override{}
          void Do(t_name_param&r)override{}
          void Do(t_fptr_reg_soft_param& ref) {ptype="fptr|reg";}
          void Do(t_fptr_raw_param&      ref) {}

          // Реально заводим в cmd_params (тип "float", категория как у int, но с f-префиксом)
          void Do(t_freg_param& ref) {ptype="freg";}
          void Do(t_fmem_param& ref){ptype="fmem";}
          void Do(t_fraw_param& ref){ptype="fraw";}
          void Do(t_fptr_reg_param& ref) {ptype="fptr|reg";}
          void Do(t_fptr_num_param& ref) {ptype="fptr|raw";}
        };
        t_param2type v;
        ptr->Use(v);
        //#define F(S,T)if(auto*p=T::UberCast(ptr)){t=S;}
        //F("ptr|reg"    ,t_ptr_reg_soft_param);
        //F("ptr|reg|raw",t_ptr_reg_raw_param);
        //F("reg"        ,t_reg_param);
        //F("ptr|raw",    t_ptr_raw_param);
        //F("ptr|raw",    t_mem_param);
        //F("raw",        t_raw_param);
        //#undef F
        //if(t.empty())EstimateFuncIsNoImplForLexer(arr[i]);
        if(!v.ptype)EstimateFuncIsNoImplForLexer(arr[i]);
        qap_add_back(params)=v.ptype;
      }
      //qap_add_back(cmds_types)=join(params,",");
      cmds_types[join(params,",")]=to_string(i);
    }
  }
};













struct t_asm_core_stage2:t_asm_core{
  void update_labels(){
    const auto*p="label(";
    size_t pos=~0;
    for(auto&ex:out){
      pos++;
      if(ex[0]!='l')continue;
      if(ex.find(p)!=0)continue;
      auto L=ex.substr(6,ex.size()-6-2);
      auto r=name2label_v2(L);
      r.p->pos=pos;
    }
  }
  void esp_optimizer(vector<string>&lines){
    auto parse_esp_delta=[](const string&s,long long&out)->bool{
      if(s=="inc(esp);"){out=1;return true;}
      if(s=="dec(esp);"){out=-1;return true;}
      auto try_arg=[&](const char*prefix,long long sign)->bool{
        size_t plen=strlen(prefix);
        if(s.size()<=plen+2)return false;
        if(s.compare(0,plen,prefix)!=0)return false;
        if(s.compare(s.size()-2,2,");")!=0)return false;
        string arg=s.substr(plen,s.size()-plen-2);
        if(arg.empty())return false;
        char*endp=nullptr;
        long long val=strtoll(arg.c_str(),&endp,0); // 0 понимает и десятичные, и 0x...
        if(endp!=arg.c_str()+arg.size())return false; // не число (например, регистр или переменная)
        out=sign*val;
        return true;
      };
      if(try_arg("add(esp,",+1))return true;
      if(try_arg("sub(esp,",-1))return true;
      return false;
    };

    vector<string> out;
    out.reserve(lines.size());
    long long delta=0;

    auto flush=[&](){
      if(delta==0)return;
      if(delta==1)out.push_back("inc(esp);");
      else if(delta==-1)out.push_back("dec(esp);");
      else if(delta>0)out.push_back("add(esp,"+std::to_string(delta)+");");
      else out.push_back("sub(esp,"+std::to_string(-delta)+");");
      delta=0;
    };

    for(size_t i=0;i<lines.size();i++){
      long long d=0;
      if(parse_esp_delta(lines[i],d)){
        delta+=d;
      }else{
        flush();
        out.push_back(std::move(lines[i]));
      }
    }
    flush();
    int dt=lines.size()-out.size();
    lines.swap(out);
  }
  void esp_opt2(vector<string>&lines){
    auto parse_esp_delta=[](const string&s,long long&out)->bool{
      if(s=="inc(esp);"){out=1;return true;}
      if(s=="dec(esp);"){out=-1;return true;}
      auto try_arg=[&](const char*prefix,long long sign)->bool{
        size_t plen=strlen(prefix);
        if(s.size()<=plen+2)return false;
        if(s.compare(0,plen,prefix)!=0)return false;
        if(s.compare(s.size()-2,2,");")!=0)return false;
        auto arg=string_view(s).substr(plen,s.size()-plen-2);
        if(arg.empty())return false;
        int val=0;
        if(!fast_atoi_sv(arg,val))return false;
        //char*endp=nullptr;
        //long long val=strtoll(arg,&endp,0);
        //if(endp!=arg.c_str()+arg.size())return false;
        out=sign*val;
        return true;
      };
      if(try_arg("add(esp,",+1))return true;
      if(try_arg("sub(esp,",-1))return true;
      return false;
    };

    auto has_prefix=[](const string&s,const char*p)->bool{
      size_t n=strlen(p);
      return s.size()>=n && s.compare(0,n,p)==0;
    };

    auto can_sink_esp_past=[&](const string&s)->bool{
      if(s.size()<2 || s.compare(s.size()-2,2,");")!=0)return false;
      if(has_prefix(s,"mov(err,"))return false; // системный вызов / барьер
      if(s.find("esp")!=string::npos)return false; // любая косвенная/прямая связь с esp
      return (
        #define F(add,CODE)has_prefix(s,#add"(")||
        F(add  ,a+b )\
        F(sub  ,a-b )\
        F(mul  ,a*b )\
        F(div  ,b?a/b:0 )\
        F(mod  ,b?a%b:0 )\
        F(eq   ,a==b)\
        F(neq  ,a!=b)\
        F(less ,a<b )\
        F(more ,a>b )\
        F(nless ,a>=b )\
        F(nmore ,a<=b )\
        F(bwxor,a^b )\
        F(bwor ,a|b )\
        F(bwand,a&b )\
        F(or   ,a||b)\
        F(and  ,a&&b)\
        F(shr  ,a>>b)\
        F(shl  ,a<<b)\
        F(ushr  ,unsigned(a)>>b)\
        F(ushl  ,unsigned(a)<<b)\
        //
        #undef F
        has_prefix(s,"mov(") ||
        has_prefix(s,"lea(") ||
        has_prefix(s,"inc(") ||
        has_prefix(s,"dec("));
    };

    vector<string> out;
    out.reserve(lines.size());
    long long delta=0;

    auto flush=[&](){
      if(delta==0)return;
      if(delta==1)out.push_back("inc(esp);");
      else if(delta==-1)out.push_back("dec(esp);");
      else if(delta>0)out.push_back("add(esp,"+std::to_string(delta)+");");
      else out.push_back("sub(esp,"+std::to_string(-delta)+");");
      delta=0;
    };

    for(size_t i=0;i<lines.size();i++){
      long long d=0;
      if(parse_esp_delta(lines[i],d)){
        delta+=d;
      }else if(delta!=0 && can_sink_esp_past(lines[i])){
        out.push_back(std::move(lines[i]));
      }else{
        flush();
        out.push_back(std::move(lines[i]));
      }
    }
    flush();
    int dt=lines.size()-out.size();
    lines.swap(out);
  }
  void optimiz_get_ecx(vector<string>&lines){
    // паттерн:
    //   pushlea(ptr[ebp-X]);
    //   lea(ecx,ptr[ebp-Y]);
    //   call("func_mat4::get_ecx()");
    //   mov(eax,ptr[ebp-X]);
    //   mov(ptr[ebp-Z],eax);
    // замена:
    //   lea(eax,ptr[ebp-Y]);
    //   mov(ptr[ebp-Z],eax);

    auto parse_ebp_slot=[](const string&s,const char*prefix,const char*suffix,string&slot)->bool{
      size_t plen=strlen(prefix);
      size_t slen=strlen(suffix);
      if(s.size()<=plen+slen)return false;
      if(s.compare(0,plen,prefix)!=0)return false;
      if(s.compare(s.size()-slen,slen,suffix)!=0)return false;
      slot=s.substr(plen,s.size()-plen-slen);
      if(slot.empty())return false;
      // ожидаем смещение вида ebp-21 или ebp+8 (без пробелов)
      if(slot.compare(0,3,"ebp")!=0)return false;
      if(slot.size()<5 || (slot[3]!='-' && slot[3]!='+'))return false;
      for(size_t i=4;i<slot.size();i++){
        if(!isdigit((unsigned char)slot[i]))return false;
      }
      return true;
    };

    auto parse_mov_mem_eax=[parse_ebp_slot](const string&s,string&slot)->bool{
      return parse_ebp_slot(s,"mov(ptr[","],eax);",slot);
    };
    auto f=[](const string_view&s,const string_view&a,const string_view&b)->bool{
      if(s.find(a)!=0)return false;
      if(s.find(b)+b.size()!=s.size())return false;
      return true;
    };
    vector<string> out;
    out.reserve(lines.size());

    size_t i=0;
    while(i<lines.size()){
      bool detecter=i+4<lines.size()&&lines[i+2][0]=='c'&&(
        f(lines[i+2],"call(\"func_","::get_ecx()\");")||
        f(lines[i+2],"call(\"func_","::get_ptr()\");")
      );
      string x1,y,x2,z;
      bool case_a=detecter&&
         parse_ebp_slot(lines[i],"pushlea(ptr[","]);",x1) &&
         parse_ebp_slot(lines[i+1],"lea(ecx,ptr[","]);",y) &&
         //(
         //  f(lines[i+2],"call(\"func_","::get_ecx()\");") ||
         //  f(lines[i+2],"call(\"func_","::get_ptr()\");") 
         //)&&
         parse_ebp_slot(lines[i+3],"mov(eax,ptr[","]);",x2) &&
         x1==x2 &&
         parse_ebp_slot(lines[i+4],"mov(ptr[","],eax);",z);
      if(case_a){
        out.push_back("lea(eax,ptr["+y+"]);");
        out.push_back("mov(ptr["+z+"],eax);");
        out.push_back("dec(esp);");
        i+=5;
        continue;
      }
      bool case_b=detecter&&
         parse_ebp_slot(lines[i],"pushlea(ptr[","]);",x1) &&
         parse_ebp_slot(lines[i+1],"lea(ecx,ptr[","]);",y) &&
         //(
         //  f(lines[i+2],"call(\"func_","::get_ecx()\");") ||
         //  f(lines[i+2],"call(\"func_","::get_ptr()\");") 
         //)&&
         lines[i+3]=="inc(esp);" &&
         parse_ebp_slot(lines[i+4],"push(ptr[","]);",z);
      if(case_b)case_b=(z==x1);
      if(case_b){
        //out.push_back("inc(esp);");
        out.push_back("pushlea(ptr["+y+"]);");
        i+=5;
      }else{
        out.push_back(std::move(lines[i]));
        i+=1;
      }
    }
    
    int dt=lines.size()-out.size();
    lines.swap(out);
  }
  void use(i_param&ref){
    struct t_vis:i_param::i_visitor{
      t_asm_core_stage2&core;
      t_vis(t_asm_core_stage2&core):core(core){}
      void Do(t_char_param&r)override{core.use(r);}
      void Do(t_str_param&r)override{core.use(r);}
      void Do(t_num_param&r)override{core.use(r);}
      void Do(t_ptr_reg_soft_param&r){core.use(r);}
      void Do(t_ptr_reg_raw_param&r)override{core.use(r);}
      void Do(t_reg_param&r)override{core.use(r);}
      void Do(t_ptr_raw_param&r)override{core.use(r);}
      void Do(t_mem_param&r)override{core.use(r);}
      void Do(t_raw_param&r)override{core.use(r);}
      void Do(t_ptr_reg_offset_param&r)override{core.use(r);}
      void Do(t_ptr_reg_param&r)override{core.use(r);}
      void Do(t_ptr_num_param&r)override{core.use(r);}
      void Do(t_name_param&r)override{core.use(r);}
      void Do(t_fptr_reg_soft_param&r)override{core.use(r);}
      void Do(t_freg_param&r)override{core.use(r);}
      void Do(t_fptr_raw_param&r)override{core.use(r);}
      void Do(t_fmem_param&r)override{core.use(r);}
      void Do(t_fraw_param&r)override{core.use(r);}
      void Do(t_fptr_reg_param&r)override{core.use(r);}
      void Do(t_fptr_num_param&r)override{core.use(r);}
    } v(*this);
    ref.Use(v);
    //#define F(T)if(auto*ptr=T::UberCast(&ref))return use(*ptr);
    //I_PARAM_LIST(F);
    //#undef F
  };
  void use(t_char_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_str_param&ref){
    auto lex=this->src_line.substr(ref.beg,ref.end-ref.beg);//lex2str(ref);
    auto r=name2label_v2(lex);
    if(r.n!=1){
      //QapDebugMsg("not found(but found "+IToS(r.n)+" times) unique label with name: "+lex);
      fails+="not found(but found "+IToS(r.n)+" times) unique label with name: "+string(lex)+"\n";
      return;
    }
    qap_add_back(cmd_params).set("int","raw",IToS(r.p->pos));
  }
  void use(t_num_param&ref){qap_add_back(cmd_params).set("int","raw",ref.value.value);}
  void use(t_ptr_reg_soft_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_reg_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_reg_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_mem_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_raw_param&ref){EstimateFuncIsNoImplForLexer(ref);}
  void use(t_ptr_reg_offset_param&ref){qap_add_back(cmd_params).set("int","ptr|reg|raw",reg2id(ref.reg)+","+ref.offset);}
  void use(t_ptr_reg_param&ref){qap_add_back(cmd_params).set("int","ptr|reg",reg2id(ref.reg));}
  void use(t_ptr_num_param&ref){qap_add_back(cmd_params).set("int","ptr|raw",ref.num);}
  void use(t_fptr_reg_soft_param& ref) { qap_add_back(cmd_params).set("float", "fptr|reg", reg2id(ref.arg)); }
  void use(t_fptr_raw_param&      ref) { EstimateFuncIsNoImplForLexer(ref); }
  void use(t_freg_param& ref) {
    qap_add_back(cmd_params).set("float", "freg", reg2id(ref.arg));
  }
  void use(t_fmem_param& ref) {
    { EstimateFuncIsNoImplForLexer(ref); }//qap_add_back(cmd_params).set("float", "fmem", lex2str(ref));
  }
  void use(t_fraw_param& ref) {
    { EstimateFuncIsNoImplForLexer(ref); }//qap_add_back(cmd_params).set("float", "fraw", ref.value.value);
  }
  void use(t_fptr_reg_param& ref) {
    qap_add_back(cmd_params).set("float", "fptr|reg", reg2id(ref.reg));
  }
  void use(t_fptr_num_param& ref) {
    qap_add_back(cmd_params).set("float", "fptr|raw", ref.num);
  }
  void use(t_name_param&ref){
    auto&n=ref.name.value;
    if(n[0]=='x'){qap_add_back(cmd_params).set("float","freg",reg2id(n));return;}
    qap_add_back(cmd_params).set("int","reg",reg2id(n));
  }
  void use(t_cmd_stat&ref)
  {
    auto&arr=ref.arr;
    cmd_params.clear();
    if(ref.cmd=="f_i2f"){
      qap_add_back(cmd_params).set("float",ref.cmd,ref.cmd);
    }else qap_add_back(cmd_params).set("int",ref.cmd,ref.cmd);
    
    if(ref.cmd!="label")
    {
      for(int i=0;i<arr.size();i++)
      {
        auto&ex=*arr[i].get();
        use(ex);
      }
    }
    auto cmdt=get_cmd_params_ast_str();
    cmd_params[0].expr=cmdt2id(cmdt);
    /*if(get_cmd_params_exprs_str_v4()!=norm(get_cmd_params_exprs_str())){
      QapNoWay();for(;;);
    }*/
    qap_add_back(lines)=get_cmd_params_exprs_str_v4();
    //auto str_cmd=get_cmd_params_exprs_str_v3();
    /*if(norm_fast(str_cmd)!=norm(str_cmd)){
      QapNoWay();for(;;);
    }*/
    //qap_add_back(lines)=norm_fast_v2(str_cmd);
  }
  string cmdt2id(const string&t)const{
    auto it=cmds_types.find(t);
    if(it==cmds_types.end()){
      return "error! cmd not found: '"+t+"'\n";
    }
    //auto v=qap_find_str(cmds_types,t);
    //bool is_single=v.size()==1;
    //QapAssert(is_single);
    return it->second;
  }

  /*int reg2id_int(const string& reg) const {
    auto it = reg_ids.find(reg);
    return (it == reg_ids.end()) ? -1 : it->second;
  }*/
  const string&reg2id(const string& reg) const {
    static string minus_one="-1";
    //static vector<string> arr;
    //arr.push_back(reg);
    auto it = reg_ids.find(reg);
    auto&rv=(it == reg_ids.end()) ? minus_one : it->second;
    /*if(reg2id_orig(reg)!=rv){
      QapNoWay();for(;;);
    }*/
    return rv;
  }

  static inline bool fast_atoi_sv(const std::string_view sv, int& out) noexcept {
    const char* p = sv.data();
    const char* const end = p + sv.size();
    if (p == end) return false;

    int sign = 1;
    if (*p == '-') {
      sign = -1;
      ++p;
    } else if (*p == '+') {
      ++p;
    }
    if (p == end) return false;

    // Работаем в uint32_t, чтобы аккуратно дотянуть до INT_MIN (-2147483648)
    uint32_t acc = 0;
    const uint32_t limit = (sign < 0) ? 2147483648u : 2147483647u;
    const uint32_t cutoff = limit / 10u;
    const uint32_t cutlim = limit % 10u;

    for (; p != end; ++p) {
      const unsigned d = static_cast<unsigned>(*p) - '0';
      if (d > 9u) return false;
      if (acc > cutoff || (acc == cutoff && d > cutlim)) return false;
      acc = acc * 10u + d;
    }

    out = (sign < 0) ? -static_cast<int>(acc) : static_cast<int>(acc);
    return true;
  }
  string norm_fast_v2(const std::array<const string*,4>&cmd) {
    int a;fast_atoi_sv(*cmd[0],a);
    int b;fast_atoi_sv(*cmd[1],b);
    int c;fast_atoi_sv(*cmd[2],c);
    int d;fast_atoi_sv(*cmd[3],d);
    /*int idx = 0;
    size_t start = 0;
    for (size_t i = 0; i <= cmd.size() && idx < 4; ++i) {
      if (i == cmd.size() || cmd[i] == ',') {
        if(i>start)fast_atoi_sv(cmd.substr(start,i-start),v[idx]); // или from_chars
        ++idx;
        start = i + 1;
      }
    }
    if (idx == 4 && start < cmd.size()) {
      fails += cmd;
      return "error happen: " + string(cmd);
    }*/
    char buf[128];
    snprintf(buf, sizeof(buf), "%d,%d,%d,%d", a,b,c,d);
    return string(buf);
  }
  string norm_fast(const std::string_view& cmd) {
    int v[4] = {0, 0, 0, 0};
    int idx = 0;
    size_t start = 0;
    for (size_t i = 0; i <= cmd.size() && idx < 4; ++i) {
      if (i == cmd.size() || cmd[i] == ',') {
        if(i>start)fast_atoi_sv(cmd.substr(start,i-start),v[idx]); // или from_chars
        ++idx;
        start = i + 1;
      }
    }
    if (idx == 4 && start < cmd.size()) {
      fails += cmd;
      return "error happen: " + string(cmd);
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "%d,%d,%d,%d", v[0], v[1], v[2], v[3]);
    return string(buf);
  }
  string reg2id_orig(const string&reg)const{
    auto v=qap_find_str(regs,reg);
    bool is_reg=v.size()==1;
    //QapAssert(is_reg);
    if(!is_reg){
      return "in cmdt2id reg is not found with name: '"+reg+"'\n";
    }
    auto id=v[0];
    return IToS(id);
  }
};

void UberInfoBox(const string&caption,const string&text);

//bool is_ok(string s){string head="{\"ok\":"+BToS(true)+",";return head==s.substr(0,head.size());}

//#include "GlobalEnv.inl"


//#include "GlobalEnv.inl"
#if(0)
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>

// ------------------------------------------------------------------
// Парсер командной строки с корректной обработкой кавычек.
// Возвращает вектор аргументов БЕЗ argv[0] (имя exe), т.е. только
// пользовательские аргументы.
// ------------------------------------------------------------------
namespace ds20261206{
// Конвертация wide -> narrow (UTF-8 или ANSI — по вкусу; здесь ANSI для совместимости с string).
static std::string WideToNarrow(const wchar_t* w)
{
  if(!w) return std::string();
  int len = WideCharToMultiByte(CP_ACP, 0, w, -1, nullptr, 0, nullptr, nullptr);
  if(len <= 0) return std::string();
  std::string s(len - 1, '\0');
  WideCharToMultiByte(CP_ACP, 0, w, -1, &s[0], len, nullptr, nullptr);
  return s;
}

struct CmdArgs
{
  std::vector<std::string> args;   // пользовательские аргументы (без argv[0])
  bool hide        = false;        // --HIDE / HIDE
  bool toStdout    = false;        // --STDOUT / - / --
  std::string outFile;             // --OUT <file>  или  -o <file>
  std::string inputFile;           // первый позиционный
};

// Ручной запасной парсер — на случай, если CommandLineToArgvW недоступен.
// Корректно обрабатывает кавычки ("...") и пробелы вне кавычек.
static std::vector<std::string> SplitCommandLine(const std::string& cmd)
{
  std::vector<std::string> out;
  std::string cur;
  bool inQuotes = false;
  for(size_t i = 0; i < cmd.size(); ++i)
  {
    char c = cmd[i];
    if(c == '"')
    {
      inQuotes = !inQuotes;
      continue; // кавычки не включаем в токен
    }
    if(!inQuotes && (c == ' ' || c == '\t'))
    {
      if(!cur.empty()) { out.push_back(cur); cur.clear(); }
      continue;
    }
    cur.push_back(c);
  }
  if(!cur.empty()) out.push_back(cur);
  return out;
}

static CmdArgs ParseCmdLine()
{
  CmdArgs r;

  // Предпочитаем GetCommandLineW + CommandLineToArgvW: это ровно то,
  // что делает CRT, и оно корректно обрабатывает кавычки и экранирование.
  std::vector<std::string> argv;
  int argcW = 0;
  LPWSTR* argvW = CommandLineToArgvW(GetCommandLineW(), &argcW);
  if(argvW && argcW > 0)
  {
    // argvW[0] — имя exe, пропускаем.
    for(int i = 1; i < argcW; ++i)
      argv.push_back(WideToNarrow(argvW[i]));
    LocalFree(argvW);
  }
  else
  {
    // Запасной путь — вручную из lpCmdLine.
    argv = SplitCommandLine(std::string(GlobalEnv::Get().lpCmdLine));
  }

  for(size_t i = 0; i < argv.size(); ++i)
  {
    const std::string& a = argv[i];

    if(a == "--HIDE" || a == "HIDE" || a == "-hide")
    {
      r.hide = true;
    }
    else if(a == "--STDOUT" || a == "-" || a == "--")
    {
      r.toStdout = true;
    }
    else if(a == "--OUT" || a == "-o" || a == "/out")
    {
      if(i + 1 < argv.size())
      {
        r.outFile = argv[++i];
      }
      else
      {
        QapDebugMsg("--OUT requires a filename argument");
        TerminateProcess(GetCurrentProcess(), 2);
      }
    }
    else if(!a.empty() && a[0] == '-' && a != "-")
    {
      // неизвестный флаг — можно предупредить или игнорировать
      QapDebugMsg("Unknown option: " + a);
      TerminateProcess(GetCurrentProcess(), 2);
    }
    else
    {
      // позиционный аргумент — имя входного файла
      if(r.inputFile.empty())
        r.inputFile = a;
      else
      {
        QapDebugMsg("Unexpected extra argument: " + a);
        TerminateProcess(GetCurrentProcess(), 2);
      }
    }
  }

  // Значения по умолчанию
  if(r.inputFile.empty())
    r.inputFile = "asm2mashkod2016.h";// or qapcppout.asm?

  // Если ни stdout, ни out-файл не заданы — по умолчанию mashkod.asm
  if(!r.toStdout && r.outFile.empty())
    r.outFile = "mashkod.asm";

  return r;
}

void main2026(IEnvRTTI&Env,struct t_conv_cpp2asm(*)=0)
{
  CmdArgs cmd = ParseCmdLine();
  t_asmcpplike2016 tree;
  string result=load_obj_ex(Env,tree,file_get_contents(cmd.inputFile));
  if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
  //auto s=QapPublicUberFullSaverProtoToStr(Env,QapRawUberObject(block));
  //auto&a0=block.body.arr[0];
  //auto*p=a0.get();
  t_asm_core core(Env);
  #define F(CODE)core.emit(#CODE)
  F(jmp("begin"););
  core.use(tree);
  F(label("begin");{VAR("int",var_eax);pushlea(var_eax);push(ecx);call("func_main(int)");add(esp,2);mov(eax,var_eax);}mov(err,1););
  #undef F
  auto out=join(core.out,"\n");
  auto&cs2=(t_asm_core_stage2&)core;cs2.update_cmds();
  for(int i=0;i<core.out.size();i++){
    auto&ex=core.out[i];
    t_asm_core::t_cmd_stat obj;
    auto result=load_obj_ex(Env,obj,ex);
    if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
    cs2.use(obj);
  }
  auto lines=join(core.lines,"\n");
  //auto cmds_types=join(core.cmds_types,"\n");
  auto text="/*\n"+lines+"\n*/\n"+out;
  int gg=1;
  while(!text.empty() && text.back() == '\n')
    text.pop_back();

  // ---- Вывод ----
  if(cmd.toStdout)
  {
    // Перенаправление в stdout. Пишем «сырое» содержимое + перевод строки,
    // чтобы shell-редирект (>) дал корректный файл.
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if(hOut && hOut != INVALID_HANDLE_VALUE)
    {
      DWORD written = 0;
      WriteFile(hOut, text.data(), (DWORD)text.size(), &written, nullptr);
      WriteFile(hOut, "\n", 1, &written, nullptr);
    }
    else
    {
      // fallback: через CRT
      fwrite(text.data(), 1, text.size(), stdout);
      fputc('\n', stdout);
      fflush(stdout);
    }
  }
  else
  {
    // В файл (указанный пользователем или дефолтный)
    file_put_contents(cmd.outFile, text);
  }

  if(!cmd.hide)
  {
    UberInfoBox("result", text);
    TerminateProcess(GetCurrentProcess(), 0);
  }
}
}

void main2016(IEnvRTTI&Env)
{
  t_asmcpplike2016 tree;
  string result=load_obj_ex(Env,tree,file_get_contents("asm2mashkod2016.h"));
  if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
  //auto s=QapPublicUberFullSaverProtoToStr(Env,QapRawUberObject(block));
  //auto&a0=block.body.arr[0];
  //auto*p=a0.get();
  t_asm_core core(Env);
  #define F(CODE)core.emit(#CODE)
  F(jmp("begin"););
  core.use(tree);
  F(label("begin");{VAR("int",var_eax);pushlea(var_eax);push(ecx);call("func_main(int)");add(esp,2);mov(eax,var_eax);}mov(err,1););
  #undef F
  auto out=join(core.out,"\n");
  auto&cs2=(t_asm_core_stage2&)core;cs2.update_cmds();
  for(int i=0;i<core.out.size();i++){
    auto&ex=core.out[i];
    t_asm_core::t_cmd_stat obj;
    auto result=load_obj_ex(Env,obj,ex);
    if(!is_ok(result)){QapDebugMsg(result);TerminateProcess(GetCurrentProcess(),2);}
    cs2.use(obj);
  }
  auto lines=join(core.lines,"\n");
  //auto cmds_types=join(core.cmds_types,"\n");
  auto text="/*\n"+lines+"\n*/\n"+out;
  int gg=1;
  file_put_contents("mashkod.asm",text);
  auto cmdline=string(GlobalEnv::Get().lpCmdLine);
  auto last_param=cmdline.empty()?"":split(cmdline," ").back();
  if(last_param!="HIDE"){
    UberInfoBox("result",text);
    TerminateProcess(GetCurrentProcess(),0);
  }
}

namespace
{
  struct ThisCompileUnit:public ICompileUnit
  {
    const char*get_filename()const
    {
      return __FILE__;
    }
    virtual void RegAll(IEnvRTTI&Env)
    {
      #define F(CLASS){Sys$$<CLASS>::GetRTTI(Env);};;
      #define LIST(F)\
        F(TType)
      //===+>>>LIST
      LIST(F);
      //<<<+===LIST
      #undef LIST
      #undef F
      QapLexerRegAll(Env);
      RegAllCppLex(Env);
    }
    void Run(IEnvRTTI&Env)
    {
      ds20261206::main2026(Env);
    }
    ThisCompileUnit(){
      
    }
  };
  ThisCompileUnit ThisUnit;
}
#endif