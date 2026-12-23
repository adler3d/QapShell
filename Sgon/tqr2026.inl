// 502.897918 ms
struct t_qap_run_v3:public t_node_base{
  //===>>===i_str_item_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_str_item_raw)\
    ADD(t_str_item_hex)\
    ADD(t_str_item_num)\
    ADD(t_str_item_fix)\
  ADDEND()
  class i_str_item;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_str_item_visitor{
  public:
    typedef t_qap_run_v3::i_str_item i_str_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_qap_run_v3::U U;//typedef t_qap_run_v3::U U;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #ifdef QAP_FAST_UBERCAST
    template<class TYPE,class Visitor>
    struct Is:public Visitor{
      TYPE*ptr{};
    public:
      #define ADD(U)void Do(U&r){ptr=std::is_same<U,TYPE>::value?(TYPE*)&r:nullptr;}
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    };
    template<class TYPE>
    static TYPE*UberCast(i_str_item*p){
      if(!p)return nullptr;Is<TYPE,i_str_item_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_str_item*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_str_item_visitor{
  //  void Do(t_str_item_raw&r){}
  //  void Do(t_str_item_hex&r){}
  //  void Do(t_str_item_num&r){}
  //  void Do(t_str_item_fix&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_str_item_visitor
  struct i_str_item:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_str_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_str_item
  public:
    typedef i_str_item_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_str_item()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_str_item_raw);
        F(t_str_item_hex);
        F(t_str_item_num);
        F(t_str_item_fix);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  //===>>===i_char_item_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_char_item_raw)\
    ADD(t_char_item_hex)\
    ADD(t_char_item_num)\
    ADD(t_char_item_fix)\
  ADDEND()
  class i_char_item;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_char_item_visitor{
  public:
    typedef t_qap_run_v3::i_char_item i_char_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_qap_run_v3::U U;//typedef t_qap_run_v3::U U;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #ifdef QAP_FAST_UBERCAST
    template<class TYPE,class Visitor>
    struct Is:public Visitor{
      TYPE*ptr{};
    public:
      #define ADD(U)void Do(U&r){ptr=std::is_same<U,TYPE>::value?(TYPE*)&r:nullptr;}
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    };
    template<class TYPE>
    static TYPE*UberCast(i_char_item*p){
      if(!p)return nullptr;Is<TYPE,i_char_item_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_char_item*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_char_item_visitor{
  //  void Do(t_char_item_raw&r){}
  //  void Do(t_char_item_hex&r){}
  //  void Do(t_char_item_num&r){}
  //  void Do(t_char_item_fix&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_char_item_visitor
  struct i_char_item:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_char_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_char_item
  public:
    typedef i_char_item_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_char_item()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_char_item_raw);
        F(t_char_item_hex);
        F(t_char_item_num);
        F(t_char_item_fix);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  //===>>===i_sep_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_sep_seq)\
    ADD(t_c_comment)\
    ADD(t_cpp_comment)\
  ADDEND()
  class i_sep;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_sep_visitor{
  public:
    typedef t_qap_run_v3::i_sep i_sep;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_qap_run_v3::U U;//typedef t_qap_run_v3::U U;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #ifdef QAP_FAST_UBERCAST
    template<class TYPE,class Visitor>
    struct Is:public Visitor{
      TYPE*ptr{};
    public:
      #define ADD(U)void Do(U&r){ptr=std::is_same<U,TYPE>::value?(TYPE*)&r:nullptr;}
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    };
    template<class TYPE>
    static TYPE*UberCast(i_sep*p){
      if(!p)return nullptr;Is<TYPE,i_sep_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_sep*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_sep_visitor{
  //  void Do(t_sep_seq&r){}
  //  void Do(t_c_comment&r){}
  //  void Do(t_cpp_comment&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_sep_visitor
  struct i_sep:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_sep)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_sep
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_sep
  public:
    typedef i_sep_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_sep()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_sep_seq);
        F(t_c_comment);
        F(t_cpp_comment);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  //===>>===i_qap_param_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_qap_param_epilogue)\
    ADD(t_qap_param_clfrom)\
    ADD(t_qap_param_cpplike)\
    ADD(t_qap_param_out)\
    ADD(t_qap_param_inp)\
    ADD(t_qap_param_from)\
    ADD(t_qap_param_args)\
    ADD(t_qap_param_mode)\
  ADDEND()
  class i_qap_param;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_qap_param_visitor{
  public:
    typedef t_qap_run_v3::i_qap_param i_qap_param;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_qap_run_v3::U U;//typedef t_qap_run_v3::U U;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #ifdef QAP_FAST_UBERCAST
    template<class TYPE,class Visitor>
    struct Is:public Visitor{
      TYPE*ptr{};
    public:
      #define ADD(U)void Do(U&r){ptr=std::is_same<U,TYPE>::value?(TYPE*)&r:nullptr;}
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    };
    template<class TYPE>
    static TYPE*UberCast(i_qap_param*p){
      if(!p)return nullptr;Is<TYPE,i_qap_param_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_qap_param*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_qap_param_visitor{
  //  void Do(t_qap_param_epilogue&r){}
  //  void Do(t_qap_param_clfrom&r){}
  //  void Do(t_qap_param_cpplike&r){}
  //  void Do(t_qap_param_out&r){}
  //  void Do(t_qap_param_inp&r){}
  //  void Do(t_qap_param_from&r){}
  //  void Do(t_qap_param_args&r){}
  //  void Do(t_qap_param_mode&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_qap_param_visitor
  struct i_qap_param:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_qap_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_qap_param
  public:
    typedef i_qap_param_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_qap_param()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_qap_param_epilogue);
        F(t_qap_param_clfrom);
        F(t_qap_param_cpplike);
        F(t_qap_param_out);
        F(t_qap_param_inp);
        F(t_qap_param_from);
        F(t_qap_param_args);
        F(t_qap_param_mode);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  typedef array<char,2> ARRAY2char;
  typedef array<char,4> ARRAY4char;
  struct t_str_item_raw:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_raw)PARENT(i_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item_raw
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item_raw
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_str_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("\"\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B!#[]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item_hex:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_hex)PARENT(i_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(ARRAY2char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item_hex
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item_hex
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_str_item_hex",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\x");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09afAF"));
      ok=dev.go_any_arr_char(body,g_static_var_1);$(ok,",gen_dips(\"09AFaf\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item_num:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_num)PARENT(i_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(ARRAY2char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item_num
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item_num
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_str_item_num",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\u");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
      ok=dev.go_any_arr_char(body,g_static_var_1);$(ok,",\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item_fix:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_fix)PARENT(i_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item_fix
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item_fix
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_str_item_fix",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr("tfbrn\\\"\'"+gen_dips("07"));
      ok=dev.go_any_char(body,g_static_var_1);$(ok,",gen_dips(\"07\")+\"\\\"'\\\\bfnrt\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item:public t_node_base{
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_str_item)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(vector<TAutoPtr<i_str_item>>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_str_item::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("\"");$(ok,",\"\\\"\"");
        if(!ok)return ok;
        ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_str_item>>,gen_dips(\"\\x00\\t\\x0B!#\\xFF\")");
        if(!ok)return ok;
        ok=dev.go_const("\"");$(ok,",\"\\\"\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_str_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_char_item_raw:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_raw)PARENT(i_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item_raw
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item_raw
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_char_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("'\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B&([]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item_hex:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_hex)PARENT(i_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(ARRAY2char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item_hex
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item_hex
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_char_item_hex",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\x");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09afAF"));
      ok=dev.go_any_arr_char(body,g_static_var_1);$(ok,",gen_dips(\"09AFaf\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item_num:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_num)PARENT(i_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(ARRAY4char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item_num
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item_num
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_char_item_num",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\u");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
      ok=dev.go_any_arr_char(body,g_static_var_1);$(ok,",\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item_fix:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_fix)PARENT(i_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(char,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item_fix
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item_fix
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_char_item_fix",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\\");$(ok,",\"\\\\\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr("tfbrn\\\"\'"+gen_dips("07"));
      ok=dev.go_any_char(body,g_static_var_1);$(ok,",gen_dips(\"07\")+\"\\\"'\\\\bfnrt\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item:public t_node_base{
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_char_item)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<i_char_item>,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_char_item::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("'");$(ok,",\"'\"");
        if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"TAutoPtr<i_char_item>,gen_dips(\"\\x00\\t\\x0B&(\\xFF\")");
        if(!ok)return ok;
        ok=dev.go_const("'");$(ok,",\"'\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_char_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"'\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sep_seq:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_seq)PARENT(i_sep)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep_seq
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep_seq
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_sep_seq",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(" \t\r\n");
      ok=dev.go_any(body,g_static_var_0);$(ok,",\" \\t\\r\\n\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_c_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_c_comment)PARENT(i_sep)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_c_comment
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_c_comment
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_c_comment",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("/*");$(ok,",\"/\"");
      if(!ok)return ok;
      ok=dev.go_end(body,"*/");$(ok,",\"*\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_cpp_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_cpp_comment)PARENT(i_sep)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_cpp_comment
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_cpp_comment
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_cpp_comment",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("//");$(ok,",\"/\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(dip_inv("\n"));
      {bool ok=dev.go_any(body,g_static_var_1);$(ok,",gen_dips(\"\\x00\\t\\x0B\\xFF\")");}
      return ok;
    }
  };
  struct t_sep:public t_node_base{
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_sep)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(vector<TAutoPtr<i_sep>>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_sep::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_sep>>,\"\\t\\n\\r /\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_sep",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_name:public t_node_base{
    struct t_keyword:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_keyword)OWNER(t_name)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_keyword
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_keyword
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_name::t_keyword",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("new,delete,default,consteval,false,true,nullptr,this,struct,class,for,if,while,do,const,constexpr,else,operator,auto,continue,break,return,goto,virtual,override,public,private,protected,friend,template,typedef,using,namespace,decltype",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",gen_dips(\"agnprw\")+\"i\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_name)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(char,A,DEF,$,$)\
    ADDVAR(string,B,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_name::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr(gen_dips("azAZ")+"_$@");
        ok=dev.go_any_char(A,g_static_var_0);$(ok,",gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        static const auto g_static_var_1=CharMask::fromStr(gen_dips("azAZ09")+"_$@");
        {bool ok=dev.go_any(B,g_static_var_1);$(ok,",gen_dips(\"09@Zaz\")+\"$_\"");}
        return ok;
      }
    };
    struct t_impl_ex:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl_ex)OWNER(t_name)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_impl,impl,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl_ex
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl_ex
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_name::t_impl_ex",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_diff<t_keyword>(impl);$(ok,"diff<t_keyword>!t_impl,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_keyword)\
    F(t_impl   )\
    F(t_impl_ex)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_name)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_name
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_name
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_name",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl_ex>(value);$(ok,"t_impl_ex,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_string:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_string)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_string
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_string
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_string",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\"");$(ok,",\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_str<vector<TAutoPtr<i_str_item>>>(value);$(ok,"vector<TAutoPtr<i_str_item>>,gen_dips(\"\\x00\\t\\x0B!#\\xFF\")");}
      ok=dev.go_const("\"");$(ok,",\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_cppeater:public t_node_base{
    //===>>===i_item_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_sep_item)\
      ADD(t_s_item)\
      ADD(t_c_item)\
      ADD(t_code_item)\
      ADD(t_div_item)\
      ADD(t_block_item)\
    ADDEND()
    class i_item;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_item_visitor{
    public:
      typedef t_cppeater::i_item i_item;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_cppeater::U U;//typedef t_cppeater::U U;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #ifdef QAP_FAST_UBERCAST
      template<class TYPE,class Visitor>
      struct Is:public Visitor{
        TYPE*ptr{};
      public:
        #define ADD(U)void Do(U&r){ptr=std::is_same<U,TYPE>::value?(TYPE*)&r:nullptr;}
        LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
        #undef ADD
      };
      template<class TYPE>
      static TYPE*UberCast(i_item*p){
        if(!p)return nullptr;Is<TYPE,i_item_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_item*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_item_visitor{
    //  void Do(t_sep_item&r){}
    //  void Do(t_s_item&r){}
    //  void Do(t_c_item&r){}
    //  void Do(t_code_item&r){}
    //  void Do(t_div_item&r){}
    //  void Do(t_block_item&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_item_visitor
    struct i_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_item
    public:
      typedef i_item_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_item()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_sep_item);
          F(t_s_item);
          F(t_c_item);
          F(t_code_item);
          F(t_div_item);
          F(t_block_item);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_sep_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_sep_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_sep_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_sep_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_s_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_s_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_s_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_s_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_s_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_str<t_str_item::t_impl>(value);$(ok,"t_str_item::t_impl,\"\\\"\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_c_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_c_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_c_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_c_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_c_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_str<t_char_item::t_impl>(value);$(ok,"t_char_item::t_impl,\"'\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_code_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_code_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,code,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_code_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_code_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_code_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr(gen_dips("AZaz09")+"+-*?<>[](),.:;~!@#$_=%^&\\|");
        ok=dev.go_any(code,g_static_var_0);$(ok,",gen_dips(\"#&(.0_az\")+\"!|~\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_div_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_div_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_div_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_div_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_div_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("/");$(ok,",\"/\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_block_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_block_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<t_cppeater>,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_block_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_block_item
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_qap_run_v3::t_cppeater::t_block_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"TAutoPtr<t_cppeater>,\"{\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_sep_item  )\
    F(t_s_item    )\
    F(t_c_item    )\
    F(t_code_item )\
    F(t_div_item  )\
    F(t_block_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_cppeater)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(vector<TAutoPtr<i_item>>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_cppeater
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_cppeater
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_cppeater",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_item>>,gen_dips(\"\\t\\n _a|\")+\"\\r~\"");}
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  // epilogue_from_tab_name
  struct t_qap_param_epilogue:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_epilogue)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(t_string,tab_name,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_epilogue
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_epilogue
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_epilogue",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("epilogue");$(ok,",\"e\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(tab_name);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // cpplike_from_tab_name
  struct t_qap_param_clfrom:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_clfrom)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(t_string,tab_name,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_clfrom
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_clfrom
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_clfrom",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("clfrom");$(ok,",\"c\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(tab_name);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // cpplike_code
  struct t_qap_param_cpplike:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_cpplike)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(string,body,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_cpplike
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_cpplike
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_cpplike",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("cpplike");$(ok,",\"c\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_str<t_cppeater>(body);$(ok,"t_cppeater,\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // out_tab_name
  struct t_qap_param_out:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_out)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(t_string,tab_name,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_out
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_out
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_out",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("out");$(ok,",\"o\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(tab_name);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // inp_string
  struct t_qap_param_inp:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_inp)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(string,body,DEF,$,$)\
  ADDVAR(t_sep,$sep5,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_inp
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_inp
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_inp",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("inp");$(ok,",\"i\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      ok=dev.go_str<vector<TAutoPtr<t_cppeater::i_item>>>(body);$(ok,"vector<TAutoPtr<t_cppeater::i_item>>,\"{\"");
      if(!ok)return ok;
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep5);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // inp_from_tab_name
  struct t_qap_param_from:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_from)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(t_string,tab_name,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_from
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_from
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_from",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("from");$(ok,",\"f\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(tab_name);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // args_from_string
  struct t_qap_param_args:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_args)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(string,body,DEF,$,$)\
  ADDVAR(t_sep,$sep5,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_args
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_args
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_args",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("args");$(ok,",\"a\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      ok=dev.go_str<vector<TAutoPtr<t_cppeater::i_item>>>(body);$(ok,"vector<TAutoPtr<t_cppeater::i_item>>,\"{\"");
      if(!ok)return ok;
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep5);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  // app_mode
  struct t_qap_param_mode:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_mode)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(t_string,str,DEF,$,$)\
  ADDVAR(t_sep,$sep3,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_mode
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_mode
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param_mode",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("mode");$(ok,",\"m\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(str);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  struct t_qap_param:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(TAutoPtr<i_qap_param>,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_qap_run_v3::t_qap_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const(">:");$(ok,",\">\"");
      if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"TAutoPtr<i_qap_param>,\"acefimo\"");
      if(!ok)return ok;
      return ok;
    }
  };
