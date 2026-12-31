// 1545.052975 ms
struct t_simple_stat_lex:public t_node_base{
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
    typedef t_simple_stat_lex::i_str_item i_str_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_simple_stat_lex::U U;//typedef t_simple_stat_lex::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_str_item)OWNER(t_simple_stat_lex)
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
    typedef t_simple_stat_lex::i_char_item i_char_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_simple_stat_lex::U U;//typedef t_simple_stat_lex::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_char_item)OWNER(t_simple_stat_lex)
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
    typedef t_simple_stat_lex::i_sep i_sep;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_simple_stat_lex::U U;//typedef t_simple_stat_lex::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_sep)OWNER(t_simple_stat_lex)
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
  //===>>===i_expr_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_int_expr)\
    ADD(t_char_expr)\
    ADD(t_bool_expr)\
    ADD(t_string_expr)\
    ADD(t_real_expr)\
    ADD(t_var_expr)\
    ADD(t_block_expr)\
    ADD(t_call_expr)\
  ADDEND()
  class i_expr;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_expr_visitor{
  public:
    typedef t_simple_stat_lex::i_expr i_expr;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_simple_stat_lex::U U;//typedef t_simple_stat_lex::U U;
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
    static TYPE*UberCast(i_expr*p){
      if(!p)return nullptr;Is<TYPE,i_expr_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_expr*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_expr_visitor{
  //  void Do(t_int_expr&r){}
  //  void Do(t_char_expr&r){}
  //  void Do(t_bool_expr&r){}
  //  void Do(t_string_expr&r){}
  //  void Do(t_real_expr&r){}
  //  void Do(t_var_expr&r){}
  //  void Do(t_block_expr&r){}
  //  void Do(t_call_expr&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_expr_visitor
  struct i_expr:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_expr
  public:
    typedef i_expr_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_expr()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_int_expr);
        F(t_char_expr);
        F(t_bool_expr);
        F(t_string_expr);
        F(t_real_expr);
        F(t_var_expr);
        F(t_block_expr);
        F(t_call_expr);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  //===>>===i_stat_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_var_stat)\
    ADD(t_sep_stat)\
    ADD(t_block_stat)\
    ADD(t_expr_stat)\
    ADD(t_set_oper_stat)\
    ADD(t_func_stat)\
    ADD(t_oper_stat)\
    ADD(t_ret_stat)\
    ADD(t_null_stat)\
    ADD(t_postfix_oper_stat)\
    ADD(t_break_stat)\
    ADD(t_continue_stat)\
    ADD(t_for_stat)\
    ADD(t_if_stat)\
    ADD(t_struct_stat)\
    ADD(t_template_stat)\
    ADD(t_emit_stat)\
  ADDEND()
  class i_stat;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_stat_visitor{
  public:
    typedef t_simple_stat_lex::i_stat i_stat;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_simple_stat_lex::U U;//typedef t_simple_stat_lex::U U;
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
    static TYPE*UberCast(i_stat*p){
      if(!p)return nullptr;Is<TYPE,i_stat_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_stat*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_stat_visitor{
  //  void Do(t_var_stat&r){}
  //  void Do(t_sep_stat&r){}
  //  void Do(t_block_stat&r){}
  //  void Do(t_expr_stat&r){}
  //  void Do(t_set_oper_stat&r){}
  //  void Do(t_func_stat&r){}
  //  void Do(t_oper_stat&r){}
  //  void Do(t_ret_stat&r){}
  //  void Do(t_null_stat&r){}
  //  void Do(t_postfix_oper_stat&r){}
  //  void Do(t_break_stat&r){}
  //  void Do(t_continue_stat&r){}
  //  void Do(t_for_stat&r){}
  //  void Do(t_if_stat&r){}
  //  void Do(t_struct_stat&r){}
  //  void Do(t_template_stat&r){}
  //  void Do(t_emit_stat&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_stat_visitor
  struct i_stat:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_stat
  public:
    typedef i_stat_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_stat()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_var_stat);
        F(t_sep_stat);
        F(t_block_stat);
        F(t_expr_stat);
        F(t_set_oper_stat);
        F(t_func_stat);
        F(t_oper_stat);
        F(t_ret_stat);
        F(t_null_stat);
        F(t_postfix_oper_stat);
        F(t_break_stat);
        F(t_continue_stat);
        F(t_for_stat);
        F(t_if_stat);
        F(t_struct_stat);
        F(t_template_stat);
        F(t_emit_stat);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_raw)PARENT(i_str_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_str_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("\"\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B!#[]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item_hex:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_hex)PARENT(i_str_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_str_item_hex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_num)PARENT(i_str_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_str_item_num",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_fix)PARENT(i_str_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_str_item_fix",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_str_item::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_str_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_char_item_raw:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_raw)PARENT(i_char_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_char_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("'\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B&([]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item_hex:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_hex)PARENT(i_char_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_char_item_hex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_num)PARENT(i_char_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_char_item_num",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_fix)PARENT(i_char_item)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_char_item_fix",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_char_item::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_char_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"'\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sep_seq:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_seq)PARENT(i_sep)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_sep_seq",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(" \t\r\n");
      ok=dev.go_any(body,g_static_var_0);$(ok,",\" \\t\\r\\n\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_c_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_c_comment)PARENT(i_sep)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_c_comment",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("/*");$(ok,",\"/\"");
      if(!ok)return ok;
      ok=dev.go_end(body,"*/");$(ok,",\"*\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_cpp_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_cpp_comment)PARENT(i_sep)OWNER(t_simple_stat_lex)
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
      t_fallback $(dev,"t_simple_stat_lex::t_cpp_comment",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_sep::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_sep",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_name::t_keyword",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_name::t_impl",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_simple_stat_lex::t_name::t_impl_ex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_name)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_name
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_name
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_name",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl_ex>(value);$(ok,"t_impl_ex,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  /*t_lev03{
    string oper=any_str_from_vec(split("+,-,!,~",","))?;
    TAutoPtr<i_expr> expr;
  }
  t_lev05{
    t_oper{
      string value=any_str_from_vec(split("*,/,%",","));
    }
    t_item{
      t_oper oper;
      t_lev03 expr;
    }
    t_lev03 expr;
    vector<t_item> arr?;
  }
  t_lev06{
    t_oper{
      string value=any_str_from_vec(split("+,-",","));
    }
    t_item{
      t_oper oper;
      t_lev05 expr;
    }
    t_lev05 expr;
    vector<t_item> arr?;
  }
  t_lev07{
    t_oper{
      string value=any_str_from_vec(split("<<,>>",","));
    }
    t_item{
      t_oper oper;
      t_lev06 expr;
    }
    t_lev06 expr;
    vector<t_item> arr?;
  }
  t_lev08{
    t_oper{
      string value=any_str_from_vec(split("<,<=,>,>=",","));
    }
    t_item{
      t_oper oper;
      t_lev07 expr;
    }
    t_lev07 expr;
    vector<t_item> arr?;
  }
  t_lev09{
    t_oper{
      string value=any_str_from_vec(split("==,!=",","));
    }
    t_item{
      t_oper oper;
      t_lev08 expr;
    }
    t_lev08 expr;
    vector<t_item> arr?;
  }
  t_lev10{
    t_oper{
      string value=any_str_from_vec(split("&",","));
    }
    t_item{
      t_oper oper;
      t_lev09 expr;
    }
    t_lev09 expr;
    vector<t_item> arr?;
  }
  t_lev11{
    t_oper{
      string value=any_str_from_vec(split("^",","));
    }
    t_item{
      t_oper oper;
      t_lev10 expr;
    }
    t_lev10 expr;
    vector<t_item> arr?;
  }
  t_lev12{
    t_oper{
      string value=any_str_from_vec(split("|",","));
    }
    t_item{
      t_oper oper;
      t_lev11 expr;
    }
    t_lev11 expr;
    vector<t_item> arr?;
  }
  t_lev13{
    t_oper{
      string value=any_str_from_vec(split("&&",","));
    }
    t_item{
      t_oper oper;
      t_lev12 expr;
    }
    t_lev12 expr;
    vector<t_item> arr?;
  }
  t_lev14{
    t_oper{
      string value=any_str_from_vec(split("||",","));
    }
    t_item{
      t_oper oper;
      t_lev13 expr;
    }
    t_lev13 expr;
    vector<t_item> arr?;
  }*/
  struct t_lev00:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev00)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,oper,DEF,$,$)\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(TAutoPtr<i_expr>,expr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev00
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev00
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev00",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=QapStrFinder::fromArr(split("+,-,!,~",","));
      {bool ok=dev.go_any_str_from_vec(oper,g_static_var_0);$(ok,",\"+-!~\"");}
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(expr);$(ok,"TAutoPtr<i_expr>,gen_dips(\"'(09@Zaz\")+\"\\\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_lev03:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev03)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev03::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("*,/,%",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"*/%\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev03)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev00,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev03::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"%*/\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev00,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev03)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev00,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev03
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev03
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev03",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev00,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r %*/\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev04:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev04)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev04::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("+,-",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"+-\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev04)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev03,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev04::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"+-\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev03,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev04)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev03,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev04
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev04
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev04",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev03,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r +-/\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev05:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev05)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev05::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("<<,>>",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"<>\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev05)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev04,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev05::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"<>\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev04,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev05)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev04,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev05
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev05
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev05",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev04,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /<>\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev06:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev06)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev06::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("<,<=,>,>=",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"<<>>\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev06)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev05,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev06::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"<>\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev05,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev06)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev05,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev06
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev06
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev06",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev05,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /<>\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev07:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev07)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev07::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=QapStrFinder::fromArr(split("==,!=",","));
        ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"=!\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev07)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev06,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev07::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"!=\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev06,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev07)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev06,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev07
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev07
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev07",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev06,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r !/=\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev08:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev08)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev08::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("&");$(ok,",\"&\"");
        if(!ok)return ok;
        return ok;
      }
      inline static const string value="&";
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev08)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev07,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev08::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"&\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev07,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev08)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev07,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev08
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev08
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev08",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev07,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r &/\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev09:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev09)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev09::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("^");$(ok,",\"^\"");
        if(!ok)return ok;
        return ok;
      }
      inline static const string value="^";
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev09)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev08,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev09::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"^\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev08,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev09)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev08,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev09
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev09
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev09",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev08,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /^\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev10:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev10)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev10::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("|");$(ok,",\"|\"");
        if(!ok)return ok;
        return ok;
      }
      inline static const string value="|";
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev10)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev09,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev10::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"|\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev09,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev10)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev09,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev10
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev10
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev10",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev09,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /|\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev11:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev11)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev11::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("&&");$(ok,",\"&\"");
        if(!ok)return ok;
        return ok;
      }
      inline static const string value="&&";
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev11)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev10,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev11::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"&\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev10,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev11)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev10,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev11
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev11
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev11",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev10,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r &/\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev12:public t_node_base{
    struct t_oper:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper)OWNER(t_lev12)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_oper
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev12::t_oper",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("||");$(ok,",\"|\"");
        if(!ok)return ok;
        return ok;
      }
      inline static const string value="||";
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_lev12)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_oper,oper,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(t_lev11,expr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev12::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(oper);$(ok,"t_oper,\"|\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev11,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_oper)\
    F(t_item)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev12)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev11,expr,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDVAR(t_sep,$sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev12
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev12
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev12",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev11,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /|\"");}
      {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  public:
  };
  struct t_lev13:public t_node_base{
    struct t_ter_op_part:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ter_op_part)OWNER(t_lev13)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,$sep0,DEF,$,$)\
    ADDVAR(t_sep,$sep2,DEF,$,$)\
    ADDVAR(TAutoPtr<t_lev13>,true_expr,DEF,$,$)\
    ADDVAR(t_sep,$sep4,DEF,$,$)\
    ADDVAR(t_sep,$sep6,DEF,$,$)\
    ADDVAR(TAutoPtr<t_lev13>,false_expr,DEF,$,$)\
    ADDVAR(t_sep,$sep8,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_ter_op_part
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_ter_op_part
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_lev13::t_ter_op_part",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto($sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const("?");$(ok,",\"?\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(true_expr);$(ok,"TAutoPtr<t_lev13>,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep4);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const(":");$(ok,",\":\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep6);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(false_expr);$(ok,"TAutoPtr<t_lev13>,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto($sep8);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_ter_op_part)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_lev13)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev12,expr,DEF,$,$)\
  ADDVAR(t_sep,$sep1,DEF,$,$)\
  ADDVAR(TAutoPtr<t_ter_op_part>,ter_op_part,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_lev13
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_lev13
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_lev13",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev12,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto($sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      {bool ok=dev.go_auto(ter_op_part);$(ok,"TAutoPtr<t_ter_op_part>,\"\\t\\n\\r /?\"");}
      return ok;
    }
  public:
  };
  struct t_string:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_string)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_string
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_string
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_string",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("\"");$(ok,",\"\\\"\"");
      if(!ok)return ok;
      {bool ok=dev.go_str<vector<TAutoPtr<i_str_item>>>(value);$(ok,"vector<TAutoPtr<i_str_item>>,gen_dips(\"\\x00\\t\\x0B!#\\xFF\")");}
      ok=dev.go_const("\"");$(ok,",\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_int_expr:public i_expr{
    //===>>===i_val_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_zero)\
      ADD(t_num)\
    ADDEND()
    class i_val;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_val_visitor{
    public:
      typedef t_int_expr::i_val i_val;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_int_expr::U U;//typedef t_int_expr::U U;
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
      static TYPE*UberCast(i_val*p){
        if(!p)return nullptr;Is<TYPE,i_val_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_val*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_val_visitor{
    //  void Do(t_zero&r){}
    //  void Do(t_num&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_val_visitor
    struct i_val:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_val)OWNER(t_int_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_val
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_val
    public:
      typedef i_val_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_val()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_zero);
          F(t_num);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_zero:public i_val{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_zero)PARENT(i_val)OWNER(t_int_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_zero
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_zero
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_int_expr::t_zero",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("0");$(ok,",\"0\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_num:public i_val{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_num)PARENT(i_val)OWNER(t_int_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(char,first,DEF,$,$)\
    ADDVAR(string,num,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_num
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_num
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_int_expr::t_num",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr(gen_dips("19"));
        ok=dev.go_any_char(first,g_static_var_0);$(ok,",\"123456789\"");
        if(!ok)return ok;
        static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
        {bool ok=dev.go_any(num,g_static_var_1);$(ok,",\"0123456789\"");}
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_zero)\
    F(t_num )\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_int_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_int_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_int_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_int_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<TAutoPtr<i_val>>(value);$(ok,"TAutoPtr<i_val>,\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_type_expr:public t_node_base{
    struct t_params:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_params)OWNER(t_type_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,type,DEF,$,$)\
    ADDVAR(t_int_expr,count,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_params
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_params
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_type_expr::t_params",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("{");$(ok,",\"{\"");
        if(!ok)return ok;
        ok=dev.go_str<t_type_expr>(type);$(ok,"t_type_expr,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        ok=dev.go_const(",");$(ok,",\",\"");
        if(!ok)return ok;
        ok=dev.go_auto(count);$(ok,"t_int_expr,\"0123456789\"");
        if(!ok)return ok;
        ok=dev.go_const("}");$(ok,",\"}\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_elem:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_elem)OWNER(t_type_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(TAutoPtr<t_params>,params,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_elem
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_elem
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_type_expr::t_elem",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(params);$(ok,"TAutoPtr<t_params>,\"{\"");}
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_type_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDVAR(t_elem,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_type_expr::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const("::");$(ok,",\":\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(body);$(ok,"t_elem,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_params)\
    F(t_elem  )\
    F(t_item  )\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_type_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_elem,first,DEF,$,$)\
  ADDVAR(vector<t_item>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_type_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_type_expr
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_type_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(first);$(ok,"t_elem,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_item>,\"\\t\\n\\r /:\"");}
      return ok;
    }
  public:
  };
  struct t_var_stat:public i_stat{
    //===>>===i_impl_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_type_impl)\
      ADD(t_auto_impl)\
    ADDEND()
    class i_impl;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_impl_visitor{
    public:
      typedef t_var_stat::i_impl i_impl;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_var_stat::U U;//typedef t_var_stat::U U;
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
      static TYPE*UberCast(i_impl*p){
        if(!p)return nullptr;Is<TYPE,i_impl_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_impl*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_impl_visitor{
    //  void Do(t_type_impl&r){}
    //  void Do(t_auto_impl&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_impl_visitor
    struct i_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_impl)OWNER(t_var_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_impl
    public:
      typedef i_impl_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_impl()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_type_impl);
          F(t_auto_impl);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_value:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_value)OWNER(t_var_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDVAR(t_lev13,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_value
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_value
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_stat::t_value",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const("=");$(ok,",\"=\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(value);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_type_impl:public i_impl{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_type_impl)PARENT(i_impl)OWNER(t_var_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_type_expr,type,DEF,$,$)\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(TAutoPtr<t_value>,value,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_type_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_type_impl
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_stat::t_type_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(type);$(ok,"t_type_expr,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
        if(!ok)return ok;
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(value);$(ok,"TAutoPtr<t_value>,\"\\t\\n\\r /=\"");}
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    };
    struct t_auto_impl:public i_impl{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_auto_impl)PARENT(i_impl)OWNER(t_var_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(TAutoPtr<t_value>,value,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_auto_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_auto_impl
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_stat::t_auto_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("auto");$(ok,",\"a\"");
        if(!ok)return ok;
        ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
        if(!ok)return ok;
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(value);$(ok,"TAutoPtr<t_value>,\"\\t\\n\\r /=\"");}
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    };
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_var_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<i_impl>,impl,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_stat::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(impl);$(ok,"TAutoPtr<i_impl>,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_value    )\
    F(t_type_impl)\
    F(t_auto_impl)\
    F(t_impl     )\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_var_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_impl,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_var_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_var_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_var_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_impl,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sep_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_sep_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_command_block:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_command_block)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(vector<TAutoPtr<i_stat>>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_command_block
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_command_block
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_command_block",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_stat>>,gen_dips(\"\\t\\n \\\"'(/9@Za{\")+\"\\r$+-;_~\"");}
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_block_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_block_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_command_block,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_block_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_block_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_block_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_command_block,\"{\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_expr_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_expr_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev13,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_expr_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_expr_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_expr_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_expr:public i_expr{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_char_item,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_char_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_char_item,\"'\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_bool_expr:public i_expr{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_bool_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_bool_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_bool_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_bool_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=QapStrFinder::fromArr(split("true,false",","));
      ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"ft\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_string_expr:public i_expr{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_string_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_string_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_string_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_string_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_real_expr:public i_expr{
    //===>>===i_val_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_num)\
      ADD(t_zero)\
    ADDEND()
    class i_val;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_val_visitor{
    public:
      typedef t_real_expr::i_val i_val;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_real_expr::U U;//typedef t_real_expr::U U;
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
      static TYPE*UberCast(i_val*p){
        if(!p)return nullptr;Is<TYPE,i_val_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_val*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_val_visitor{
    //  void Do(t_num&r){}
    //  void Do(t_zero&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_val_visitor
    struct i_val:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_val)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_val
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_val
    public:
      typedef i_val_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_val()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_num);
          F(t_zero);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_frac:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_frac)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_frac
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_frac
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_frac",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const(".");$(ok,",\".\"");
        if(!ok)return ok;
        static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
        ok=dev.go_any(arr,g_static_var_1);$(ok,",\"0123456789\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_sign:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sign)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(char,sign,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_sign
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_sign
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_sign",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr("-+");
        ok=dev.go_any_char(sign,g_static_var_0);$(ok,",\"-+\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_exp:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_exp)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(char,e,DEF,$,$)\
    ADDVAR(TAutoPtr<t_sign>,sign,DEF,$,$)\
    ADDVAR(string,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_exp
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_exp
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_exp",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr("eE");
        ok=dev.go_any_char(e,g_static_var_0);$(ok,",\"eE\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sign);$(ok,"TAutoPtr<t_sign>,\"+-\"");}
        static const auto g_static_var_2=CharMask::fromStr(gen_dips("09"));
        ok=dev.go_any(arr,g_static_var_2);$(ok,",\"0123456789\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_num:public i_val{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_num)PARENT(i_val)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(char,first,DEF,$,$)\
    ADDVAR(string,num,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_num
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_num
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_num",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        static const auto g_static_var_0=CharMask::fromStr(gen_dips("19"));
        ok=dev.go_any_char(first,g_static_var_0);$(ok,",\"123456789\"");
        if(!ok)return ok;
        static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
        {bool ok=dev.go_any(num,g_static_var_1);$(ok,",\"0123456789\"");}
        return ok;
      }
    };
    struct t_zero:public i_val{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_zero)PARENT(i_val)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_zero
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_zero
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_zero",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("0");$(ok,",\"0\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_real_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<i_val>,val,DEF,$,$)\
    ADDVAR(TAutoPtr<t_frac>,frac,DEF,$,$)\
    ADDVAR(TAutoPtr<t_exp>,exp,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_real_expr::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(val);$(ok,"TAutoPtr<i_val>,\"0123456789\"");
        if(!ok)return ok;
        ok=dev.go_auto(frac);$(ok,"TAutoPtr<t_frac>,\".\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(exp);$(ok,"TAutoPtr<t_exp>,\"Ee\"");}
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_frac)\
    F(t_sign)\
    F(t_exp )\
    F(t_num )\
    F(t_zero)\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_real_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_real_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_real_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_real_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_var_expr:public i_expr{
    struct t_elem:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_elem)OWNER(t_var_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_lev13,expr,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_elem
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_elem
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_expr::t_elem",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("[");$(ok,",\"[\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(expr);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const("]");$(ok,",\"]\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_item:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_item)OWNER(t_var_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(vector<t_elem>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_item
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_expr::t_item",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(arr);$(ok,"vector<t_elem>,\"[\"");}
        return ok;
      }
    };
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_var_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(vector<t_item>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_var_expr::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_vec(arr,".");$(ok,"vector<t_item>,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_elem)\
    F(t_item)\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_var_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_impl,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_var_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_var_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_var_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_impl,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_block_expr:public i_expr{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_block_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_lev13,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_block_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_block_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_block_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_call_param:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_call_param)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_lev13,body,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_call_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_call_param
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_call_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(body);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  struct t_call_params:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_call_params)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDVAR(vector<t_call_param>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_call_params
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_call_params
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_call_params",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      {bool ok=dev.go_vec(arr,",");$(ok,"vector<t_call_param>,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");}
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_call_expr:public i_expr{
    //===>>===i_call_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_dot)\
      ADD(t_colon)\
    ADDEND()
    class i_call;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_call_visitor{
    public:
      typedef t_call_expr::i_call i_call;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_call_expr::U U;//typedef t_call_expr::U U;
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
      static TYPE*UberCast(i_call*p){
        if(!p)return nullptr;Is<TYPE,i_call_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_call*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_call_visitor{
    //  void Do(t_dot&r){}
    //  void Do(t_colon&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_call_visitor
    struct i_call:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_call)OWNER(t_call_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_call
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_call
    public:
      typedef i_call_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_call()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_dot);
          F(t_colon);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_dot:public i_call{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_dot)PARENT(i_call)OWNER(t_call_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_var_expr::t_impl,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_dot
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_dot
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_call_expr::t_dot",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_var_expr::t_impl,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_colon:public i_call{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_colon)PARENT(i_call)OWNER(t_call_expr)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(vector<t_name>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_colon
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_colon
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_call_expr::t_colon",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_bin_oper(arr,"::");$(ok,"vector<t_name>,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_dot  )\
    F(t_colon)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_call_expr)PARENT(i_expr)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(TAutoPtr<i_call>,call,DEF,$,$)\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDVAR(t_call_params,params,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_call_expr
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_call_expr
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_call_expr",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(call);$(ok,"TAutoPtr<i_call>,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(params);$(ok,"t_call_params,\"(\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_param:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_param)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(string,type,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(t_name,name,DEF,$,$)\
  ADDVAR(t_sep,sep2,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_param
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_str<t_type_expr>(type);$(ok,"t_type_expr,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  struct t_params:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_params)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(vector<t_param>,arr,DEF,$,$)\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_params
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_params
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_params",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_vec(arr,",");$(ok,"vector<t_param>,gen_dips(\"\\t\\n@Zaz\")+\"\\r $/_\"");}
      {bool ok=dev.go_auto(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_set_oper:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_set_oper)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_var_expr::t_impl,var,DEF,$,$)\
  ADDVAR(string,oper,DEF,$,$)\
  ADDVAR(t_lev13,expr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_set_oper
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_set_oper
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_set_oper",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(var);$(ok,"t_var_expr::t_impl,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      static const auto g_static_var_1=QapStrFinder::fromArr(split("=,+=,-=,*=,/=,%=,|=,&=,^=,<<=,>>=",","));
      ok=dev.go_any_str_from_vec(oper,g_static_var_1);$(ok,",\"=+-*/%|&^<>\"");
      if(!ok)return ok;
      ok=dev.go_auto(expr);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_set_oper_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_set_oper_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_set_oper,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_set_oper_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_set_oper_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_set_oper_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_set_oper,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_func_stat:public i_stat{
    struct t_impl:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_impl)OWNER(t_func_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,type,DEF,$,$)\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDVAR(t_params,params,DEF,$,$)\
    ADDVAR(t_sep,sep2,DEF,$,$)\
    ADDVAR(t_command_block,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_impl
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_impl
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_func_stat::t_impl",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_str<t_type_expr>(type);$(ok,"t_type_expr,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
        if(!ok)return ok;
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(params);$(ok,"t_params,\"(\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(body);$(ok,"t_command_block,\"{\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_impl)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_func_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_impl,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_func_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_func_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_func_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_impl,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_oper_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_name,type,DEF,$,$)\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(string,oper,DEF,$,$)\
  ADDVAR(t_sep,sep2,DEF,$,$)\
  ADDVAR(t_params,params,DEF,$,$)\
  ADDVAR(t_sep,sep3,DEF,$,$)\
  ADDVAR(t_command_block,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_oper_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_oper_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_oper_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(type);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      ok=dev.go_const("operator");$(ok,",\"o\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      static const auto g_static_var_4=QapStrFinder::fromArr(split("=,+=,-=,*=,/=,%=,|=,&=,^=,<<=,>>=,||,&&,|,^,&,==,!=,<,<=,>,>=,<<,>>,+,-,*,/,%,++,--,~,!",","));
      ok=dev.go_any_str_from_vec(oper,g_static_var_4);$(ok,",gen_dips(\"%&*+<>\")+\"!-/^|~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(params);$(ok,"t_params,\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(body);$(ok,"t_command_block,\"{\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ret_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ret_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_lev13,body,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ret_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ret_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_ret_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("return");$(ok,",\"r\"");
      if(!ok)return ok;
      ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_null_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_null_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>t_null_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_null_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_null_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_postfix_oper:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_postfix_oper)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_var_expr::t_impl,var,DEF,$,$)\
  ADDVAR(string,oper,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_postfix_oper
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_postfix_oper
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_postfix_oper",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(var);$(ok,"t_var_expr::t_impl,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      static const auto g_static_var_1=QapStrFinder::fromArr(split("++,--",","));
      ok=dev.go_any_str_from_vec(oper,g_static_var_1);$(ok,",\"+-\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_postfix_oper_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_postfix_oper_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_postfix_oper,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_postfix_oper_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_postfix_oper_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_postfix_oper_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_postfix_oper,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_break_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_break_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>t_break_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_break_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_break_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("break;");$(ok,",\"b\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_continue_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_continue_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>t_continue_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_continue_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_continue_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("continue;");$(ok,",\"c\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_for_stat:public i_stat{
    //===>>===i_next_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_set)\
      ADD(t_postfix)\
    ADDEND()
    class i_next;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_next_visitor{
    public:
      typedef t_for_stat::i_next i_next;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_for_stat::U U;//typedef t_for_stat::U U;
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
      static TYPE*UberCast(i_next*p){
        if(!p)return nullptr;Is<TYPE,i_next_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_next*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_next_visitor{
    //  void Do(t_set&r){}
    //  void Do(t_postfix&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_next_visitor
    struct i_next:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_next)OWNER(t_for_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_next
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_next
    public:
      typedef i_next_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_next()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_set);
          F(t_postfix);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_set:public i_next{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_set)PARENT(i_next)OWNER(t_for_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_set_oper,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_set
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_set
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_for_stat::t_set",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_set_oper,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_postfix:public i_next{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_postfix)PARENT(i_next)OWNER(t_for_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_postfix_oper,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_postfix
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_postfix
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_for_stat::t_postfix",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_postfix_oper,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_next:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_next)OWNER(t_for_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<i_next>,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_next
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_next
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_for_stat::t_next",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"TAutoPtr<i_next>,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_set    )\
    F(t_postfix)\
    F(t_next   )\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_for_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(TAutoPtr<t_var_stat::t_impl>,init,DEF,$,$)\
  ADDVAR(t_sep,sep2,DEF,$,$)\
  ADDVAR(t_sep,sep3,DEF,$,$)\
  ADDVAR(TAutoPtr<t_lev13>,cond,DEF,$,$)\
  ADDVAR(t_sep,sep4,DEF,$,$)\
  ADDVAR(t_sep,sep5,DEF,$,$)\
  ADDVAR(TAutoPtr<t_next>,next,DEF,$,$)\
  ADDVAR(t_sep,sep6,DEF,$,$)\
  ADDVAR(t_sep,sep7,DEF,$,$)\
  ADDVAR(TAutoPtr<i_stat>,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_for_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_for_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_for_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("for");$(ok,",\"f\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      {bool ok=dev.go_auto(init);$(ok,"TAutoPtr<t_var_stat::t_impl>,gen_dips(\"@Zaz\")+\"$_\"");}
      {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      {bool ok=dev.go_auto(cond);$(ok,"TAutoPtr<t_lev13>,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");}
      {bool ok=dev.go_auto(sep4);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(";");$(ok,",\";\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep5);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      {bool ok=dev.go_auto(next);$(ok,"TAutoPtr<t_next>,gen_dips(\"@Zaz\")+\"$_\"");}
      {bool ok=dev.go_auto(sep6);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep7);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(body);$(ok,"TAutoPtr<i_stat>,gen_dips(\"\\t\\n \\\"'(/9@Za{\")+\"\\r$+-;_~\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_if_stat:public i_stat{
    struct t_else:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_else)OWNER(t_if_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDVAR(TAutoPtr<i_stat>,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_else
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_else
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_if_stat::t_else",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_const("else");$(ok,",\"e\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(body);$(ok,"TAutoPtr<i_stat>,gen_dips(\"\\t\\n \\\"'(/9@Za{\")+\"\\r$+-;_~\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_else)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_if_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(t_lev13,cond,DEF,$,$)\
  ADDVAR(t_sep,sep2,DEF,$,$)\
  ADDVAR(t_sep,sep3,DEF,$,$)\
  ADDVAR(TAutoPtr<i_stat>,bef,DEF,$,$)\
  ADDVAR(TAutoPtr<t_else>,aft,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_if_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_if_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_if_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("if");$(ok,",\"i\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(cond);$(ok,"t_lev13,gen_dips(\"\\t\\n \\\"'(/9@Zaz\")+\"\\r$+-_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep3);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(bef);$(ok,"TAutoPtr<i_stat>,gen_dips(\"\\t\\n \\\"'(/9@Za{\")+\"\\r$+-;_~\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(aft);$(ok,"TAutoPtr<t_else>,\"\\t\\n\\r /e\"");}
      return ok;
    }
  public:
  };
struct t_sep_struct;
  struct t_struct:public t_node_base{
    struct t_field:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_field)OWNER(t_struct)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_var_stat::t_type_impl,body,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_field
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_field
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_struct::t_field",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(body);$(ok,"t_var_stat::t_type_impl,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        ok=dev.go_const(";");$(ok,",\";\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    };
    struct t_method:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_method)OWNER(t_struct)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_func_stat::t_impl,body,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_method
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_method
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_struct::t_method",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(body);$(ok,"t_func_stat::t_impl,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_field )\
    F(t_method)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_struct)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_name,name,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(vector<t_sep_struct>,arr,DEF,$,$)\
  ADDVAR(vector<t_field>,fields,DEF,$,$)\
  ADDVAR(vector<t_method>,methods,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_struct
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_struct
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_struct",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("struct");$(ok,",\"s\"");
      if(!ok)return ok;
      ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_sep_struct>,\"\\t\\n\\r /s\"");}
      {bool ok=dev.go_auto(fields);$(ok,"vector<t_field>,gen_dips(\"\\t\\n@Zaz\")+\"\\r $/_\"");}
      {bool ok=dev.go_auto(methods);$(ok,"vector<t_method>,gen_dips(\"\\t\\n@Zaz\")+\"\\r $/_\"");}
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sep_struct:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_struct)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_struct,body,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep_struct
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep_struct
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_sep_struct",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(body);$(ok,"t_struct,\"s\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  struct t_struct_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_struct_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_struct,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_struct_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_struct_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_struct_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(body);$(ok,"t_struct,\"s\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_template_stat:public i_stat{
    //===>>===i_body_visitor
    #define DEF_PRO_BLANK()
    #define LIST(ADDBEG,ADD,ADDEND)\
    ADDBEG()\
      ADD(t_func_body)\
      ADD(t_oper_body)\
      ADD(t_struct_body)\
    ADDEND()
    class i_body;
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    class i_body_visitor{
    public:
      typedef t_template_stat::i_body i_body;
    public:
      #define ADD(TYPE)virtual void Do(TYPE&r)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_template_stat::U U;//typedef t_template_stat::U U;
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
      static TYPE*UberCast(i_body*p){
        if(!p)return nullptr;Is<TYPE,i_body_visitor> IS;p->Use(IS);return IS.ptr;
      }
      #else
      template<class TYPE>
      static TYPE*UberCast(i_body*p){return dynamic_cast<TYPE*>(p);}
      #endif
    };
    //struct t_visitor:public i_body_visitor{
    //  void Do(t_func_body&r){}
    //  void Do(t_oper_body&r){}
    //  void Do(t_struct_body&r){}
    //};
    #undef LIST
    #undef DEF_PRO_BLANK
    //===<<===i_body_visitor
    struct i_body:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_body)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_body
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_body
    public:
      typedef i_body_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
      virtual ~i_body()=default;
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        void load();/*
        {
          F(t_func_body);
          F(t_oper_body);
          F(t_struct_body);
          (void)count;(void)first_id;(void)out_arr;(void)this;
          main();
          return scope.ok;
        }*/
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    struct t_param:public t_node_base{
      struct t_type:public t_node_base{
      #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_type)OWNER(t_param)
      #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
      ADDBEG()\
      ADDEND()
      //=====+>>>>>t_type
      #include "QapGenStructNoTemplate.inl"
      //<<<<<+=====t_type
      public:
        bool go(i_dev&dev){
          t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_param::t_type",nullptr,this,__LINE__);
          auto&ok=$.ok;if(!ok)return ok;
          ok=dev.go_const("class");$(ok,",\"c\"");
          if(!ok)return ok;
          return ok;
        }
      };
    #define DEF_PRO_NESTED(F)\
      /*<DEF_PRO_NESTED>*/\
      F(t_type)\
      /*</DEF_PRO_NESTED>*/
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_param)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep0,DEF,$,$)\
    ADDVAR(t_type,type,DEF,$,$)\
    ADDVAR(t_sep,sep1,DEF,$,$)\
    ADDVAR(t_name,name,DEF,$,$)\
    ADDVAR(t_sep,sep2,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_param
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_param
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_param",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(type);$(ok,"t_type,\"c\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        {bool ok=dev.go_auto(sep2);$(ok,"t_sep,\"\\t\\n\\r /\"");}
        return ok;
      }
    public:
    };
    struct t_params:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_params)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(vector<t_param>,arr,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_params
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_params
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_params",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("{");$(ok,",\"{\"");
        if(!ok)return ok;
        ok=dev.go_vec(arr,",");$(ok,"vector<t_param>,\"\\t\\n\\r /c\"");
        if(!ok)return ok;
        ok=dev.go_const("}");$(ok,",\"}\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_func_body:public i_body{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_func_body)PARENT(i_body)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_func_stat::t_impl,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_func_body
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_func_body
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_func_body",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_func_stat::t_impl,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_oper_body:public i_body{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_oper_body)PARENT(i_body)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_oper_stat,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_oper_body
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_oper_body
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_oper_body",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_oper_stat,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        return ok;
      }
    };
    struct t_struct_body:public i_body{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_struct_body)PARENT(i_body)OWNER(t_template_stat)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_struct,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_struct_body
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_struct_body
    public:
      void Use(i_visitor&A){A.Do(*this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_simple_stat_lex::t_template_stat::t_struct_body",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_auto(body);$(ok,"t_struct,\"s\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_param      )\
    F(t_params     )\
    F(t_func_body  )\
    F(t_oper_body  )\
    F(t_struct_body)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_template_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_params,params,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDVAR(TAutoPtr<i_body>,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_template_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_template_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_template_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("template");$(ok,",\"t\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep0);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(params);$(ok,"t_params,\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(sep1);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(body);$(ok,"TAutoPtr<i_body>,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  //__emit(vector_qap_msg.to_string().split("qap_msg").join("qap_geom3f_sobjm"));
  struct t_emit_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_emit_stat)PARENT(i_stat)OWNER(t_simple_stat_lex)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_name,name,DEF,$,$)\
  ADDVAR(t_string,bef,DEF,$,$)\
  ADDVAR(t_string,aft,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_emit_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_emit_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_simple_stat_lex::t_emit_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("__emit(");$(ok,",\"_\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const(".to_string().split(");$(ok,",\".\"");
      if(!ok)return ok;
      ok=dev.go_auto(bef);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const(").join(");$(ok,",\")\"");
      if(!ok)return ok;
      ok=dev.go_auto(aft);$(ok,"t_string,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const("));");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
#define DEF_PRO_NESTED(F)\
  /*<DEF_PRO_NESTED>*/\
  F(t_str_item_raw     )\
  F(t_str_item_hex     )\
  F(t_str_item_num     )\
  F(t_str_item_fix     )\
  F(t_str_item         )\
  F(t_char_item_raw    )\
  F(t_char_item_hex    )\
  F(t_char_item_num    )\
  F(t_char_item_fix    )\
  F(t_char_item        )\
  F(t_sep_seq          )\
  F(t_c_comment        )\
  F(t_cpp_comment      )\
  F(t_sep              )\
  F(t_name             )\
  F(t_lev00            )\
  F(t_lev03            )\
  F(t_lev04            )\
  F(t_lev05            )\
  F(t_lev06            )\
  F(t_lev07            )\
  F(t_lev08            )\
  F(t_lev09            )\
  F(t_lev10            )\
  F(t_lev11            )\
  F(t_lev12            )\
  F(t_lev13            )\
  F(t_string           )\
  F(t_int_expr         )\
  F(t_type_expr        )\
  F(t_var_stat         )\
  F(t_sep_stat         )\
  F(t_command_block    )\
  F(t_block_stat       )\
  F(t_expr_stat        )\
  F(t_char_expr        )\
  F(t_bool_expr        )\
  F(t_string_expr      )\
  F(t_real_expr        )\
  F(t_var_expr         )\
  F(t_block_expr       )\
  F(t_call_param       )\
  F(t_call_params      )\
  F(t_call_expr        )\
  F(t_param            )\
  F(t_params           )\
  F(t_set_oper         )\
  F(t_set_oper_stat    )\
  F(t_func_stat        )\
  F(t_oper_stat        )\
  F(t_ret_stat         )\
  F(t_null_stat        )\
  F(t_postfix_oper     )\
  F(t_postfix_oper_stat)\
  F(t_break_stat       )\
  F(t_continue_stat    )\
  F(t_for_stat         )\
  F(t_if_stat          )\
  F(t_struct           )\
  F(t_sep_struct       )\
  F(t_struct_stat      )\
  F(t_template_stat    )\
  F(t_emit_stat        )\
  /*</DEF_PRO_NESTED>*/
#define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_simple_stat_lex)
#define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
ADDBEG()\
ADDEND()
//=====+>>>>>t_simple_stat_lex
#include "QapGenStructNoTemplate.inl"
//<<<<<+=====t_simple_stat_lex
public:
  bool go(i_dev&dev){
    t_fallback $(dev,"t_simple_stat_lex",nullptr,this,__LINE__);
    auto&ok=$.ok;if(!ok)return ok;
    return ok;
  }
public:
};
void t_simple_stat_lex::i_str_item::t_poly_impl::load()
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
void t_simple_stat_lex::i_char_item::t_poly_impl::load()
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
void t_simple_stat_lex::i_sep::t_poly_impl::load()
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
void t_simple_stat_lex::i_expr::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,8> lex={
    F(t_int_expr,"0123456789"),
    F(t_char_expr,"'"),
    F(t_bool_expr,"ft"),
    F(t_string_expr,"\""),
    F(t_real_expr,"0123456789"),
    F(t_var_expr,gen_dips("@Zaz")+"$_"),
    F(t_block_expr,"("),
    F(t_call_expr,gen_dips("@Zaz")+"$_")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_simple_stat_lex::i_stat::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,17> lex={
    F(t_var_stat,gen_dips("@Zaz")+"$_"),
    F(t_sep_stat,"\t\n\r /"),
    F(t_block_stat,"{"),
    F(t_expr_stat,gen_dips("\t\n \"'(/9@Zaz")+"\r$+-_~"),
    F(t_set_oper_stat,gen_dips("@Zaz")+"$_"),
    F(t_func_stat,gen_dips("@Zaz")+"$_"),
    F(t_oper_stat,gen_dips("@Zaz")+"$_"),
    F(t_ret_stat,"r"),
    F(t_null_stat,";"),
    F(t_postfix_oper_stat,gen_dips("@Zaz")+"$_"),
    F(t_break_stat,"b"),
    F(t_continue_stat,"c"),
    F(t_for_stat,"f"),
    F(t_if_stat,"i"),
    F(t_struct_stat,"s"),
    F(t_template_stat,"t"),
    F(t_emit_stat,"_")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_simple_stat_lex::t_int_expr::i_val::t_poly_impl::load()
{
  i_dev::t_result r=dev.get_char_lt();
  if(!r.ok){scope.ok=false;return;}
  #define F(T){T L;scope.ok=dev.go_auto(L);if(scope.ok)ref=make_unique<T>(std::move(L));return;}
  switch(r.c){
    case '0':F(t_zero);
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':F(t_num);
    default:{scope.ok=false;return;}
  }
  #undef F
}
void t_simple_stat_lex::t_var_stat::i_impl::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,2> lex={
    F(t_type_impl,gen_dips("@Zaz")+"$_"),
    F(t_auto_impl,"a")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_simple_stat_lex::t_real_expr::i_val::t_poly_impl::load()
{
  i_dev::t_result r=dev.get_char_lt();
  if(!r.ok){scope.ok=false;return;}
  #define F(T){T L;scope.ok=dev.go_auto(L);if(scope.ok)ref=make_unique<T>(std::move(L));return;}
  switch(r.c){
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':F(t_num);
    case '0':F(t_zero);
    default:{scope.ok=false;return;}
  }
  #undef F
}
void t_simple_stat_lex::t_call_expr::i_call::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,2> lex={
    F(t_dot,gen_dips("@Zaz")+"$_"),
    F(t_colon,gen_dips("@Zaz")+"$_")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_simple_stat_lex::t_for_stat::i_next::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,2> lex={
    F(t_set,gen_dips("@Zaz")+"$_"),
    F(t_postfix,gen_dips("@Zaz")+"$_")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_simple_stat_lex::t_template_stat::i_body::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,3> lex={
    F(t_func_body,gen_dips("@Zaz")+"$_"),
    F(t_oper_body,gen_dips("@Zaz")+"$_"),
    F(t_struct_body,"s")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
/*
//list of types:
F(t_simple_stat_lex)
//app:
adler3d.github.io/test2013/
//code:
return decodeURIComponent(POST['data'].split("\n").join(""));
//data:
t%5fsimple%5fstat%5flex%7b%0a%20%20typedef%20array%3cchar%2c2%3e%20ARRAY2char%3b
%0a%20%20typedef%20array%3cchar%2c4%3e%20ARRAY4char%3b%0a%20%20t%5fstr%5fitem%5f
raw%3ai%5fstr%5fitem%7b%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%22%5c%2
2%5c%5c%5cn%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fitem%5fhex%3ai%5fstr%5fite
m%7b%0a%20%20%20%20%22%5c%5cx%22%0a%20%20%20%20ARRAY2char%20body%3dany%5farr%5fc
har%28gen%5fdips%28%2209afAF%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fitem%5fnu
m%3ai%5fstr%5fitem%7b%0a%20%20%20%20%22%5c%5cu%22%0a%20%20%20%20ARRAY2char%20bod
y%3dany%5farr%5fchar%28gen%5fdips%28%2209%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fst
r%5fitem%5ffix%3ai%5fstr%5fitem%7b%0a%20%20%20%20%22%5c%5c%22%0a%20%20%20%20char
%20body%3dany%5fchar%28%22tfbrn%5c%5c%5c%22%5c%27%22%2bgen%5fdips%28%2207%22%29%
29%3b%0a%20%20%7d%0a%20%20t%5fstr%5fitem%7b%0a%20%20%20%20t%5fimpl%7b%0a%20%20%2
0%20%20%20%22%5c%22%22%0a%20%20%20%20%20%20vector%3cTAutoPtr%3ci%5fstr%5fitem%3e
%3e%20arr%3b%0a%20%20%20%20%20%20%22%5c%22%22%0a%20%20%20%20%7d%0a%20%20%20%20st
ring%20value%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5f
raw%3ai%5fchar%5fitem%7b%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%22%27%
5c%5c%5cn%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5fhex%3ai%5fchar%5fite
m%7b%0a%20%20%20%20%22%5c%5cx%22%0a%20%20%20%20ARRAY2char%20body%3dany%5farr%5fc
har%28gen%5fdips%28%2209afAF%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%5fn
um%3ai%5fchar%5fitem%7b%0a%20%20%20%20%22%5c%5cu%22%0a%20%20%20%20ARRAY4char%20b
ody%3dany%5farr%5fchar%28gen%5fdips%28%2209%22%29%29%3b%0a%20%20%7d%0a%20%20t%5f
char%5fitem%5ffix%3ai%5fchar%5fitem%7b%0a%20%20%20%20%22%5c%5c%22%0a%20%20%20%20
char%20body%3dany%5fchar%28%22tfbrn%5c%5c%5c%22%5c%27%22%2bgen%5fdips%28%2207%22
%29%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fitem%7b%0a%20%20%20%20t%5fimpl%7b%0a%20
%20%20%20%20%20%22%27%22%0a%20%20%20%20%20%20TAutoPtr%3ci%5fchar%5fitem%3e%20bod
y%3b%0a%20%20%20%20%20%20%22%27%22%0a%20%20%20%20%7d%0a%20%20%20%20string%20valu
e%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fsep%5fseq%3ai%5fsep%7b%0a
%20%20%20%20string%20body%3dany%28%22%20%5ct%5cr%5cn%22%29%3b%0a%20%20%7d%0a%20%
20t%5fc%5fcomment%3ai%5fsep%7b%0a%20%20%20%20%22%2f%2a%22%0a%20%20%20%20string%2
0body%3dend%28%22%2a%2f%22%29%3b%0a%20%20%7d%0a%20%20t%5fcpp%5fcomment%3ai%5fsep
%7b%0a%20%20%20%20%22%2f%2f%22%0a%20%20%20%20string%20body%3dany%28dip%5finv%28%
22%5cn%22%29%29%3f%3b%0a%20%20%7d%0a%20%20t%5fsep%7b%0a%20%20%20%20t%5fimpl%7b%0
a%20%20%20%20%20%20vector%3cTAutoPtr%3ci%5fsep%3e%3e%20arr%3b%0a%20%20%20%20%7d%
0a%20%20%20%20string%20value%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20us
ing%20%22%20%22%20as%20t%5fsep%3b%0a%20%20t%5fname%7b%0a%20%20%20%20t%5fkeyword%
7b%0a%20%20%20%20%20%20string%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22new%
2cdelete%2cdefault%2cconsteval%2cfalse%2ctrue%2cnullptr%2cthis%2cstruct%2cclass%
2cfor%2cif%2cwhile%2cdo%2cconst%2cconstexpr%2celse%2coperator%2cauto%2ccontinue%
2cbreak%2creturn%2cgoto%2cvirtual%2coverride%2cpublic%2cprivate%2cprotected%2cfr
iend%2ctemplate%2ctypedef%2cusing%2cnamespace%2cdecltype%22%2c%22%2c%22%29%29%3b
%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%7b%0a%20%20%20%20%20%20char%20A%3dany%
5fchar%28gen%5fdips%28%22azAZ%22%29%2b%22%5f%24%40%22%29%3b%0a%20%20%20%20%20%20
string%20B%3dany%28gen%5fdips%28%22azAZ09%22%29%2b%22%5f%24%40%22%29%3f%3b%0a%20
%20%20%20%7d%0a%20%20%20%20t%5fimpl%5fex%7b%0a%20%20%20%20%20%20t%5fimpl%20impl%
3ddiff%3ct%5fkeyword%3e%28%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20string%20value%
3dstr%3ct%5fimpl%5fex%3e%28%29%3b%0a%20%20%7d%0a%20%20%2f%2at%5flev03%7b%0a%20%2
0%20%20string%20oper%3dany%5fstr%5ffrom%5fvec%28split%28%22%2b%2c%2d%2c%21%2c%7e
%22%2c%22%2c%22%29%29%3f%3b%0a%20%20%20%20TAutoPtr%3ci%5fexpr%3e%20expr%3b%0a%20
%20%7d%0a%20%20t%5flev05%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string
%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%2a%2c%2f%2c%25%22%2c%22%2c%22%29
%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%
20oper%3b%0a%20%20%20%20%20%20t%5flev03%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%
20t%5flev03%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d
%0a%20%20t%5flev06%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20val
ue%3dany%5fstr%5ffrom%5fvec%28split%28%22%2b%2c%2d%22%2c%22%2c%22%29%29%3b%0a%20
%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a
%20%20%20%20%20%20t%5flev05%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev05%
20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5
flev07%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dany%5fs
tr%5ffrom%5fvec%28split%28%22%3c%3c%2c%3e%3e%22%2c%22%2c%22%29%29%3b%0a%20%20%20
%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a%20%20
%20%20%20%20t%5flev06%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev06%20expr
%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5flev08
%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dany%5fstr%5ff
rom%5fvec%28split%28%22%3c%2c%3c%3d%2c%3e%2c%3e%3d%22%2c%22%2c%22%29%29%3b%0a%20
%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a
%20%20%20%20%20%20t%5flev07%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev07%
20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5
flev09%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dany%5fs
tr%5ffrom%5fvec%28split%28%22%3d%3d%2c%21%3d%22%2c%22%2c%22%29%29%3b%0a%20%20%20
%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a%20%20
%20%20%20%20t%5flev08%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev08%20expr
%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5flev10
%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dany%5fstr%5ff
rom%5fvec%28split%28%22%26%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20
%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a%20%20%20%20%20%20t%5fle
v09%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev09%20expr%3b%0a%20%20%20%20
vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5flev11%7b%0a%20%20%20%20
t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dany%5fstr%5ffrom%5fvec%28split%
28%22%5e%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%
20%20%20%20%20%20t%5foper%20oper%3b%0a%20%20%20%20%20%20t%5flev10%20expr%3b%0a%2
0%20%20%20%7d%0a%20%20%20%20t%5flev10%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%
3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5flev12%7b%0a%20%20%20%20t%5foper%7b%0a%20%
20%20%20%20%20string%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%7c%22%2c%22%
2c%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t
%5foper%20oper%3b%0a%20%20%20%20%20%20t%5flev11%20expr%3b%0a%20%20%20%20%7d%0a%2
0%20%20%20t%5flev11%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%
20%20%7d%0a%20%20t%5flev13%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20stri
ng%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%26%26%22%2c%22%2c%22%29%29%3b%
0a%20%20%20%20%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%
3b%0a%20%20%20%20%20%20t%5flev12%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fl
ev12%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%
20t%5flev14%7b%0a%20%20%20%20t%5foper%7b%0a%20%20%20%20%20%20string%20value%3dan
y%5fstr%5ffrom%5fvec%28split%28%22%7c%7c%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20%
7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5foper%20oper%3b%0a%20%20%20%
20%20%20t%5flev13%20expr%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev13%20expr%3b%
0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%2a%2f%0a%20%20t%5flev
00%7b%0a%20%20%20%20string%20oper%3dany%5fstr%5ffrom%5fvec%28split%28%22%2b%2c%2
d%2c%21%2c%7e%22%2c%22%2c%22%29%29%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%20%
20TAutoPtr%3ci%5fexpr%3e%20expr%3b%0a%20%20%7d%0a%20%20t%5flev03%7b%0a%20%20%20%
20t%5foper%7bstring%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%2a%2c%2f%2c%2
5%22%2c%22%2c%22%29%29%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%20t%5foper%20
oper%3b%22%20%22%3ft%5flev00%20expr%3b%7d%0a%20%20%20%20t%5flev00%20expr%3b%0a%2
0%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7
d%0a%20%20t%5flev04%7b%0a%20%20%20%20t%5foper%7bstring%20value%3dany%5fstr%5ffro
m%5fvec%28split%28%22%2b%2c%2d%22%2c%22%2c%22%29%29%3b%7d%0a%20%20%20%20t%5fitem
%7b%22%20%22%3f%20t%5foper%20oper%3b%22%20%22%3ft%5flev03%20expr%3b%7d%0a%20%20%
20%20t%5flev03%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20
%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%5flev05%7b%0a%20%20%20%20t%5foper%7bstr
ing%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%3c%3c%2c%3e%3e%22%2c%22%2c%22
%29%29%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%20t%5foper%20oper%3b%22%20%22
%3ft%5flev04%20expr%3b%7d%0a%20%20%20%20t%5flev04%20expr%3b%0a%20%20%20%20vector
%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%5fle
v06%7b%0a%20%20%20%20t%5foper%7bstring%20value%3dany%5fstr%5ffrom%5fvec%28split%
28%22%3c%2c%3c%3d%2c%3e%2c%3e%3d%22%2c%22%2c%22%29%29%3b%7d%0a%20%20%20%20t%5fit
em%7b%22%20%22%3f%20t%5foper%20oper%3b%22%20%22%3ft%5flev05%20expr%3b%7d%0a%20%2
0%20%20t%5flev05%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%
20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%5flev07%7b%0a%20%20%20%20t%5foper%7bs
tring%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22%3d%3d%2c%21%3d%22%2c%22%2c%
22%29%29%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%20t%5foper%20oper%3b%22%20%
22%3ft%5flev06%20expr%3b%7d%0a%20%20%20%20t%5flev06%20expr%3b%0a%20%20%20%20vect
or%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%5f
lev08%7b%0a%20%20%20%20t%5foper%7b%22%26%22%5b%3a%3a%5dinline%20static%20const%2
0string%20value%3d%22%26%22%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%20t%5fop
er%20oper%3b%22%20%22%3ft%5flev07%20expr%3b%7d%0a%20%20%20%20t%5flev07%20expr%3b
%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20
%20%7d%0a%20%20t%5flev09%7b%0a%20%20%20%20t%5foper%7b%22%5e%22%5b%3a%3a%5dinline
%20static%20const%20string%20value%3d%22%5e%22%3b%7d%0a%20%20%20%20t%5fitem%7b%2
2%20%22%3f%20t%5foper%20oper%3b%22%20%22%3ft%5flev08%20expr%3b%7d%0a%20%20%20%20
t%5flev08%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%2
0%22%20%22%3f%0a%20%20%7d%0a%20%20t%5flev10%7b%0a%20%20%20%20t%5foper%7b%22%7c%2
2%5b%3a%3a%5dinline%20static%20const%20string%20value%3d%22%7c%22%3b%7d%0a%20%20
%20%20t%5fitem%7b%22%20%22%3f%20t%5foper%20oper%3b%22%20%22%3ft%5flev09%20expr%3
b%7d%0a%20%20%20%20t%5flev09%20expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%
3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%5flev11%7b%0a%20%20%20%20
t%5foper%7b%22%26%26%22%5b%3a%3a%5dinline%20static%20const%20string%20value%3d%2
2%26%26%22%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%20t%5foper%20oper%3b%22%2
0%22%3ft%5flev10%20expr%3b%7d%0a%20%20%20%20t%5flev10%20expr%3b%0a%20%20%20%20ve
ctor%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%3f%0a%20%20%7d%0a%20%20t%
5flev12%7b%0a%20%20%20%20t%5foper%7b%22%7c%7c%22%5b%3a%3a%5dinline%20static%20co
nst%20string%20value%3d%22%7c%7c%22%3b%7d%0a%20%20%20%20t%5fitem%7b%22%20%22%3f%
20t%5foper%20oper%3b%22%20%22%3ft%5flev11%20expr%3b%7d%0a%20%20%20%20t%5flev11%2
0expr%3b%0a%20%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%20%20%22%20%22%
3f%0a%20%20%7d%0a%20%20t%5flev13%7b%0a%20%20%20%20t%5fter%5fop%5fpart%7b%0a%20%2
0%20%20%20%20%22%20%22%3f%20%22%3f%22%20%22%20%22%3f%0a%20%20%20%20%20%20TAutoPt
r%3ct%5flev13%3e%20true%5fexpr%3b%0a%20%20%20%20%20%20%22%20%22%3f%20%22%3a%22%2
0%22%20%22%3f%0a%20%20%20%20%20%20TAutoPtr%3ct%5flev13%3e%20false%5fexpr%3b%0a%2
0%20%20%20%20%20%22%20%22%3f%0a%20%20%20%20%7d%0a%20%20%20%20t%5flev12%20expr%3b
%0a%20%20%20%20%22%20%22%3f%0a%20%20%20%20TAutoPtr%3ct%5fter%5fop%5fpart%3e%20te
r%5fop%5fpart%3f%3b%0a%20%20%7d%0a%20%20t%5fstring%7b%0a%20%20%20%20%22%5c%22%22
%0a%20%20%20%20string%20value%3dstr%3cvector%3cTAutoPtr%3ci%5fstr%5fitem%3e%3e%3
e%28%29%3f%3b%0a%20%20%20%20%22%5c%22%22%0a%20%20%7d%0a%20%20t%5fint%5fexpr%3ai%
5fexpr%7b%0a%20%20%20%20t%5fzero%3ai%5fval%7b%0a%20%20%20%20%20%20%220%22%0a%20%
20%20%20%7d%0a%20%20%20%20t%5fnum%3ai%5fval%7b%0a%20%20%20%20%20%20char%20first%
3dany%5fchar%28gen%5fdips%28%2219%22%29%29%3b%0a%20%20%20%20%20%20string%20num%3
dany%28gen%5fdips%28%2209%22%29%29%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20string%
20value%3dstr%3cTAutoPtr%3ci%5fval%3e%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5ftype%5
fexpr%7b%0a%20%20%20%20t%5fparams%7b%0a%20%20%20%20%20%20%22%7b%22%0a%20%20%20%2
0%20%20string%20type%3dstr%3ct%5ftype%5fexpr%3e%28%29%3b%0a%20%20%20%20%20%20%22
%2c%22%0a%20%20%20%20%20%20t%5fint%5fexpr%20count%3b%0a%20%20%20%20%20%20%22%7d%
22%0a%20%20%20%20%7d%0a%20%20%20%20t%5felem%7b%0a%20%20%20%20%20%20t%5fname%20na
me%3b%0a%20%20%20%20%20%20TAutoPtr%3ct%5fparams%3e%20params%3f%3b%0a%20%20%20%20
%7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%
20%20%20%20%22%3a%3a%22%0a%20%20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%
20%20t%5felem%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5felem%20first%3b%0a%2
0%20%20%20vector%3ct%5fitem%3e%20arr%3f%3b%0a%20%20%7d%0a%20%20t%5fvar%5fstat%3a
i%5fstat%7b%0a%20%20%20%20t%5fvalue%7b%0a%20%20%20%20%20%20t%5fsep%20sep0%3f%3b%
0a%20%20%20%20%20%20%22%3d%22%0a%20%20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%
20%20%20%20t%5flev13%20value%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5ftype%5fimpl%
3ai%5fimpl%7b%0a%20%20%20%20%20%20t%5ftype%5fexpr%20type%3b%0a%20%20%20%20%20%20
t%5fsep%20sep0%3b%0a%20%20%20%20%20%20t%5fname%20name%3b%0a%20%20%20%20%20%20TAu
toPtr%3ct%5fvalue%3e%20value%3f%3b%0a%20%20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%2
0%20%20%20%7d%0a%20%20%20%20t%5fauto%5fimpl%3ai%5fimpl%7b%0a%20%20%20%20%20%20%2
2auto%22%0a%20%20%20%20%20%20t%5fsep%20sep0%3b%0a%20%20%20%20%20%20t%5fname%20na
me%3b%0a%20%20%20%20%20%20TAutoPtr%3ct%5fvalue%3e%20value%3f%3b%0a%20%20%20%20%2
0%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%7b%0a%20%20%20
%20%20%20TAutoPtr%3ci%5fimpl%3e%20impl%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fim
pl%20body%3b%0a%20%20%20%20%22%3b%22%0a%20%20%7d%0a%20%20t%5fsep%5fstat%3ai%5fst
at%7b%0a%20%20%20%20t%5fsep%20sep%3b%0a%20%20%7d%0a%20%20t%5fcommand%5fblock%7b%
0a%20%20%20%20%22%7b%22%0a%20%20%20%20vector%3cTAutoPtr%3ci%5fstat%3e%3e%20arr%3
f%3b%0a%20%20%20%20%22%7d%22%0a%20%20%7d%0a%20%20t%5fblock%5fstat%3ai%5fstat%7b%
0a%20%20%20%20t%5fcommand%5fblock%20body%3b%0a%20%20%7d%0a%20%20t%5fexpr%5fstat%
3ai%5fstat%7b%0a%20%20%20%20t%5flev13%20body%3b%0a%20%20%20%20%22%3b%22%0a%20%20
%7d%0a%20%20t%5fchar%5fexpr%3ai%5fexpr%7b%0a%20%20%20%20t%5fchar%5fitem%20body%3
b%0a%20%20%7d%0a%20%20t%5fbool%5fexpr%3ai%5fexpr%7b%0a%20%20%20%20string%20value
%3dany%5fstr%5ffrom%5fvec%28split%28%22true%2cfalse%22%2c%22%2c%22%29%29%3b%0a%2
0%20%7d%0a%20%20t%5fstring%5fexpr%3ai%5fexpr%7b%0a%20%20%20%20t%5fstring%20body%
3b%0a%20%20%7d%0a%20%20t%5freal%5fexpr%3ai%5fexpr%7b%0a%20%20%20%20t%5ffrac%7b%0
a%20%20%20%20%20%20%22%2e%22%0a%20%20%20%20%20%20string%20arr%3dany%28gen%5fdips
%28%2209%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fsign%7b%0a%20%20%20%20%
20%20char%20sign%3dany%5fchar%28%22%2d%2b%22%29%3b%0a%20%20%20%20%7d%0a%20%20%20
%20t%5fexp%7b%0a%20%20%20%20%20%20char%20e%3dany%5fchar%28%22eE%22%29%3b%0a%20%2
0%20%20%20%20TAutoPtr%3ct%5fsign%3e%20sign%3f%3b%0a%20%20%20%20%20%20string%20ar
r%3dany%28gen%5fdips%28%2209%22%29%29%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fnum
%3ai%5fval%7b%0a%20%20%20%20%20%20char%20first%3dany%5fchar%28gen%5fdips%28%2219
%22%29%29%3b%0a%20%20%20%20%20%20string%20num%3dany%28gen%5fdips%28%2209%22%29%2
9%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fzero%3ai%5fval%7b%0a%20%20%20%20%20%
20%220%22%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%7b%0a%20%20%20%20%20%20TAutoP
tr%3ci%5fval%3e%20val%3b%0a%20%20%20%20%20%20TAutoPtr%3ct%5ffrac%3e%20frac%3b%0a
%20%20%20%20%20%20TAutoPtr%3ct%5fexp%3e%20exp%3f%3b%0a%20%20%20%20%7d%0a%20%20%2
0%20string%20value%3dstr%3ct%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fvar%5fex
pr%3ai%5fexpr%7b%0a%20%20%20%20t%5felem%7b%0a%20%20%20%20%20%20%22%5b%22%0a%20%2
0%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20%20%20t%5flev13%20expr%3b%0a%20%
20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%20%20%22%5d%22%0a%20%20%20%20%
7d%0a%20%20%20%20t%5fitem%7b%0a%20%20%20%20%20%20t%5fname%20name%3b%0a%20%20%20%
20%20%20vector%3ct%5felem%3e%20arr%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimp
l%7b%0a%20%20%20%20%20%20vector%3ct%5fitem%3e%20arr%3dvec%28%22%2e%22%29%3b%0a%2
0%20%20%20%7d%0a%20%20%20%20t%5fimpl%20body%3b%0a%20%20%7d%0a%20%20t%5fblock%5fe
xpr%3ai%5fexpr%7b%0a%20%20%20%20%22%28%22%0a%20%20%20%20t%5flev13%20body%3b%0a%2
0%20%20%20%22%29%22%0a%20%20%7d%0a%20%20t%5fcall%5fparam%7b%0a%20%20%20%20t%5fse
p%20sep0%3f%3b%0a%20%20%20%20t%5flev13%20body%3b%0a%20%20%20%20t%5fsep%20sep1%3f
%3b%0a%20%20%7d%0a%20%20t%5fcall%5fparams%7b%0a%20%20%20%20%22%28%22%0a%20%20%20
%20t%5fsep%20sep%3f%3b%0a%20%20%20%20vector%3ct%5fcall%5fparam%3e%20arr%3dvec%28
%22%2c%22%29%3f%3b%0a%20%20%20%20%22%29%22%0a%20%20%7d%0a%20%20t%5fcall%5fexpr%3
ai%5fexpr%7b%0a%20%20%20%20t%5fdot%3ai%5fcall%7b%0a%20%20%20%20%20%20t%5fvar%5fe
xpr%3a%3at%5fimpl%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fcolon%3ai%5fcall
%7b%0a%20%20%20%20%20%20vector%3ct%5fname%3e%20arr%3dbin%5foper%28%22%3a%3a%22%2
9%3b%0a%20%20%20%20%7d%0a%20%20%20%20TAutoPtr%3ci%5fcall%3e%20call%3b%0a%20%20%2
0%20t%5fsep%20sep%3f%3b%0a%20%20%20%20t%5fcall%5fparams%20params%3b%0a%20%20%7d%
0a%20%20t%5fparam%7b%0a%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20string%20t
ype%3dstr%3ct%5ftype%5fexpr%3e%28%29%3b%0a%20%20%20%20t%5fsep%20sep1%3b%0a%20%20
%20%20t%5fname%20name%3b%0a%20%20%20%20t%5fsep%20sep2%3f%3b%0a%20%20%7d%0a%20%20
t%5fparams%7b%0a%20%20%20%20%22%28%22%0a%20%20%20%20vector%3ct%5fparam%3e%20arr%
3dvec%28%22%2c%22%29%3f%3b%0a%20%20%20%20t%5fsep%20sep%3f%3b%0a%20%20%20%20%22%2
9%22%0a%20%20%7d%0a%20%20t%5fset%5foper%7b%0a%20%20%20%20t%5fvar%5fexpr%3a%3at%5
fimpl%20var%3b%0a%20%20%20%20string%20oper%3dany%5fstr%5ffrom%5fvec%28split%28%2
2%3d%2c%2b%3d%2c%2d%3d%2c%2a%3d%2c%2f%3d%2c%25%3d%2c%7c%3d%2c%26%3d%2c%5e%3d%2c%
3c%3c%3d%2c%3e%3e%3d%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20t%5flev13%20expr%3b%0
a%20%20%7d%0a%20%20t%5fset%5foper%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5fset%5fo
per%20body%3b%0a%20%20%20%20%22%3b%22%0a%20%20%7d%0a%20%20t%5ffunc%5fstat%3ai%5f
stat%7b%0a%20%20%20%20t%5fimpl%7b%0a%20%20%20%20%20%20string%20type%3dstr%3ct%5f
type%5fexpr%3e%28%29%3b%0a%20%20%20%20%20%20t%5fsep%20sep0%3b%0a%20%20%20%20%20%
20t%5fname%20name%3b%0a%20%20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%20%
20t%5fparams%20params%3b%0a%20%20%20%20%20%20t%5fsep%20sep2%3f%3b%0a%20%20%20%20
%20%20t%5fcommand%5fblock%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fimpl%20b
ody%3b%0a%20%20%7d%0a%20%20t%5foper%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5fname%
20type%3b%0a%20%20%20%20t%5fsep%20sep0%3b%0a%20%20%20%20%22operator%22%0a%20%20%
20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20string%20oper%3dany%5fstr%5ffrom%5fvec%2
8split%28%22%3d%2c%2b%3d%2c%2d%3d%2c%2a%3d%2c%2f%3d%2c%25%3d%2c%7c%3d%2c%26%3d%2
c%5e%3d%2c%3c%3c%3d%2c%3e%3e%3d%2c%7c%7c%2c%26%26%2c%7c%2c%5e%2c%26%2c%3d%3d%2c%
21%3d%2c%3c%2c%3c%3d%2c%3e%2c%3e%3d%2c%3c%3c%2c%3e%3e%2c%2b%2c%2d%2c%2a%2c%2f%2c
%25%2c%2b%2b%2c%2d%2d%2c%7e%2c%21%22%2c%22%2c%22%29%29%3b%0a%20%20%20%20t%5fsep%
20sep2%3f%3b%0a%20%20%20%20t%5fparams%20params%3b%0a%20%20%20%20t%5fsep%20sep3%3
f%3b%0a%20%20%20%20t%5fcommand%5fblock%20body%3b%0a%20%20%7d%0a%20%20t%5fret%5fs
tat%3ai%5fstat%7b%0a%20%20%20%20%22return%22%0a%20%20%20%20t%5fsep%20sep0%3b%0a%
20%20%20%20t%5flev13%20body%3b%0a%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20
%22%3b%22%0a%20%20%7d%0a%20%20t%5fnull%5fstat%3ai%5fstat%7b%0a%20%20%20%20%22%3b
%22%0a%20%20%7d%0a%20%20t%5fpostfix%5foper%7b%0a%20%20%20%20t%5fvar%5fexpr%3a%3a
t%5fimpl%20var%3b%0a%20%20%20%20string%20oper%3dany%5fstr%5ffrom%5fvec%28split%2
8%22%2b%2b%2c%2d%2d%22%2c%22%2c%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fpostfix%5fop
er%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5fpostfix%5foper%20body%3b%0a%20%20%7d%0
a%20%20t%5fbreak%5fstat%3ai%5fstat%7b%0a%20%20%20%20%22break%3b%22%0a%20%20%7d%0
a%20%20t%5fcontinue%5fstat%3ai%5fstat%7b%0a%20%20%20%20%22continue%3b%22%0a%20%2
0%7d%0a%20%20t%5ffor%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5fset%3ai%5fnext%7b%0a
%20%20%20%20%20%20t%5fset%5foper%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fp
ostfix%3ai%5fnext%7b%0a%20%20%20%20%20%20t%5fpostfix%5foper%20body%3b%0a%20%20%2
0%20%7d%0a%20%20%20%20t%5fnext%7b%0a%20%20%20%20%20%20TAutoPtr%3ci%5fnext%3e%20b
ody%3b%0a%20%20%20%20%7d%0a%20%20%20%20%22for%22%0a%20%20%20%20t%5fsep%20sep0%3f
%3b%0a%20%20%20%20%22%28%22%0a%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20TAu
toPtr%3ct%5fvar%5fstat%3a%3at%5fimpl%3e%20init%3f%3b%0a%20%20%20%20t%5fsep%20sep
2%3f%3b%0a%20%20%20%20%22%3b%22%0a%20%20%20%20t%5fsep%20sep3%3f%3b%0a%20%20%20%2
0TAutoPtr%3ct%5flev13%3e%20cond%3f%3b%0a%20%20%20%20t%5fsep%20sep4%3f%3b%0a%20%2
0%20%20%22%3b%22%0a%20%20%20%20t%5fsep%20sep5%3f%3b%0a%20%20%20%20TAutoPtr%3ct%5
fnext%3e%20next%3f%3b%0a%20%20%20%20t%5fsep%20sep6%3f%3b%0a%20%20%20%20%22%29%22
%0a%20%20%20%20t%5fsep%20sep7%3f%3b%0a%20%20%20%20TAutoPtr%3ci%5fstat%3e%20body%
3b%0a%20%20%7d%0a%20%20t%5fif%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5felse%7b%0a%
20%20%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20%20%20%22else%22%0a%20%20%20
%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%20%20TAutoPtr%3ci%5fstat%3e%20body%
3b%0a%20%20%20%20%7d%0a%20%20%20%20%22if%22%0a%20%20%20%20t%5fsep%20sep0%3f%3b%0
a%20%20%20%20%22%28%22%0a%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20t%5flev1
3%20cond%3b%0a%20%20%20%20t%5fsep%20sep2%3f%3b%0a%20%20%20%20%22%29%22%0a%20%20%
20%20t%5fsep%20sep3%3f%3b%0a%20%20%20%20TAutoPtr%3ci%5fstat%3e%20bef%3b%0a%20%20
%20%20TAutoPtr%3ct%5felse%3e%20aft%3f%3b%0a%20%20%7d%0a%20%20struct%20t%5fsep%5f
struct%3b%0a%20%20t%5fstruct%7b%0a%20%20%20%20t%5ffield%7b%0a%20%20%20%20%20%20t
%5fsep%20sep0%3f%3b%0a%20%20%20%20%20%20t%5fvar%5fstat%3a%3at%5ftype%5fimpl%20bo
dy%3b%0a%20%20%20%20%20%20%22%3b%22%0a%20%20%20%20%20%20t%5fsep%20sep1%3f%3b%0a%
20%20%20%20%7d%0a%20%20%20%20t%5fmethod%7b%0a%20%20%20%20%20%20t%5fsep%20sep0%3f
%3b%0a%20%20%20%20%20%20t%5ffunc%5fstat%3a%3at%5fimpl%20body%3b%0a%20%20%20%20%2
0%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20%22struct%22%0a%20%20%2
0%20t%5fsep%20sep0%3b%0a%20%20%20%20t%5fname%20name%3b%0a%20%20%20%20t%5fsep%20s
ep1%3f%3b%0a%20%20%20%20%22%7b%22%0a%20%20%20%20vector%3ct%5fsep%5fstruct%3e%20a
rr%3f%3b%0a%20%20%20%20vector%3ct%5ffield%3e%20fields%3f%3b%0a%20%20%20%20vector
%3ct%5fmethod%3e%20methods%3f%3b%0a%20%20%20%20%22%7d%22%0a%20%20%7d%0a%20%20t%5
fsep%5fstruct%7b%0a%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20t%5fstruct%20b
ody%3b%0a%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%7d%0a%20%20t%5fstruct%5fstat%
3ai%5fstat%7b%0a%20%20%20%20t%5fstruct%20body%3b%0a%20%20%7d%0a%20%20t%5ftemplat
e%5fstat%3ai%5fstat%7b%0a%20%20%20%20t%5fparam%7b%0a%20%20%20%20%20%20t%5ftype%7
b%0a%20%20%20%20%20%20%20%20%22class%22%0a%20%20%20%20%20%20%7d%0a%20%20%20%20%2
0%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20%20%20t%5ftype%20type%3b%0a%20%20%20%20%2
0%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20%20%20t%5fname%20name%3b%0a%20%20%20%20%2
0%20t%5fsep%20sep2%3f%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fparams%7b%0a%20%20%
20%20%20%20%22%7b%22%0a%20%20%20%20%20%20vector%3ct%5fparam%3e%20arr%3dvec%28%22
%2c%22%29%3b%0a%20%20%20%20%20%20%22%7d%22%0a%20%20%20%20%7d%0a%20%20%20%20t%5ff
unc%5fbody%3ai%5fbody%7b%0a%20%20%20%20%20%20t%5ffunc%5fstat%3a%3at%5fimpl%20bod
y%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5foper%5fbody%3ai%5fbody%7b%0a%20%20%20%2
0%20%20t%5foper%5fstat%20body%3b%0a%20%20%20%20%7d%0a%20%20%20%20t%5fstruct%5fbo
dy%3ai%5fbody%7b%0a%20%20%20%20%20%20t%5fstruct%20body%3b%0a%20%20%20%20%7d%0a%2
0%20%20%20%22template%22%0a%20%20%20%20t%5fsep%20sep0%3f%3b%0a%20%20%20%20t%5fpa
rams%20params%3b%0a%20%20%20%20t%5fsep%20sep1%3f%3b%0a%20%20%20%20TAutoPtr%3ci%5
fbody%3e%20body%3b%0a%20%20%7d%0a%20%20%2f%2f%5f%5femit%28vector%5fqap%5fmsg%2et
o%5fstring%28%29%2esplit%28%22qap%5fmsg%22%29%2ejoin%28%22qap%5fgeom3f%5fsobjm%2
2%29%29%3b%0a%20%20t%5femit%5fstat%3ai%5fstat%7b%0a%20%20%20%20%22%5f%5femit%28%
22%0a%20%20%20%20t%5fname%20name%3b%0a%20%20%20%20%22%2eto%5fstring%28%29%2espli
t%28%22%0a%20%20%20%20t%5fstring%20bef%3b%0a%20%20%20%20%22%29%2ejoin%28%22%0a%2
0%20%20%20t%5fstring%20aft%3b%0a%20%20%20%20%22%29%29%3b%22%0a%20%20%7d%0a%7d
*/
struct t_ast2json_conv:  t_simple_stat_lex::i_str_item::i_visitor,
  t_simple_stat_lex::i_char_item::i_visitor,
  t_simple_stat_lex::i_sep::i_visitor,
  t_simple_stat_lex::i_expr::i_visitor,
  t_simple_stat_lex::t_int_expr::i_val::i_visitor,
  t_simple_stat_lex::i_stat::i_visitor,
  t_simple_stat_lex::t_var_stat::i_impl::i_visitor,
  t_simple_stat_lex::t_real_expr::i_val::i_visitor,
  t_simple_stat_lex::t_call_expr::i_call::i_visitor,
  t_simple_stat_lex::t_for_stat::i_next::i_visitor,
  t_simple_stat_lex::t_template_stat::i_body::i_visitor{
/*  F(t_simple_stat_lex::t_str_item_raw)
  F(t_simple_stat_lex::t_str_item_hex)
  F(t_simple_stat_lex::t_str_item_num)
  F(t_simple_stat_lex::t_str_item_fix)
  F(t_simple_stat_lex::t_str_item::t_impl)
  F(t_simple_stat_lex::t_str_item)
  F(t_simple_stat_lex::t_char_item_raw)
  F(t_simple_stat_lex::t_char_item_hex)
  F(t_simple_stat_lex::t_char_item_num)
  F(t_simple_stat_lex::t_char_item_fix)
  F(t_simple_stat_lex::t_char_item::t_impl)
  F(t_simple_stat_lex::t_char_item)
  F(t_simple_stat_lex::t_sep_seq)
  F(t_simple_stat_lex::t_c_comment)
  F(t_simple_stat_lex::t_cpp_comment)
  F(t_simple_stat_lex::t_sep::t_impl)
  F(t_simple_stat_lex::t_sep)
  F(t_simple_stat_lex::t_name::t_keyword)
  F(t_simple_stat_lex::t_name::t_impl)
  F(t_simple_stat_lex::t_name::t_impl_ex)
  F(t_simple_stat_lex::t_name)
  F(t_simple_stat_lex::t_lev00)
  F(t_simple_stat_lex::t_lev03::t_oper)
  F(t_simple_stat_lex::t_lev03::t_item)
  F(t_simple_stat_lex::t_lev03)
  F(t_simple_stat_lex::t_lev04::t_oper)
  F(t_simple_stat_lex::t_lev04::t_item)
  F(t_simple_stat_lex::t_lev04)
  F(t_simple_stat_lex::t_lev05::t_oper)
  F(t_simple_stat_lex::t_lev05::t_item)
  F(t_simple_stat_lex::t_lev05)
  F(t_simple_stat_lex::t_lev06::t_oper)
  F(t_simple_stat_lex::t_lev06::t_item)
  F(t_simple_stat_lex::t_lev06)
  F(t_simple_stat_lex::t_lev07::t_oper)
  F(t_simple_stat_lex::t_lev07::t_item)
  F(t_simple_stat_lex::t_lev07)
  F(t_simple_stat_lex::t_lev08::t_oper)
  F(t_simple_stat_lex::t_lev08::t_item)
  F(t_simple_stat_lex::t_lev08)
  F(t_simple_stat_lex::t_lev09::t_oper)
  F(t_simple_stat_lex::t_lev09::t_item)
  F(t_simple_stat_lex::t_lev09)
  F(t_simple_stat_lex::t_lev10::t_oper)
  F(t_simple_stat_lex::t_lev10::t_item)
  F(t_simple_stat_lex::t_lev10)
  F(t_simple_stat_lex::t_lev11::t_oper)
  F(t_simple_stat_lex::t_lev11::t_item)
  F(t_simple_stat_lex::t_lev11)
  F(t_simple_stat_lex::t_lev12::t_oper)
  F(t_simple_stat_lex::t_lev12::t_item)
  F(t_simple_stat_lex::t_lev12)
  F(t_simple_stat_lex::t_lev13::t_ter_op_part)
  F(t_simple_stat_lex::t_lev13)
  F(t_simple_stat_lex::t_string)
  F(t_simple_stat_lex::t_int_expr::t_zero)
  F(t_simple_stat_lex::t_int_expr::t_num)
  F(t_simple_stat_lex::t_int_expr)
  F(t_simple_stat_lex::t_type_expr::t_params)
  F(t_simple_stat_lex::t_type_expr::t_elem)
  F(t_simple_stat_lex::t_type_expr::t_item)
  F(t_simple_stat_lex::t_type_expr)
  F(t_simple_stat_lex::t_var_stat::t_value)
  F(t_simple_stat_lex::t_var_stat::t_type_impl)
  F(t_simple_stat_lex::t_var_stat::t_auto_impl)
  F(t_simple_stat_lex::t_var_stat::t_impl)
  F(t_simple_stat_lex::t_var_stat)
  F(t_simple_stat_lex::t_sep_stat)
  F(t_simple_stat_lex::t_command_block)
  F(t_simple_stat_lex::t_block_stat)
  F(t_simple_stat_lex::t_expr_stat)
  F(t_simple_stat_lex::t_char_expr)
  F(t_simple_stat_lex::t_bool_expr)
  F(t_simple_stat_lex::t_string_expr)
  F(t_simple_stat_lex::t_real_expr::t_frac)
  F(t_simple_stat_lex::t_real_expr::t_sign)
  F(t_simple_stat_lex::t_real_expr::t_exp)
  F(t_simple_stat_lex::t_real_expr::t_num)
  F(t_simple_stat_lex::t_real_expr::t_zero)
  F(t_simple_stat_lex::t_real_expr::t_impl)
  F(t_simple_stat_lex::t_real_expr)
  F(t_simple_stat_lex::t_var_expr::t_elem)
  F(t_simple_stat_lex::t_var_expr::t_item)
  F(t_simple_stat_lex::t_var_expr::t_impl)
  F(t_simple_stat_lex::t_var_expr)
  F(t_simple_stat_lex::t_block_expr)
  F(t_simple_stat_lex::t_call_param)
  F(t_simple_stat_lex::t_call_params)
  F(t_simple_stat_lex::t_call_expr::t_dot)
  F(t_simple_stat_lex::t_call_expr::t_colon)
  F(t_simple_stat_lex::t_call_expr)
  F(t_simple_stat_lex::t_param)
  F(t_simple_stat_lex::t_params)
  F(t_simple_stat_lex::t_set_oper)
  F(t_simple_stat_lex::t_set_oper_stat)
  F(t_simple_stat_lex::t_func_stat::t_impl)
  F(t_simple_stat_lex::t_func_stat)
  F(t_simple_stat_lex::t_oper_stat)
  F(t_simple_stat_lex::t_ret_stat)
  F(t_simple_stat_lex::t_null_stat)
  F(t_simple_stat_lex::t_postfix_oper)
  F(t_simple_stat_lex::t_postfix_oper_stat)
  F(t_simple_stat_lex::t_break_stat)
  F(t_simple_stat_lex::t_continue_stat)
  F(t_simple_stat_lex::t_for_stat::t_set)
  F(t_simple_stat_lex::t_for_stat::t_postfix)
  F(t_simple_stat_lex::t_for_stat::t_next)
  F(t_simple_stat_lex::t_for_stat)
  F(t_simple_stat_lex::t_if_stat::t_else)
  F(t_simple_stat_lex::t_if_stat)
  F(t_simple_stat_lex::t_struct::t_field)
  F(t_simple_stat_lex::t_struct::t_method)
  F(t_simple_stat_lex::t_struct)
  F(t_simple_stat_lex::t_sep_struct)
  F(t_simple_stat_lex::t_struct_stat)
  F(t_simple_stat_lex::t_template_stat::t_param::t_type)
  F(t_simple_stat_lex::t_template_stat::t_param)
  F(t_simple_stat_lex::t_template_stat::t_params)
  F(t_simple_stat_lex::t_template_stat::t_func_body)
  F(t_simple_stat_lex::t_template_stat::t_oper_body)
  F(t_simple_stat_lex::t_template_stat::t_struct_body)
  F(t_simple_stat_lex::t_template_stat)
  F(t_simple_stat_lex::t_emit_stat)
  F(t_simple_stat_lex)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_simple_stat_lex::t_str_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_str_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_str_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_str_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_str_item::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_str_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item::t_impl&r){
    out.begin_object();
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_sep_seq&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_seq");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_c_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_c_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_cpp_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_cpp_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_sep::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_sep&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_name::t_keyword&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_name::t_impl&r){
    out.begin_object();
    out.key("A");
    Do(r.A);
    out.key("B");
    Do(r.B);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_name::t_impl_ex&r){
    out.begin_object();
    out.key("impl");
    Do(r.impl);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_name&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev00&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev03::t_oper&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev03::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev03&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev04::t_oper&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev04::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev04&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev05::t_oper&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev05::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev05&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev06::t_oper&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev06::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev06&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev07::t_oper&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev07::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev07&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev08::t_oper&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev08::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev08&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev09::t_oper&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev09::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev09&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev10::t_oper&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev10::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev10&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev11::t_oper&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev11::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev11&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev12::t_oper&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev12::t_item&r){
    out.begin_object();
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev12&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev13::t_ter_op_part&r){
    out.begin_object();
    out.key("true_expr");
    Do(r.true_expr);
    out.key("false_expr");
    Do(r.false_expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_lev13&r){
    out.begin_object();
    out.key("expr");
    Do(r.expr);
    out.key("ter_op_part");
    Do(r.ter_op_part);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_string&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_int_expr::t_zero&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_zero");poly=false;}
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_int_expr::t_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_num");poly=false;}
    out.key("first");
    Do(r.first);
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_int_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_int_expr");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_type_expr::t_params&r){
    out.begin_object();
    out.key("type");
    Do(r.type);
    out.key("count");
    Do(r.count);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_type_expr::t_elem&r){
    out.begin_object();
    out.key("name");
    Do(r.name);
    out.key("params");
    Do(r.params);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_type_expr::t_item&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_type_expr&r){
    out.begin_object();
    out.key("first");
    Do(r.first);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_stat::t_value&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_stat::t_type_impl&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_type_impl");poly=false;}
    out.key("type");
    Do(r.type);
    out.key("sep0");
    Do(r.sep0);
    out.key("name");
    Do(r.name);
    out.key("value");
    Do(r.value);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_stat::t_auto_impl&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_auto_impl");poly=false;}
    out.key("sep0");
    Do(r.sep0);
    out.key("name");
    Do(r.name);
    out.key("value");
    Do(r.value);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_stat::t_impl&r){
    out.begin_object();
    out.key("impl");
    Do(r.impl);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_var_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_sep_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_stat");poly=false;}
    out.key("sep");
    Do(r.sep);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_command_block&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_block_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_block_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_expr_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_expr_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_char_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_expr");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_bool_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_bool_expr");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_string_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_string_expr");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_frac&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_sign&r){
    out.begin_object();
    out.key("sign");
    Do(r.sign);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_exp&r){
    out.begin_object();
    out.key("e");
    Do(r.e);
    out.key("sign");
    Do(r.sign);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_num");poly=false;}
    out.key("first");
    Do(r.first);
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_zero&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_zero");poly=false;}
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr::t_impl&r){
    out.begin_object();
    out.key("val");
    Do(r.val);
    out.key("frac");
    Do(r.frac);
    out.key("exp");
    Do(r.exp);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_real_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_real_expr");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_expr::t_elem&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("expr");
    Do(r.expr);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_expr::t_item&r){
    out.begin_object();
    out.key("name");
    Do(r.name);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_expr::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_var_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_var_expr");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_block_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_block_expr");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_call_param&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("body");
    Do(r.body);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_call_params&r){
    out.begin_object();
    out.key("sep");
    Do(r.sep);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_call_expr::t_dot&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_dot");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_call_expr::t_colon&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_colon");poly=false;}
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_call_expr&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_call_expr");poly=false;}
    out.key("call");
    Do(r.call);
    out.key("sep");
    Do(r.sep);
    out.key("params");
    Do(r.params);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_param&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("type");
    Do(r.type);
    out.key("sep1");
    Do(r.sep1);
    out.key("name");
    Do(r.name);
    out.key("sep2");
    Do(r.sep2);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_params&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.key("sep");
    Do(r.sep);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_set_oper&r){
    out.begin_object();
    out.key("var");
    Do(r.var);
    out.key("oper");
    Do(r.oper);
    out.key("expr");
    Do(r.expr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_set_oper_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_set_oper_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_func_stat::t_impl&r){
    out.begin_object();
    out.key("type");
    Do(r.type);
    out.key("sep0");
    Do(r.sep0);
    out.key("name");
    Do(r.name);
    out.key("sep1");
    Do(r.sep1);
    out.key("params");
    Do(r.params);
    out.key("sep2");
    Do(r.sep2);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_func_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_func_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_oper_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_oper_stat");poly=false;}
    out.key("type");
    Do(r.type);
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("oper");
    Do(r.oper);
    out.key("sep2");
    Do(r.sep2);
    out.key("params");
    Do(r.params);
    out.key("sep3");
    Do(r.sep3);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_ret_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ret_stat");poly=false;}
    out.key("sep0");
    Do(r.sep0);
    out.key("body");
    Do(r.body);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_null_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_null_stat");poly=false;}
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_postfix_oper&r){
    out.begin_object();
    out.key("var");
    Do(r.var);
    out.key("oper");
    Do(r.oper);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_postfix_oper_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_postfix_oper_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_break_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_break_stat");poly=false;}
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_continue_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_continue_stat");poly=false;}
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_for_stat::t_set&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_set");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_for_stat::t_postfix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_postfix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_for_stat::t_next&r){
    out.begin_object();
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_for_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_for_stat");poly=false;}
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("init");
    Do(r.init);
    out.key("sep2");
    Do(r.sep2);
    out.key("sep3");
    Do(r.sep3);
    out.key("cond");
    Do(r.cond);
    out.key("sep4");
    Do(r.sep4);
    out.key("sep5");
    Do(r.sep5);
    out.key("next");
    Do(r.next);
    out.key("sep6");
    Do(r.sep6);
    out.key("sep7");
    Do(r.sep7);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_if_stat::t_else&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_if_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_if_stat");poly=false;}
    out.key("sep0");
    Do(r.sep0);
    out.key("sep1");
    Do(r.sep1);
    out.key("cond");
    Do(r.cond);
    out.key("sep2");
    Do(r.sep2);
    out.key("sep3");
    Do(r.sep3);
    out.key("bef");
    Do(r.bef);
    out.key("aft");
    Do(r.aft);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_struct::t_field&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("body");
    Do(r.body);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_struct::t_method&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("body");
    Do(r.body);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_struct&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("name");
    Do(r.name);
    out.key("sep1");
    Do(r.sep1);
    out.key("arr");
    Do(r.arr);
    out.key("fields");
    Do(r.fields);
    out.key("methods");
    Do(r.methods);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_sep_struct&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("body");
    Do(r.body);
    out.key("sep1");
    Do(r.sep1);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_struct_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_struct_stat");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_param::t_type&r){
    out.begin_object();
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_param&r){
    out.begin_object();
    out.key("sep0");
    Do(r.sep0);
    out.key("type");
    Do(r.type);
    out.key("sep1");
    Do(r.sep1);
    out.key("name");
    Do(r.name);
    out.key("sep2");
    Do(r.sep2);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_params&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_func_body&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_func_body");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_oper_body&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_oper_body");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat::t_struct_body&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_struct_body");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_template_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_template_stat");poly=false;}
    out.key("sep0");
    Do(r.sep0);
    out.key("params");
    Do(r.params);
    out.key("sep1");
    Do(r.sep1);
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_simple_stat_lex::t_emit_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_emit_stat");poly=false;}
    out.key("name");
    Do(r.name);
    out.key("bef");
    Do(r.bef);
    out.key("aft");
    Do(r.aft);
    out.end_object();
  }
  void Do(t_simple_stat_lex&r){
    out.begin_object();
    out.end_object();
  }
};
struct t_ast_vistor:  t_simple_stat_lex::i_str_item::i_visitor,
  t_simple_stat_lex::i_char_item::i_visitor,
  t_simple_stat_lex::i_sep::i_visitor,
  t_simple_stat_lex::i_expr::i_visitor,
  t_simple_stat_lex::t_int_expr::i_val::i_visitor,
  t_simple_stat_lex::i_stat::i_visitor,
  t_simple_stat_lex::t_var_stat::i_impl::i_visitor,
  t_simple_stat_lex::t_real_expr::i_val::i_visitor,
  t_simple_stat_lex::t_call_expr::i_call::i_visitor,
  t_simple_stat_lex::t_for_stat::i_next::i_visitor,
  t_simple_stat_lex::t_template_stat::i_body::i_visitor{
/*  F(t_simple_stat_lex::t_str_item_raw)
  F(t_simple_stat_lex::t_str_item_hex)
  F(t_simple_stat_lex::t_str_item_num)
  F(t_simple_stat_lex::t_str_item_fix)
  F(t_simple_stat_lex::t_str_item::t_impl)
  F(t_simple_stat_lex::t_str_item)
  F(t_simple_stat_lex::t_char_item_raw)
  F(t_simple_stat_lex::t_char_item_hex)
  F(t_simple_stat_lex::t_char_item_num)
  F(t_simple_stat_lex::t_char_item_fix)
  F(t_simple_stat_lex::t_char_item::t_impl)
  F(t_simple_stat_lex::t_char_item)
  F(t_simple_stat_lex::t_sep_seq)
  F(t_simple_stat_lex::t_c_comment)
  F(t_simple_stat_lex::t_cpp_comment)
  F(t_simple_stat_lex::t_sep::t_impl)
  F(t_simple_stat_lex::t_sep)
  F(t_simple_stat_lex::t_name::t_keyword)
  F(t_simple_stat_lex::t_name::t_impl)
  F(t_simple_stat_lex::t_name::t_impl_ex)
  F(t_simple_stat_lex::t_name)
  F(t_simple_stat_lex::t_lev00)
  F(t_simple_stat_lex::t_lev03::t_oper)
  F(t_simple_stat_lex::t_lev03::t_item)
  F(t_simple_stat_lex::t_lev03)
  F(t_simple_stat_lex::t_lev04::t_oper)
  F(t_simple_stat_lex::t_lev04::t_item)
  F(t_simple_stat_lex::t_lev04)
  F(t_simple_stat_lex::t_lev05::t_oper)
  F(t_simple_stat_lex::t_lev05::t_item)
  F(t_simple_stat_lex::t_lev05)
  F(t_simple_stat_lex::t_lev06::t_oper)
  F(t_simple_stat_lex::t_lev06::t_item)
  F(t_simple_stat_lex::t_lev06)
  F(t_simple_stat_lex::t_lev07::t_oper)
  F(t_simple_stat_lex::t_lev07::t_item)
  F(t_simple_stat_lex::t_lev07)
  F(t_simple_stat_lex::t_lev08::t_oper)
  F(t_simple_stat_lex::t_lev08::t_item)
  F(t_simple_stat_lex::t_lev08)
  F(t_simple_stat_lex::t_lev09::t_oper)
  F(t_simple_stat_lex::t_lev09::t_item)
  F(t_simple_stat_lex::t_lev09)
  F(t_simple_stat_lex::t_lev10::t_oper)
  F(t_simple_stat_lex::t_lev10::t_item)
  F(t_simple_stat_lex::t_lev10)
  F(t_simple_stat_lex::t_lev11::t_oper)
  F(t_simple_stat_lex::t_lev11::t_item)
  F(t_simple_stat_lex::t_lev11)
  F(t_simple_stat_lex::t_lev12::t_oper)
  F(t_simple_stat_lex::t_lev12::t_item)
  F(t_simple_stat_lex::t_lev12)
  F(t_simple_stat_lex::t_lev13::t_ter_op_part)
  F(t_simple_stat_lex::t_lev13)
  F(t_simple_stat_lex::t_string)
  F(t_simple_stat_lex::t_int_expr::t_zero)
  F(t_simple_stat_lex::t_int_expr::t_num)
  F(t_simple_stat_lex::t_int_expr)
  F(t_simple_stat_lex::t_type_expr::t_params)
  F(t_simple_stat_lex::t_type_expr::t_elem)
  F(t_simple_stat_lex::t_type_expr::t_item)
  F(t_simple_stat_lex::t_type_expr)
  F(t_simple_stat_lex::t_var_stat::t_value)
  F(t_simple_stat_lex::t_var_stat::t_type_impl)
  F(t_simple_stat_lex::t_var_stat::t_auto_impl)
  F(t_simple_stat_lex::t_var_stat::t_impl)
  F(t_simple_stat_lex::t_var_stat)
  F(t_simple_stat_lex::t_sep_stat)
  F(t_simple_stat_lex::t_command_block)
  F(t_simple_stat_lex::t_block_stat)
  F(t_simple_stat_lex::t_expr_stat)
  F(t_simple_stat_lex::t_char_expr)
  F(t_simple_stat_lex::t_bool_expr)
  F(t_simple_stat_lex::t_string_expr)
  F(t_simple_stat_lex::t_real_expr::t_frac)
  F(t_simple_stat_lex::t_real_expr::t_sign)
  F(t_simple_stat_lex::t_real_expr::t_exp)
  F(t_simple_stat_lex::t_real_expr::t_num)
  F(t_simple_stat_lex::t_real_expr::t_zero)
  F(t_simple_stat_lex::t_real_expr::t_impl)
  F(t_simple_stat_lex::t_real_expr)
  F(t_simple_stat_lex::t_var_expr::t_elem)
  F(t_simple_stat_lex::t_var_expr::t_item)
  F(t_simple_stat_lex::t_var_expr::t_impl)
  F(t_simple_stat_lex::t_var_expr)
  F(t_simple_stat_lex::t_block_expr)
  F(t_simple_stat_lex::t_call_param)
  F(t_simple_stat_lex::t_call_params)
  F(t_simple_stat_lex::t_call_expr::t_dot)
  F(t_simple_stat_lex::t_call_expr::t_colon)
  F(t_simple_stat_lex::t_call_expr)
  F(t_simple_stat_lex::t_param)
  F(t_simple_stat_lex::t_params)
  F(t_simple_stat_lex::t_set_oper)
  F(t_simple_stat_lex::t_set_oper_stat)
  F(t_simple_stat_lex::t_func_stat::t_impl)
  F(t_simple_stat_lex::t_func_stat)
  F(t_simple_stat_lex::t_oper_stat)
  F(t_simple_stat_lex::t_ret_stat)
  F(t_simple_stat_lex::t_null_stat)
  F(t_simple_stat_lex::t_postfix_oper)
  F(t_simple_stat_lex::t_postfix_oper_stat)
  F(t_simple_stat_lex::t_break_stat)
  F(t_simple_stat_lex::t_continue_stat)
  F(t_simple_stat_lex::t_for_stat::t_set)
  F(t_simple_stat_lex::t_for_stat::t_postfix)
  F(t_simple_stat_lex::t_for_stat::t_next)
  F(t_simple_stat_lex::t_for_stat)
  F(t_simple_stat_lex::t_if_stat::t_else)
  F(t_simple_stat_lex::t_if_stat)
  F(t_simple_stat_lex::t_struct::t_field)
  F(t_simple_stat_lex::t_struct::t_method)
  F(t_simple_stat_lex::t_struct)
  F(t_simple_stat_lex::t_sep_struct)
  F(t_simple_stat_lex::t_struct_stat)
  F(t_simple_stat_lex::t_template_stat::t_param::t_type)
  F(t_simple_stat_lex::t_template_stat::t_param)
  F(t_simple_stat_lex::t_template_stat::t_params)
  F(t_simple_stat_lex::t_template_stat::t_func_body)
  F(t_simple_stat_lex::t_template_stat::t_oper_body)
  F(t_simple_stat_lex::t_template_stat::t_struct_body)
  F(t_simple_stat_lex::t_template_stat)
  F(t_simple_stat_lex::t_emit_stat)
  F(t_simple_stat_lex)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_simple_stat_lex::t_str_item_raw&r){
  }
  void Do(t_simple_stat_lex::t_str_item_hex&r){
  }
  void Do(t_simple_stat_lex::t_str_item_num&r){
  }
  void Do(t_simple_stat_lex::t_str_item_fix&r){
  }
  void Do(t_simple_stat_lex::t_str_item::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_str_item&r){
  }
  void Do(t_simple_stat_lex::t_char_item_raw&r){
  }
  void Do(t_simple_stat_lex::t_char_item_hex&r){
  }
  void Do(t_simple_stat_lex::t_char_item_num&r){
  }
  void Do(t_simple_stat_lex::t_char_item_fix&r){
  }
  void Do(t_simple_stat_lex::t_char_item::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_char_item&r){
  }
  void Do(t_simple_stat_lex::t_sep_seq&r){
  }
  void Do(t_simple_stat_lex::t_c_comment&r){
  }
  void Do(t_simple_stat_lex::t_cpp_comment&r){
  }
  void Do(t_simple_stat_lex::t_sep::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_sep&r){
  }
  void Do(t_simple_stat_lex::t_name::t_keyword&r){
  }
  void Do(t_simple_stat_lex::t_name::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_name::t_impl_ex&r){
  }
  void Do(t_simple_stat_lex::t_name&r){
  }
  void Do(t_simple_stat_lex::t_lev00&r){
  }
  void Do(t_simple_stat_lex::t_lev03::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev03::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev03&r){
  }
  void Do(t_simple_stat_lex::t_lev04::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev04::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev04&r){
  }
  void Do(t_simple_stat_lex::t_lev05::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev05::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev05&r){
  }
  void Do(t_simple_stat_lex::t_lev06::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev06::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev06&r){
  }
  void Do(t_simple_stat_lex::t_lev07::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev07::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev07&r){
  }
  void Do(t_simple_stat_lex::t_lev08::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev08::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev08&r){
  }
  void Do(t_simple_stat_lex::t_lev09::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev09::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev09&r){
  }
  void Do(t_simple_stat_lex::t_lev10::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev10::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev10&r){
  }
  void Do(t_simple_stat_lex::t_lev11::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev11::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev11&r){
  }
  void Do(t_simple_stat_lex::t_lev12::t_oper&r){
  }
  void Do(t_simple_stat_lex::t_lev12::t_item&r){
  }
  void Do(t_simple_stat_lex::t_lev12&r){
  }
  void Do(t_simple_stat_lex::t_lev13::t_ter_op_part&r){
  }
  void Do(t_simple_stat_lex::t_lev13&r){
  }
  void Do(t_simple_stat_lex::t_string&r){
  }
  void Do(t_simple_stat_lex::t_int_expr::t_zero&r){
  }
  void Do(t_simple_stat_lex::t_int_expr::t_num&r){
  }
  void Do(t_simple_stat_lex::t_int_expr&r){
  }
  void Do(t_simple_stat_lex::t_type_expr::t_params&r){
  }
  void Do(t_simple_stat_lex::t_type_expr::t_elem&r){
  }
  void Do(t_simple_stat_lex::t_type_expr::t_item&r){
  }
  void Do(t_simple_stat_lex::t_type_expr&r){
  }
  void Do(t_simple_stat_lex::t_var_stat::t_value&r){
  }
  void Do(t_simple_stat_lex::t_var_stat::t_type_impl&r){
  }
  void Do(t_simple_stat_lex::t_var_stat::t_auto_impl&r){
  }
  void Do(t_simple_stat_lex::t_var_stat::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_var_stat&r){
  }
  void Do(t_simple_stat_lex::t_sep_stat&r){
  }
  void Do(t_simple_stat_lex::t_command_block&r){
  }
  void Do(t_simple_stat_lex::t_block_stat&r){
  }
  void Do(t_simple_stat_lex::t_expr_stat&r){
  }
  void Do(t_simple_stat_lex::t_char_expr&r){
  }
  void Do(t_simple_stat_lex::t_bool_expr&r){
  }
  void Do(t_simple_stat_lex::t_string_expr&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_frac&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_sign&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_exp&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_num&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_zero&r){
  }
  void Do(t_simple_stat_lex::t_real_expr::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_real_expr&r){
  }
  void Do(t_simple_stat_lex::t_var_expr::t_elem&r){
  }
  void Do(t_simple_stat_lex::t_var_expr::t_item&r){
  }
  void Do(t_simple_stat_lex::t_var_expr::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_var_expr&r){
  }
  void Do(t_simple_stat_lex::t_block_expr&r){
  }
  void Do(t_simple_stat_lex::t_call_param&r){
  }
  void Do(t_simple_stat_lex::t_call_params&r){
  }
  void Do(t_simple_stat_lex::t_call_expr::t_dot&r){
  }
  void Do(t_simple_stat_lex::t_call_expr::t_colon&r){
  }
  void Do(t_simple_stat_lex::t_call_expr&r){
  }
  void Do(t_simple_stat_lex::t_param&r){
  }
  void Do(t_simple_stat_lex::t_params&r){
  }
  void Do(t_simple_stat_lex::t_set_oper&r){
  }
  void Do(t_simple_stat_lex::t_set_oper_stat&r){
  }
  void Do(t_simple_stat_lex::t_func_stat::t_impl&r){
  }
  void Do(t_simple_stat_lex::t_func_stat&r){
  }
  void Do(t_simple_stat_lex::t_oper_stat&r){
  }
  void Do(t_simple_stat_lex::t_ret_stat&r){
  }
  void Do(t_simple_stat_lex::t_null_stat&r){
  }
  void Do(t_simple_stat_lex::t_postfix_oper&r){
  }
  void Do(t_simple_stat_lex::t_postfix_oper_stat&r){
  }
  void Do(t_simple_stat_lex::t_break_stat&r){
  }
  void Do(t_simple_stat_lex::t_continue_stat&r){
  }
  void Do(t_simple_stat_lex::t_for_stat::t_set&r){
  }
  void Do(t_simple_stat_lex::t_for_stat::t_postfix&r){
  }
  void Do(t_simple_stat_lex::t_for_stat::t_next&r){
  }
  void Do(t_simple_stat_lex::t_for_stat&r){
  }
  void Do(t_simple_stat_lex::t_if_stat::t_else&r){
  }
  void Do(t_simple_stat_lex::t_if_stat&r){
  }
  void Do(t_simple_stat_lex::t_struct::t_field&r){
  }
  void Do(t_simple_stat_lex::t_struct::t_method&r){
  }
  void Do(t_simple_stat_lex::t_struct&r){
  }
  void Do(t_simple_stat_lex::t_sep_struct&r){
  }
  void Do(t_simple_stat_lex::t_struct_stat&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_param::t_type&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_param&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_params&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_func_body&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_oper_body&r){
  }
  void Do(t_simple_stat_lex::t_template_stat::t_struct_body&r){
  }
  void Do(t_simple_stat_lex::t_template_stat&r){
  }
  void Do(t_simple_stat_lex::t_emit_stat&r){
  }
  void Do(t_simple_stat_lex&r){
  }
};