#define DEF_PRO_NESTED(F)\
  /*<DEF_PRO_NESTED>*/\
  F(t_str_item_raw      )\
  F(t_str_item_hex      )\
  F(t_str_item_num      )\
  F(t_str_item_fix      )\
  F(t_str_item          )\
  F(t_char_item_raw     )\
  F(t_char_item_hex     )\
  F(t_char_item_num     )\
  F(t_char_item_fix     )\
  F(t_char_item         )\
  F(t_sep_seq           )\
  F(t_c_comment         )\
  F(t_cpp_comment       )\
  F(t_sep               )\
  F(t_name              )\
  F(t_string            )\
  F(t_cppeater          )\
  F(t_qap_param_epilogue)\
  F(t_qap_param_clfrom  )\
  F(t_qap_param_cpplike )\
  F(t_qap_param_out     )\
  F(t_qap_param_inp     )\
  F(t_qap_param_from    )\
  F(t_qap_param_args    )\
  F(t_qap_param_mode    )\
  F(t_qap_param         )\
  /*</DEF_PRO_NESTED>*/
#define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_run_v3)
#define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
ADDBEG()\
ADDVAR(vector<t_qap_param>,arr,DEF,$,$)\
ADDVAR(t_sep,sep,DEF,$,$)\
ADDEND()
//=====+>>>>>t_qap_run_v3
#include "QapGenStructNoTemplate.inl"
//<<<<<+=====t_qap_run_v3
public:
  bool go(i_dev&dev){
    t_fallback $(dev,"t_qap_run_v3",nullptr,this,__LINE__);
    auto&ok=$.ok;if(!ok)return ok;
    ok=dev.go_auto(arr);$(ok,"vector<t_qap_param>,\">\"");
    if(!ok)return ok;
    ok=dev.go_const(">:qap:run");$(ok,",\">\"");
    if(!ok)return ok;
    {bool ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
    return ok;
  }
public:
};
void t_qap_run_v3::i_str_item::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,4> lex={
    F(t_str_item_raw,gen_dips("\x00\t\x0B!#[]\xFF")),
    F(t_str_item_hex,"\\"),
    F(t_str_item_num,"\\"),
    F(t_str_item_fix,"\\")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_qap_run_v3::i_char_item::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,4> lex={
    F(t_char_item_raw,gen_dips("\x00\t\x0B&([]\xFF")),
    F(t_char_item_hex,"\\"),
    F(t_char_item_num,"\\"),
    F(t_char_item_fix,"\\")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_qap_run_v3::i_sep::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,3> lex={
    F(t_sep_seq,"\t\n\r "),
    F(t_c_comment,"/"),
    F(t_cpp_comment,"/")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_qap_run_v3::i_qap_param::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,8> lex={
    F(t_qap_param_epilogue,"e"),
    F(t_qap_param_clfrom,"c"),
    F(t_qap_param_cpplike,"c"),
    F(t_qap_param_out,"o"),
    F(t_qap_param_inp,"i"),
    F(t_qap_param_from,"f"),
    F(t_qap_param_args,"a"),
    F(t_qap_param_mode,"m")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_qap_run_v3::t_cppeater::i_item::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,6> lex={
    F(t_sep_item,"\t\n\r /"),
    F(t_s_item,"\""),
    F(t_c_item,"'"),
    F(t_code_item,gen_dips("#&(.0_az")+"!|~"),
    F(t_div_item,"/"),
    F(t_block_item,"{")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
/*
//list of types:
F(t_qap_run_v3)
//app:
adler3d.github.io/test2013/
//code:
return decodeURIComponent(POST['data'].split("\n").join(""));
//data:
t%5fqap%5frun%5fv3%7b%0a%20%20typedef%20array%3cchar%2c2%3e%20ARRAY2char%3b%0a%2
0%20typedef%20array%3cchar%2c4%3e%20ARRAY4char%3b%0a%20%20t%5fstr%5fitem%5fraw%3
ai%5fstr%5fitem%7b%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%22%5c%22%5c%
5c%5cn%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fitem%5fhex%3ai%5fstr%5fitem%7b%
0a%20%20%20%20%22%5c%5cx%22%0a%20%20%20%20ARRAY2char%20body%3dany%5farr%5fchar%2
8gen%5fdips%28%2209afAF%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fitem%5fnum%3ai
%5fstr%5fitem%7b%0a%20%20%20%20%22%5c%5cu%22%0a%20%20%20%20ARRAY2char%20body%3da
ny%5farr%5fchar%28gen%5fdips%28%2209%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fi
tem%5ffix%3ai%5fstr%5fitem%7b%0a%20%20%20%20%22%5c%5c%22%0a%20%20%20%20char%20bo
dy%3dany%5fchar%28%22tfbrn%5c%5c%5c%22%5c%27%22%2bgen%5fdips%28%2207%22%29%29%3b
%0a%20%20%7d%0a%20%20t%5fstr%5fitem%7b%0a%20%20%20%20t%5fimpl%7b%0a%20%20%20%20%
20%20%22%5c%22%22%0a%20%20%20%20%20%20vector%3cTAutoPtr%3ci%5fstr%5fitem%3e%3e%2
0arr%3b%0a%20%20%20%20%20%20%22%5c%22%22%0a%20%20%20%20%7d%0a%20%20%20%20string%
20value%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5fraw%3
ai%5fchar%5fitem%7b%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%22%27%5c%5c
%5cn%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5fhex%3ai%5fchar%5fitem%7b%
0a%20%20%20%20%22%5c%5cx%22%0a%20%20%20%20ARRAY2char%20body%3dany%5farr%5fchar%2
8gen%5fdips%28%2209afAF%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5fnum%3a
i%5fchar%5fitem%7b%0a%20%20%20%20%22%5c%5cu%22%0a%20%20%20%20ARRAY4char%20body%3
dany%5farr%5fchar%28gen%5fdips%28%2209%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%
5fitem%5ffix%3ai%5fchar%5fitem%7b%0a%20%20%20%20%22%5c%5c%22%0a%20%20%20%20char%
20body%3dany%5fchar%28%22tfbrn%5c%5c%5c%22%5c%27%22%2bgen%5fdips%28%2207%22%29%2
9%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%7b%0a%20%20%20%20t%5fimpl%7b%0a%20%20%2
0%20%20%20%22%27%22%0a%20%20%20%20%20%20TAutoPtr%3ci%5fchar%5fitem%3e%20body%3b%
0a%20%20%20%20%20%20%22%27%22%0a%20%20%20%20%7d%0a%20%20%20%20string%20value%3ds
tr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fsep%5fseq%3ai%5fsep%7b%0a%20%2
0%20%20string%20body%3dany%28%22%20%5ct%5cr%5cn%22%29%3b%0a%20%20%7d%0a%20%20t%5
fc%5fcomment%3ai%5fsep%7b%0a%20%20%20%20%22%2f%2a%22%0a%20%20%20%20string%20body
%3dend%28%22%2a%2f%22%29%3b%0a%20%20%7d%0a%20%20t%5fcpp%5fcomment%3ai%5fsep%7b%0
a%20%20%20%20%22%2f%2f%22%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%22%5c
n%22%29%29%3f%3b%0a%20%20%7d%0a%20%20t%5fsep%7b%0a%20%20%20%20t%5fimpl%7b%0a%20%
20%20%20%20%20vector%3cTAutoPtr%3ci%5fsep%3e%3e%20arr%3b%0a%20%20%20%20%7d%0a%20
%20%20%20string%20value%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fnam
e%7b%0a%20%20%20%20t%5fkeyword%7b%0a%20%20%20%20%20%20string%20value%3dany%5fstr
%5ffrom%5fvec%28split%28%22new%2cdelete%2cdefault%2cconsteval%2cfalse%2ctrue%2cn
ullptr%2cthis%2cstruct%2cclass%2cfor%2cif%2cwhile%2cdo%2cconst%2cconstexpr%2cels
e%2coperator%2cauto%2ccontinue%2cbreak%2creturn%2cgoto%2cvirtual%2coverride%2cpu
blic%2cprivate%2cprotected%2cfriend%2ctemplate%2ctypedef%2cusing%2cnamespace%2cd
ecltype%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%7b%0a%2
0%20%20%20%20%20char%20A%3dany%5fchar%28gen%5fdips%28%22azAZ%22%29%2b%22%5f%24%4
0%22%29%3b%0a%20%20%20%20%20%20string%20B%3dany%28gen%5fdips%28%22azAZ09%22%29%2
b%22%5f%24%40%22%29%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%5fex%7b%0a%20
%20%20%20%20%20t%5fimpl%20impl%3ddiff%3ct%5fkeyword%3e%28%29%3b%0a%20%20%20%20%7
d%0a%20%20%20%20string%20value%3dstr%3ct%5fimpl%5fex%3e%28%29%3b%0a%20%20%7d%0a%
20%20t%5fstring%7b%0a%20%20%20%20%22%5c%22%22%0a%20%20%20%20string%20value%3dstr
%3cvector%3cTAutoPtr%3ci%5fstr%5fitem%3e%3e%3e%28%29%3f%3b%0a%20%20%20%20%22%5c%
22%22%0a%20%20%7d%0a%20%20using%20%22%20%22%20as%20t%5fsep%3b%0a%20%20t%5fcppeat
er%7b%0a%20%20%20%20t%5fsep%5fitem%3ai%5fitem%7b%0a%20%20%20%20%20%20t%5fsep%20s
ep%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fs%5fitem%3ai%5fitem%7b%0a%20%20%20%20%
20%20string%20value%3dstr%3ct%5fstr%5fitem%3a%3at%5fimpl%3e%28%29%3b%0a%20%20%20
%20%7d%0a%20%20%20%20t%5fc%5fitem%3ai%5fitem%7b%0a%20%20%20%20%20%20string%20val
ue%3dstr%3ct%5fchar%5fitem%3a%3at%5fimpl%3e%28%29%3b%0a%20%20%20%20%7d%0a%20%20%
20%20t%5fcode%5fitem%3ai%5fitem%7b%0a%20%20%20%20%20%20string%20code%3dany%28gen
%5fdips%28%22AZaz09%22%29%2b%22%2b%2d%2a%3f%3c%3e%5b%5d%28%29%2c%2e%3a%3b%7e%21%
40%23%24%5f%3d%25%5e%26%5c%5c%7c%22%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fdi
v%5fitem%3ai%5fitem%7b%0a%20%20%20%20%20%20%22%2f%22%0a%20%20%20%20%7d%0a%20%20%
20%20t%5fblock%5fitem%3ai%5fitem%7b%0a%20%20%20%20%20%20TAutoPtr%3ct%5fcppeater%
3e%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20%22%7b%22%0a%20%20%20%20vector%3cTA
utoPtr%3ci%5fitem%3e%3e%20arr%3f%3b%0a%20%20%20%20%22%7d%22%0a%20%20%7d%0a%20%20
%2f%2f%20epilogue%5ffrom%5ftab%5fname%0a%20%20t%5fqap%5fparam%5fepilogue%3ai%5fq
ap%5fparam%7b%0a%20%20%20%20%22epilogue%22%0a%20%20%20%20%22%20%22%3f%0a%20%20%2
0%20t%5fstring%20tab%5fname%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2
f%2f%20cpplike%5ffrom%5ftab%5fname%0a%20%20t%5fqap%5fparam%5fclfrom%3ai%5fqap%5f
param%7b%0a%20%20%20%20%22clfrom%22%0a%20%20%20%20%22%20%22%3f%0a%20%20%20%20t%5
fstring%20tab%5fname%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%20
cpplike%5fcode%0a%20%20t%5fqap%5fparam%5fcpplike%3ai%5fqap%5fparam%7b%0a%20%20%2
0%20%22cpplike%22%0a%20%20%20%20%22%20%22%3f%0a%20%20%20%20string%20body%3dstr%3
ct%5fcppeater%3e%28%29%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%
20out%5ftab%5fname%0a%20%20t%5fqap%5fparam%5fout%3ai%5fqap%5fparam%7b%0a%20%20%2
0%20%22out%22%0a%20%20%20%20%22%20%22%3f%0a%20%20%20%20t%5fstring%20tab%5fname%3
b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%20inp%5fstring%0a%20%20t
%5fqap%5fparam%5finp%3ai%5fqap%5fparam%7b%0a%20%20%20%20%22inp%22%0a%20%20%20%20
%22%20%22%3f%0a%20%20%20%20%22%7b%22%0a%20%20%20%20string%20body%3dstr%3cvector%
3cTAutoPtr%3ct%5fcppeater%3a%3ai%5fitem%3e%3e%3e%28%29%3b%0a%20%20%20%20%22%7d%2
2%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%20inp%5ffrom%5ftab%5fnam
e%0a%20%20t%5fqap%5fparam%5ffrom%3ai%5fqap%5fparam%7b%0a%20%20%20%20%22from%22%0
a%20%20%20%20%22%20%22%3f%0a%20%20%20%20t%5fstring%20tab%5fname%3b%0a%20%20%20%2
0%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%20args%5ffrom%5fstring%0a%20%20t%5fqap%
5fparam%5fargs%3ai%5fqap%5fparam%7b%0a%20%20%20%20%22args%22%0a%20%20%20%20%22%2
0%22%3f%0a%20%20%20%20%22%7b%22%0a%20%20%20%20string%20body%3dstr%3cvector%3cTAu
toPtr%3ct%5fcppeater%3a%3ai%5fitem%3e%3e%3e%28%29%3b%0a%20%20%20%20%22%7d%22%0a%
20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20%2f%2f%20app%5fmode%0a%20%20t%5fqap%
5fparam%5fmode%3ai%5fqap%5fparam%7b%0a%20%20%20%20%22mode%22%0a%20%20%20%20%22%2
0%22%3f%0a%20%20%20%20t%5fstring%20str%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d
%0a%20%20t%5fqap%5fparam%7b%0a%20%20%20%20%22%3e%3a%22%0a%20%20%20%20TAutoPtr%3c
i%5fqap%5fparam%3e%20body%3b%0a%20%20%7d%0a%20%20vector%3ct%5fqap%5fparam%3e%20a
rr%3b%0a%20%20%22%3e%3aqap%3arun%22%0a%20%20t%5fsep%20sep%3f%3b%0a%7d
*/
struct t_ast2json_conv:  t_qap_run_v3::i_str_item::i_visitor,
  t_qap_run_v3::i_char_item::i_visitor,
  t_qap_run_v3::i_sep::i_visitor,
  t_qap_run_v3::t_cppeater::i_item::i_visitor,
  t_qap_run_v3::i_qap_param::i_visitor{
/*  F(t_qap_run_v3::t_str_item_raw)
  F(t_qap_run_v3::t_str_item_hex)
  F(t_qap_run_v3::t_str_item_num)
  F(t_qap_run_v3::t_str_item_fix)
  F(t_qap_run_v3::t_str_item::t_impl)
  F(t_qap_run_v3::t_str_item)
  F(t_qap_run_v3::t_char_item_raw)
  F(t_qap_run_v3::t_char_item_hex)
  F(t_qap_run_v3::t_char_item_num)
  F(t_qap_run_v3::t_char_item_fix)
  F(t_qap_run_v3::t_char_item::t_impl)
  F(t_qap_run_v3::t_char_item)
  F(t_qap_run_v3::t_sep_seq)
  F(t_qap_run_v3::t_c_comment)
  F(t_qap_run_v3::t_cpp_comment)
  F(t_qap_run_v3::t_sep::t_impl)
  F(t_qap_run_v3::t_sep)
  F(t_qap_run_v3::t_name::t_keyword)
  F(t_qap_run_v3::t_name::t_impl)
  F(t_qap_run_v3::t_name::t_impl_ex)
  F(t_qap_run_v3::t_name)
  F(t_qap_run_v3::t_string)
  F(t_qap_run_v3::t_cppeater::t_sep_item)
  F(t_qap_run_v3::t_cppeater::t_s_item)
  F(t_qap_run_v3::t_cppeater::t_c_item)
  F(t_qap_run_v3::t_cppeater::t_code_item)
  F(t_qap_run_v3::t_cppeater::t_div_item)
  F(t_qap_run_v3::t_cppeater::t_block_item)
  F(t_qap_run_v3::t_cppeater)
  F(t_qap_run_v3::t_qap_param_epilogue)
  F(t_qap_run_v3::t_qap_param_clfrom)
  F(t_qap_run_v3::t_qap_param_cpplike)
  F(t_qap_run_v3::t_qap_param_out)
  F(t_qap_run_v3::t_qap_param_inp)
  F(t_qap_run_v3::t_qap_param_from)
  F(t_qap_run_v3::t_qap_param_args)
  F(t_qap_run_v3::t_qap_param_mode)
  F(t_qap_run_v3::t_qap_param)
  F(t_qap_run_v3)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_qap_run_v3::t_str_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_str_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_str_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_str_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_str_item::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_str_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item::t_impl&r){
    out.begin_object();
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_char_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_sep_seq&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_seq");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_c_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_c_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cpp_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_cpp_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_sep::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_sep&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_name::t_keyword&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_name::t_impl&r){
    out.begin_object();
    out.key("A");
    Do(r.A);
    out.key("B");
    Do(r.B);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_name::t_impl_ex&r){
    out.begin_object();
    out.key("impl");
    Do(r.impl);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_name&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_string&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_sep_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_item");poly=false;}
    out.key("sep");
    Do(r.sep);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_s_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_s_item");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_c_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_c_item");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_code_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_code_item");poly=false;}
    out.key("code");
    Do(r.code);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_div_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_div_item");poly=false;}
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater::t_block_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_block_item");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_cppeater&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_epilogue&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_epilogue");poly=false;}
    out.key("tab_name");
    Do(r.tab_name);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_clfrom&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_clfrom");poly=false;}
    out.key("tab_name");
    Do(r.tab_name);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_cpplike&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_cpplike");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_out&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_out");poly=false;}
    out.key("tab_name");
    Do(r.tab_name);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_inp&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_inp");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_from&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_from");poly=false;}
    out.key("tab_name");
    Do(r.tab_name);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_args&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_args");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param_mode&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_qap_param_mode");poly=false;}
    out.key("str");
    Do(r.str);
    out.end_object();
  }
  void Do(t_qap_run_v3::t_qap_param&r){
    out.begin_object();
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_qap_run_v3&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.key("sep");
    Do(r.sep);
    out.end_object();
  }
};
struct t_ast_vistor:  t_qap_run_v3::i_str_item::i_visitor,
  t_qap_run_v3::i_char_item::i_visitor,
  t_qap_run_v3::i_sep::i_visitor,
  t_qap_run_v3::t_cppeater::i_item::i_visitor,
  t_qap_run_v3::i_qap_param::i_visitor{
/*  F(t_qap_run_v3::t_str_item_raw)
  F(t_qap_run_v3::t_str_item_hex)
  F(t_qap_run_v3::t_str_item_num)
  F(t_qap_run_v3::t_str_item_fix)
  F(t_qap_run_v3::t_str_item::t_impl)
  F(t_qap_run_v3::t_str_item)
  F(t_qap_run_v3::t_char_item_raw)
  F(t_qap_run_v3::t_char_item_hex)
  F(t_qap_run_v3::t_char_item_num)
  F(t_qap_run_v3::t_char_item_fix)
  F(t_qap_run_v3::t_char_item::t_impl)
  F(t_qap_run_v3::t_char_item)
  F(t_qap_run_v3::t_sep_seq)
  F(t_qap_run_v3::t_c_comment)
  F(t_qap_run_v3::t_cpp_comment)
  F(t_qap_run_v3::t_sep::t_impl)
  F(t_qap_run_v3::t_sep)
  F(t_qap_run_v3::t_name::t_keyword)
  F(t_qap_run_v3::t_name::t_impl)
  F(t_qap_run_v3::t_name::t_impl_ex)
  F(t_qap_run_v3::t_name)
  F(t_qap_run_v3::t_string)
  F(t_qap_run_v3::t_cppeater::t_sep_item)
  F(t_qap_run_v3::t_cppeater::t_s_item)
  F(t_qap_run_v3::t_cppeater::t_c_item)
  F(t_qap_run_v3::t_cppeater::t_code_item)
  F(t_qap_run_v3::t_cppeater::t_div_item)
  F(t_qap_run_v3::t_cppeater::t_block_item)
  F(t_qap_run_v3::t_cppeater)
  F(t_qap_run_v3::t_qap_param_epilogue)
  F(t_qap_run_v3::t_qap_param_clfrom)
  F(t_qap_run_v3::t_qap_param_cpplike)
  F(t_qap_run_v3::t_qap_param_out)
  F(t_qap_run_v3::t_qap_param_inp)
  F(t_qap_run_v3::t_qap_param_from)
  F(t_qap_run_v3::t_qap_param_args)
  F(t_qap_run_v3::t_qap_param_mode)
  F(t_qap_run_v3::t_qap_param)
  F(t_qap_run_v3)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_qap_run_v3::t_str_item_raw&r){
  }
  void Do(t_qap_run_v3::t_str_item_hex&r){
  }
  void Do(t_qap_run_v3::t_str_item_num&r){
  }
  void Do(t_qap_run_v3::t_str_item_fix&r){
  }
  void Do(t_qap_run_v3::t_str_item::t_impl&r){
  }
  void Do(t_qap_run_v3::t_str_item&r){
  }
  void Do(t_qap_run_v3::t_char_item_raw&r){
  }
  void Do(t_qap_run_v3::t_char_item_hex&r){
  }
  void Do(t_qap_run_v3::t_char_item_num&r){
  }
  void Do(t_qap_run_v3::t_char_item_fix&r){
  }
  void Do(t_qap_run_v3::t_char_item::t_impl&r){
  }
  void Do(t_qap_run_v3::t_char_item&r){
  }
  void Do(t_qap_run_v3::t_sep_seq&r){
  }
  void Do(t_qap_run_v3::t_c_comment&r){
  }
  void Do(t_qap_run_v3::t_cpp_comment&r){
  }
  void Do(t_qap_run_v3::t_sep::t_impl&r){
  }
  void Do(t_qap_run_v3::t_sep&r){
  }
  void Do(t_qap_run_v3::t_name::t_keyword&r){
  }
  void Do(t_qap_run_v3::t_name::t_impl&r){
  }
  void Do(t_qap_run_v3::t_name::t_impl_ex&r){
  }
  void Do(t_qap_run_v3::t_name&r){
  }
  void Do(t_qap_run_v3::t_string&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_sep_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_s_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_c_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_code_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_div_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater::t_block_item&r){
  }
  void Do(t_qap_run_v3::t_cppeater&r){
  }
  void Do(t_qap_run_v3::t_qap_param_epilogue&r){
  }
  void Do(t_qap_run_v3::t_qap_param_clfrom&r){
  }
  void Do(t_qap_run_v3::t_qap_param_cpplike&r){
  }
  void Do(t_qap_run_v3::t_qap_param_out&r){
  }
  void Do(t_qap_run_v3::t_qap_param_inp&r){
  }
  void Do(t_qap_run_v3::t_qap_param_from&r){
  }
  void Do(t_qap_run_v3::t_qap_param_args&r){
  }
  void Do(t_qap_run_v3::t_qap_param_mode&r){
  }
  void Do(t_qap_run_v3::t_qap_param&r){
  }
  void Do(t_qap_run_v3&r){
  }
};