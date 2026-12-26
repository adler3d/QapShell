// 761.550710 ms
struct t_asmcpplike2016:public t_node_base{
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
    typedef t_asmcpplike2016::i_str_item i_str_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_str_item)OWNER(t_asmcpplike2016)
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
    typedef t_asmcpplike2016::i_char_item i_char_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_char_item)OWNER(t_asmcpplike2016)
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
    typedef t_asmcpplike2016::i_sep i_sep;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_sep)OWNER(t_asmcpplike2016)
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
  //===>>===i_param_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_char_param)\
    ADD(t_str_param)\
    ADD(t_num_param)\
    ADD(t_ptr_reg_soft_param)\
    ADD(t_ptr_reg_raw_param)\
    ADD(t_reg_param)\
    ADD(t_ptr_raw_param)\
    ADD(t_mem_param)\
    ADD(t_raw_param)\
    ADD(t_ptr_reg_offset_param)\
    ADD(t_ptr_reg_param)\
    ADD(t_ptr_num_param)\
    ADD(t_fptr_reg_soft_param)\
    ADD(t_freg_param)\
    ADD(t_fptr_raw_param)\
    ADD(t_fmem_param)\
    ADD(t_fraw_param)\
    ADD(t_fptr_reg_param)\
    ADD(t_fptr_num_param)\
    ADD(t_name_param)\
  ADDEND()
  class i_param;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_param_visitor{
  public:
    typedef t_asmcpplike2016::i_param i_param;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
    static TYPE*UberCast(i_param*p){
      if(!p)return nullptr;Is<TYPE,i_param_visitor> IS;p->Use(IS);return IS.ptr;
    }
    #else
    template<class TYPE>
    static TYPE*UberCast(i_param*p){return dynamic_cast<TYPE*>(p);}
    #endif
  };
  //struct t_visitor:public i_param_visitor{
  //  void Do(t_char_param&r){}
  //  void Do(t_str_param&r){}
  //  void Do(t_num_param&r){}
  //  void Do(t_ptr_reg_soft_param&r){}
  //  void Do(t_ptr_reg_raw_param&r){}
  //  void Do(t_reg_param&r){}
  //  void Do(t_ptr_raw_param&r){}
  //  void Do(t_mem_param&r){}
  //  void Do(t_raw_param&r){}
  //  void Do(t_ptr_reg_offset_param&r){}
  //  void Do(t_ptr_reg_param&r){}
  //  void Do(t_ptr_num_param&r){}
  //  void Do(t_fptr_reg_soft_param&r){}
  //  void Do(t_freg_param&r){}
  //  void Do(t_fptr_raw_param&r){}
  //  void Do(t_fmem_param&r){}
  //  void Do(t_fraw_param&r){}
  //  void Do(t_fptr_reg_param&r){}
  //  void Do(t_fptr_num_param&r){}
  //  void Do(t_name_param&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_param_visitor
  struct i_param:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_param
  public:
    typedef i_param_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(*this);*/}
    virtual ~i_param()=default;
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      void load();/*
      {
        F(t_char_param);
        F(t_str_param);
        F(t_num_param);
        F(t_ptr_reg_soft_param);
        F(t_ptr_reg_raw_param);
        F(t_reg_param);
        F(t_ptr_raw_param);
        F(t_mem_param);
        F(t_raw_param);
        F(t_ptr_reg_offset_param);
        F(t_ptr_reg_param);
        F(t_ptr_num_param);
        F(t_fptr_reg_soft_param);
        F(t_freg_param);
        F(t_fptr_raw_param);
        F(t_fmem_param);
        F(t_fraw_param);
        F(t_fptr_reg_param);
        F(t_fptr_num_param);
        F(t_name_param);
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
    ADD(t_cmd_stat)\
    ADD(t_block_stat)\
    ADD(t_sep_stat)\
  ADDEND()
  class i_stat;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_stat_visitor{
  public:
    typedef t_asmcpplike2016::i_stat i_stat;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
  //  void Do(t_cmd_stat&r){}
  //  void Do(t_block_stat&r){}
  //  void Do(t_sep_stat&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_stat_visitor
  struct i_stat:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_stat)OWNER(t_asmcpplike2016)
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
        F(t_cmd_stat);
        F(t_block_stat);
        F(t_sep_stat);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }*/
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  //===>>===i_item_visitor
  #define DEF_PRO_BLANK()
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
    ADD(t_proc_item)\
    ADD(t_sep_item)\
    ADD(t_struct_item)\
  ADDEND()
  class i_item;
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  class i_item_visitor{
  public:
    typedef t_asmcpplike2016::i_item i_item;
  public:
    #define ADD(TYPE)virtual void Do(TYPE&r)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_asmcpplike2016::U U;//typedef t_asmcpplike2016::U U;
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
  //  void Do(t_proc_item&r){}
  //  void Do(t_sep_item&r){}
  //  void Do(t_struct_item&r){}
  //};
  #undef LIST
  #undef DEF_PRO_BLANK
  //===<<===i_item_visitor
  struct i_item:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_item)OWNER(t_asmcpplike2016)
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
        F(t_proc_item);
        F(t_sep_item);
        F(t_struct_item);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_raw)PARENT(i_str_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_str_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("\"\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B!#[]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_item_hex:public i_str_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_hex)PARENT(i_str_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_str_item_hex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_num)PARENT(i_str_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_str_item_num",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item_fix)PARENT(i_str_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_str_item_fix",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_str_item::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_item)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_str_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_char_item_raw:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_raw)PARENT(i_char_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_char_item_raw",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(dip_inv("'\\\n"));
      ok=dev.go_any(body,g_static_var_0);$(ok,",gen_dips(\"\\x00\\t\\x0B&([]\\xFF\")");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_item_hex:public i_char_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_hex)PARENT(i_char_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_char_item_hex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_num)PARENT(i_char_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_char_item_num",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item_fix)PARENT(i_char_item)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_char_item_fix",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_char_item::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_item)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_item
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_char_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl>(value);$(ok,"t_impl,\"'\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sep_seq:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_seq)PARENT(i_sep)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_sep_seq",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr(" \t\r\n");
      ok=dev.go_any(body,g_static_var_0);$(ok,",\" \\t\\r\\n\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_c_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_c_comment)PARENT(i_sep)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_c_comment",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("/*");$(ok,",\"/\"");
      if(!ok)return ok;
      ok=dev.go_end(body,"*/");$(ok,",\"*\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_cpp_comment:public i_sep{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_cpp_comment)PARENT(i_sep)OWNER(t_asmcpplike2016)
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
      t_fallback $(dev,"t_asmcpplike2016::t_cpp_comment",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_sep::t_impl",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_sep",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_name::t_keyword",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_name::t_impl",nullptr,this,__LINE__);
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
        t_fallback $(dev,"t_asmcpplike2016::t_name::t_impl_ex",nullptr,this,__LINE__);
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
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_name)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_name
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_name
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_name",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_impl_ex>(value);$(ok,"t_impl_ex,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  struct t_sign:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sign)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(char,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sign
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sign
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_sign",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=CharMask::fromStr("+-");
      ok=dev.go_any_char(value,g_static_var_0);$(ok,",\"+-\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_offset_impl:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_offset_impl)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,sign,DEF,$,$)\
  ADDVAR(string,num,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_offset_impl
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_offset_impl
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_offset_impl",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_sign>(sign);$(ok,"t_sign,\"+-\"");
      if(!ok)return ok;
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
      ok=dev.go_any(num,g_static_var_1);$(ok,",\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_num_impl:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_num_impl)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,sign,DEF,$,$)\
  ADDVAR(string,num,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_num_impl
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_num_impl
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_num_impl",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      {bool ok=dev.go_str<t_sign>(sign);$(ok,"t_sign,\"+-\"");}
      static const auto g_static_var_1=CharMask::fromStr(gen_dips("09"));
      ok=dev.go_any(num,g_static_var_1);$(ok,",\"0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_num:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_num)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_num
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_num
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_num",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_num_impl>(value);$(ok,"t_num_impl,\"+-0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_char_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_char_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_char_item,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_char_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_char_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_char_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(value);$(ok,"t_char_item,\"'\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_str_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_str_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_str_item,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_str_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_str_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_str_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(value);$(ok,"t_str_item,\"\\\"\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_num_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_num_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_num,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_num_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_num_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_num_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(value);$(ok,"t_num,\"+-0123456789\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_arg:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_arg)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_arg
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_arg
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_arg",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      static const auto g_static_var_0=QapStrFinder::fromArr(split("dest,src,a,b",","));
      ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",\"dsab\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_reg_soft_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_reg_soft_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_reg_soft_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_reg_soft_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_reg_soft_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("ptr(");$(ok,",\"p\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_reg_raw_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_reg_raw_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,reg,DEF,$,$)\
  ADDVAR(string,raw,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_reg_raw_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_reg_raw_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_reg_raw_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("ptr[reg[");$(ok,",\"p\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(reg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]+raw[");$(ok,",\"]\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(raw);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_reg_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_reg_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_reg_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_reg_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_reg_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("reg[");$(ok,",\"r\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_raw_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_raw_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_raw_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_raw_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_raw_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("reg[raw[");$(ok,",\"r\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_mem_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_mem_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_mem_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_mem_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_mem_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("mem[");$(ok,",\"m\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_raw_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_raw_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_raw_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_raw_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_raw_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("raw[");$(ok,",\"r\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_reg_offset_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_reg_offset_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,reg,DEF,$,$)\
  ADDVAR(string,offset,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_reg_offset_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_reg_offset_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_reg_offset_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("ptr[");$(ok,",\"p\"");
      if(!ok)return ok;
      ok=dev.go_str<t_name>(reg);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_str<t_offset_impl>(offset);$(ok,"t_offset_impl,\"+-\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_reg_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_reg_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,reg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_reg_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_reg_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_reg_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("ptr[");$(ok,",\"p\"");
      if(!ok)return ok;
      ok=dev.go_str<t_name>(reg);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_ptr_num_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ptr_num_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,num,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_ptr_num_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_ptr_num_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_ptr_num_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("ptr[");$(ok,",\"p\"");
      if(!ok)return ok;
      ok=dev.go_str<t_num>(num);$(ok,"t_num,\"+-0123456789\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_fptr_reg_soft_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fptr_reg_soft_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fptr_reg_soft_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fptr_reg_soft_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fptr_reg_soft_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("fptr(");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const(")");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  /*
  t_fptr_reg_raw_param:i_param{
    "fptr[reg["
    string reg=str<t_arg>();
    "]+raw["
    string raw=str<t_arg>();
    "]]"
  }*/
  struct t_freg_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_freg_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_freg_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_freg_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_freg_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("freg[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_fptr_raw_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fptr_raw_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fptr_raw_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fptr_raw_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fptr_raw_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("freg[raw[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_fmem_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fmem_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fmem_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fmem_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fmem_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("fmem[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_fraw_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fraw_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,arg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fraw_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fraw_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fraw_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("fraw[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_arg>(arg);$(ok,"t_arg,\"abds\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  /*
  t_fptr_reg_offset_param:i_param{
    "fptr["
    string reg=str<t_name>();
    string offset=str<t_offset_impl>();
    "]"
  }*/
  struct t_fptr_reg_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fptr_reg_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,reg,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fptr_reg_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fptr_reg_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fptr_reg_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("fptr[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_name>(reg);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_fptr_num_param:public i_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_fptr_num_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,num,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_fptr_num_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_fptr_num_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_fptr_num_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("fptr[");$(ok,",\"f\"");
      if(!ok)return ok;
      ok=dev.go_str<t_num>(num);$(ok,"t_num,\"+-0123456789\"");
      if(!ok)return ok;
      ok=dev.go_const("]");$(ok,",\"]\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_name_param:public i_param{
    struct t_ext:public t_node_base{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_ext)OWNER(t_name_param)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,field,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_ext
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_ext
    public:
      bool go(i_dev&dev){
        t_fallback $(dev,"t_asmcpplike2016::t_name_param::t_ext",nullptr,this,__LINE__);
        auto&ok=$.ok;if(!ok)return ok;
        ok=dev.go_const("[\"");$(ok,",\"[\"");
        if(!ok)return ok;
        ok=dev.go_str<t_name>(field);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
        if(!ok)return ok;
        ok=dev.go_const("\"]");$(ok,",\"\\\"\"");
        if(!ok)return ok;
        return ok;
      }
    };
  #define DEF_PRO_NESTED(F)\
    /*<DEF_PRO_NESTED>*/\
    F(t_ext)\
    /*</DEF_PRO_NESTED>*/
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_name_param)PARENT(i_param)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_name,name,DEF,$,$)\
  ADDVAR(vector<t_ext>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_name_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_name_param
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_name_param",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<t_ext>,\"[\"");}
      return ok;
    }
  public:
  };
  struct t_cmd_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_cmd_stat)PARENT(i_stat)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,cmd,DEF,$,$)\
  ADDVAR(vector<TAutoPtr<i_param>>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_cmd_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_cmd_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_cmd_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_name>(cmd);$(ok,"t_name,gen_dips(\"@Zaz\")+\"$_\"");
      if(!ok)return ok;
      ok=dev.go_const("(");$(ok,",\"(\"");
      if(!ok)return ok;
      {bool ok=dev.go_vec(arr,",");$(ok,"vector<TAutoPtr<i_param>>,gen_dips(\"09@Zaz\")+\"\\\"$'+-_\"");}
      ok=dev.go_const(");");$(ok,",\")\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_block_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_block_stat)PARENT(i_stat)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(vector<TAutoPtr<i_stat>>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_block_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_block_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_block_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("{");$(ok,",\"{\"");
      if(!ok)return ok;
      {bool ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_stat>>,gen_dips(\"\\t\\n@Za{\")+\"\\r $/_\"");}
      ok=dev.go_const("}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_sep_stat:public i_stat{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_stat)PARENT(i_stat)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep_stat
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep_stat
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_sep_stat",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_sep>(value);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_proc_item:public i_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_proc_item)PARENT(i_item)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_str_item,name,DEF,$,$)\
  ADDVAR(string,sep,DEF,$,$)\
  ADDVAR(vector<TAutoPtr<i_stat>>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_proc_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_proc_item
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_proc_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("{proc(");$(ok,",\"{\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_str_item,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const("){");$(ok,",\")\"");
      if(!ok)return ok;
      {bool ok=dev.go_str<t_sep>(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_stat>>,gen_dips(\"\\t\\n@Za{\")+\"\\r $/_\"");
      if(!ok)return ok;
      ok=dev.go_const("}}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_field:public t_node_base{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_field)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_str_item,type,DEF,$,$)\
  ADDVAR(t_str_item,name,DEF,$,$)\
  ADDVAR(string,sep,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_field
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_field
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_field",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("FIELD(");$(ok,",\"F\"");
      if(!ok)return ok;
      ok=dev.go_auto(type);$(ok,"t_str_item,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const(",");$(ok,",\",\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_str_item,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const(");");$(ok,",\")\"");
      if(!ok)return ok;
      {bool ok=dev.go_str<t_sep>(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      return ok;
    }
  };
  struct t_sep_item:public i_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_item)PARENT(i_item)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,value,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_sep_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_sep_item
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_sep_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_str<t_sep>(value);$(ok,"t_sep,\"\\t\\n\\r /\"");
      if(!ok)return ok;
      return ok;
    }
  };
  struct t_struct_item:public i_item{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_struct_item)PARENT(i_item)OWNER(t_asmcpplike2016)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_str_item,name,DEF,$,$)\
  ADDVAR(string,sep,DEF,$,$)\
  ADDVAR(vector<t_field>,arr,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_struct_item
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_struct_item
  public:
    void Use(i_visitor&A){A.Do(*this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback $(dev,"t_asmcpplike2016::t_struct_item",nullptr,this,__LINE__);
      auto&ok=$.ok;if(!ok)return ok;
      ok=dev.go_const("{STRUCT(");$(ok,",\"{\"");
      if(!ok)return ok;
      ok=dev.go_auto(name);$(ok,"t_str_item,\"\\\"\"");
      if(!ok)return ok;
      ok=dev.go_const("){");$(ok,",\")\"");
      if(!ok)return ok;
      {bool ok=dev.go_str<t_sep>(sep);$(ok,"t_sep,\"\\t\\n\\r /\"");}
      ok=dev.go_auto(arr);$(ok,"vector<t_field>,\"F\"");
      if(!ok)return ok;
      ok=dev.go_const("}}");$(ok,",\"}\"");
      if(!ok)return ok;
      return ok;
    }
  };
#define DEF_PRO_NESTED(F)\
  /*<DEF_PRO_NESTED>*/\
  F(t_str_item_raw        )\
  F(t_str_item_hex        )\
  F(t_str_item_num        )\
  F(t_str_item_fix        )\
  F(t_str_item            )\
  F(t_char_item_raw       )\
  F(t_char_item_hex       )\
  F(t_char_item_num       )\
  F(t_char_item_fix       )\
  F(t_char_item           )\
  F(t_sep_seq             )\
  F(t_c_comment           )\
  F(t_cpp_comment         )\
  F(t_sep                 )\
  F(t_name                )\
  F(t_sign                )\
  F(t_offset_impl         )\
  F(t_num_impl            )\
  F(t_num                 )\
  F(t_char_param          )\
  F(t_str_param           )\
  F(t_num_param           )\
  F(t_arg                 )\
  F(t_ptr_reg_soft_param  )\
  F(t_ptr_reg_raw_param   )\
  F(t_reg_param           )\
  F(t_ptr_raw_param       )\
  F(t_mem_param           )\
  F(t_raw_param           )\
  F(t_ptr_reg_offset_param)\
  F(t_ptr_reg_param       )\
  F(t_ptr_num_param       )\
  F(t_fptr_reg_soft_param )\
  F(t_freg_param          )\
  F(t_fptr_raw_param      )\
  F(t_fmem_param          )\
  F(t_fraw_param          )\
  F(t_fptr_reg_param      )\
  F(t_fptr_num_param      )\
  F(t_name_param          )\
  F(t_cmd_stat            )\
  F(t_block_stat          )\
  F(t_sep_stat            )\
  F(t_proc_item           )\
  F(t_field               )\
  F(t_sep_item            )\
  F(t_struct_item         )\
  /*</DEF_PRO_NESTED>*/
#define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_asmcpplike2016)
#define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
ADDBEG()\
ADDVAR(vector<TAutoPtr<i_item>>,arr,DEF,$,$)\
ADDEND()
//=====+>>>>>t_asmcpplike2016
#include "QapGenStructNoTemplate.inl"
//<<<<<+=====t_asmcpplike2016
public:
  bool go(i_dev&dev){
    t_fallback $(dev,"t_asmcpplike2016",nullptr,this,__LINE__);
    auto&ok=$.ok;if(!ok)return ok;
    ok=dev.go_const("{");$(ok,",\"{\"");
    if(!ok)return ok;
    ok=dev.go_auto(arr);$(ok,"vector<TAutoPtr<i_item>>,\"\\t\\n\\r /{\"");
    if(!ok)return ok;
    ok=dev.go_const("}");$(ok,",\"}\"");
    if(!ok)return ok;
    return ok;
  }
public:
};
void t_asmcpplike2016::i_str_item::t_poly_impl::load()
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
void t_asmcpplike2016::i_char_item::t_poly_impl::load()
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
void t_asmcpplike2016::i_sep::t_poly_impl::load()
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
void t_asmcpplike2016::i_param::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,20> lex={
    F(t_char_param,"'"),
    F(t_str_param,"\""),
    F(t_num_param,"+-0123456789"),
    F(t_ptr_reg_soft_param,"p"),
    F(t_ptr_reg_raw_param,"p"),
    F(t_reg_param,"r"),
    F(t_ptr_raw_param,"r"),
    F(t_mem_param,"m"),
    F(t_raw_param,"r"),
    F(t_ptr_reg_offset_param,"p"),
    F(t_ptr_reg_param,"p"),
    F(t_ptr_num_param,"p"),
    F(t_fptr_reg_soft_param,"f"),
    F(t_freg_param,"f"),
    F(t_fptr_raw_param,"f"),
    F(t_fmem_param,"f"),
    F(t_fraw_param,"f"),
    F(t_fptr_reg_param,"f"),
    F(t_fptr_num_param,"f"),
    F(t_name_param,gen_dips("@Zaz")+"$_")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_asmcpplike2016::i_stat::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,3> lex={
    F(t_cmd_stat,gen_dips("@Zaz")+"$_"),
    F(t_block_stat,"{"),
    F(t_sep_stat,"\t\n\r /")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
void t_asmcpplike2016::i_item::t_poly_impl::load()
{
  #define F(TYPE,MASK)t_lex{#TYPE,[](t_poly_impl*self){self->go_for<TYPE>();},CharMask::fromStr(MASK,true)}
  static std::array<t_lex,3> lex={
    F(t_proc_item,"{"),
    F(t_sep_item,"\t\n\r /"),
    F(t_struct_item,"{")
  };
  #undef F
  #include "poly_fast_impl.inl"
  main(&lex);
  return;
}
/*
//list of types:
F(t_asmcpplike2016)
//app:
adler3d.github.io/test2013/
//code:
return decodeURIComponent(POST['data'].split("\n").join(""));
//data:
t%5fasmcpplike2016%7b%0a%20%20typedef%20array%3cchar%2c2%3e%20ARRAY2char%3b%0a%2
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
20%20t%5fsign%7b%0a%20%20%20%20char%20value%3dany%5fchar%28%22%2b%2d%22%29%3b%0a
%20%20%7d%0a%20%20t%5foffset%5fimpl%7b%0a%20%20%20%20string%20sign%3dstr%3ct%5fs
ign%3e%28%29%3b%0a%20%20%20%20string%20num%3dany%28gen%5fdips%28%2209%22%29%29%3
b%0a%20%20%7d%0a%20%20t%5fnum%5fimpl%7b%0a%20%20%20%20string%20sign%3dstr%3ct%5f
sign%3e%28%29%3f%3b%0a%20%20%20%20string%20num%3dany%28gen%5fdips%28%2209%22%29%
29%3b%0a%20%20%7d%0a%20%20t%5fnum%7b%0a%20%20%20%20string%20value%3dstr%3ct%5fnu
m%5fimpl%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fchar%5fparam%3ai%5fparam%7b%0a%20%2
0%20%20t%5fchar%5fitem%20value%3b%0a%20%20%7d%0a%20%20t%5fstr%5fparam%3ai%5fpara
m%7b%0a%20%20%20%20t%5fstr%5fitem%20value%3b%0a%20%20%7d%0a%20%20t%5fnum%5fparam
%3ai%5fparam%7b%0a%20%20%20%20t%5fnum%20value%3b%0a%20%20%7d%0a%20%20t%5farg%7b%
0a%20%20%20%20string%20value%3dany%5fstr%5ffrom%5fvec%28split%28%22dest%2csrc%2c
a%2cb%22%2c%22%2c%22%29%29%3b%0a%20%20%7d%0a%20%20t%5fptr%5freg%5fsoft%5fparam%3
ai%5fparam%7b%0a%20%20%20%20%22ptr%28%22%0a%20%20%20%20string%20arg%3dstr%3ct%5f
arg%3e%28%29%3b%0a%20%20%20%20%22%29%22%0a%20%20%7d%0a%20%20t%5fptr%5freg%5fraw%
5fparam%3ai%5fparam%7b%0a%20%20%20%20%22ptr%5breg%5b%22%0a%20%20%20%20string%20r
eg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%2braw%5b%22%0a%20%20%20%20st
ring%20raw%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%5d%22%0a%20%20%7d%0a
%20%20t%5freg%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22reg%5b%22%0a%20%20%20%20st
ring%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d%0a%20
%20t%5fptr%5fraw%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22reg%5braw%5b%22%0a%20%2
0%20%20string%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%5d%22%0a%20
%20%7d%0a%20%20t%5fmem%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22mem%5b%22%0a%20%2
0%20%20string%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20
%7d%0a%20%20t%5fraw%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22raw%5b%22%0a%20%20%2
0%20string%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d
%0a%20%20t%5fptr%5freg%5foffset%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22ptr%5b%2
2%0a%20%20%20%20string%20reg%3dstr%3ct%5fname%3e%28%29%3b%0a%20%20%20%20string%2
0offset%3dstr%3ct%5foffset%5fimpl%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7
d%0a%20%20t%5fptr%5freg%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22ptr%5b%22%0a%20%
20%20%20string%20reg%3dstr%3ct%5fname%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%
20%7d%0a%20%20t%5fptr%5fnum%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22ptr%5b%22%0a
%20%20%20%20string%20num%3dstr%3ct%5fnum%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%
20%20%7d%0a%20%20t%5ffptr%5freg%5fsoft%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22f
ptr%28%22%0a%20%20%20%20string%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%
22%29%22%0a%20%20%7d%2f%2a%0a%20%20t%5ffptr%5freg%5fraw%5fparam%3ai%5fparam%7b%0
a%20%20%20%20%22fptr%5breg%5b%22%0a%20%20%20%20string%20reg%3dstr%3ct%5farg%3e%2
8%29%3b%0a%20%20%20%20%22%5d%2braw%5b%22%0a%20%20%20%20string%20raw%3dstr%3ct%5f
arg%3e%28%29%3b%0a%20%20%20%20%22%5d%5d%22%0a%20%20%7d%2a%2f%0a%20%20t%5ffreg%5f
param%3ai%5fparam%7b%0a%20%20%20%20%22freg%5b%22%0a%20%20%20%20string%20arg%3dst
r%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d%0a%20%20t%5ffptr%5fr
aw%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22freg%5braw%5b%22%0a%20%20%20%20string
%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%5d%22%0a%20%20%7d%0a%20%
20t%5ffmem%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22fmem%5b%22%0a%20%20%20%20stri
ng%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d%0a%20%2
0t%5ffraw%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22fraw%5b%22%0a%20%20%20%20strin
g%20arg%3dstr%3ct%5farg%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d%2f%2a%0a
%20%20t%5ffptr%5freg%5foffset%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22fptr%5b%22
%0a%20%20%20%20string%20reg%3dstr%3ct%5fname%3e%28%29%3b%0a%20%20%20%20string%20
offset%3dstr%3ct%5foffset%5fimpl%3e%28%29%3b%0a%20%20%20%20%22%5d%22%0a%20%20%7d
%2a%2f%0a%20%20t%5ffptr%5freg%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22fptr%5b%22
%0a%20%20%20%20string%20reg%3dstr%3ct%5fname%3e%28%29%3b%0a%20%20%20%20%22%5d%22
%0a%20%20%7d%0a%20%20t%5ffptr%5fnum%5fparam%3ai%5fparam%7b%0a%20%20%20%20%22fptr
%5b%22%0a%20%20%20%20string%20num%3dstr%3ct%5fnum%3e%28%29%3b%0a%20%20%20%20%22%
5d%22%0a%20%20%7d%0a%20%20t%5fname%5fparam%3ai%5fparam%7b%0a%20%20%20%20t%5fext%
7b%0a%20%20%20%20%20%20%22%5b%5c%22%22%0a%20%20%20%20%20%20string%20field%3dstr%
3ct%5fname%3e%28%29%3b%0a%20%20%20%20%20%20%22%5c%22%5d%22%0a%20%20%20%20%7d%0a%
20%20%20%20t%5fname%20name%3b%0a%20%20%20%20vector%3ct%5fext%3e%20arr%3f%3b%0a%2
0%20%7d%0a%20%20t%5fcmd%5fstat%3ai%5fstat%7b%0a%20%20%20%20string%20cmd%3dstr%3c
t%5fname%3e%28%29%3b%0a%20%20%20%20%22%28%22%0a%20%20%20%20vector%3cTAutoPtr%3ci
%5fparam%3e%3e%20arr%3dvec%28%22%2c%22%29%3f%3b%0a%20%20%20%20%22%29%3b%22%0a%20
%20%7d%0a%20%20t%5fblock%5fstat%3ai%5fstat%7b%0a%20%20%20%20%22%7b%22%0a%20%20%2
0%20vector%3cTAutoPtr%3ci%5fstat%3e%3e%20arr%3f%3b%0a%20%20%20%20%22%7d%22%0a%20
%20%7d%0a%20%20t%5fsep%5fstat%3ai%5fstat%7b%0a%20%20%20%20string%20value%3dstr%3
ct%5fsep%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fproc%5fitem%3ai%5fitem%7b%0a%20%20%
20%20%22%7bproc%28%22%0a%20%20%20%20t%5fstr%5fitem%20name%3b%0a%20%20%20%20%22%2
9%7b%22%0a%20%20%20%20string%20sep%3dstr%3ct%5fsep%3e%28%29%3f%3b%0a%20%20%20%20
vector%3cTAutoPtr%3ci%5fstat%3e%3e%20arr%3b%0a%20%20%20%20%22%7d%7d%22%0a%20%20%
7d%0a%20%20t%5ffield%7b%0a%20%20%20%20%22FIELD%28%22%0a%20%20%20%20t%5fstr%5fite
m%20type%3b%0a%20%20%20%20%22%2c%22%0a%20%20%20%20t%5fstr%5fitem%20name%3b%0a%20
%20%20%20%22%29%3b%22%0a%20%20%20%20string%20sep%3dstr%3ct%5fsep%3e%28%29%3f%3b%
0a%20%20%7d%0a%20%20t%5fsep%5fitem%3ai%5fitem%7b%0a%20%20%20%20string%20value%3d
str%3ct%5fsep%3e%28%29%3b%0a%20%20%7d%0a%20%20t%5fstruct%5fitem%3ai%5fitem%7b%0a
%20%20%20%20%22%7bSTRUCT%28%22%0a%20%20%20%20t%5fstr%5fitem%20name%3b%0a%20%20%2
0%20%22%29%7b%22%0a%20%20%20%20string%20sep%3dstr%3ct%5fsep%3e%28%29%3f%3b%0a%20
%20%20%20vector%3ct%5ffield%3e%20arr%3b%0a%20%20%20%20%22%7d%7d%22%0a%20%20%7d%0
a%20%20%22%7b%22%0a%20%20vector%3cTAutoPtr%3ci%5fitem%3e%3e%20arr%3b%0a%20%20%22
%7d%22%0a%7d
*/
struct t_ast2json_conv:  t_asmcpplike2016::i_str_item::i_visitor,
  t_asmcpplike2016::i_char_item::i_visitor,
  t_asmcpplike2016::i_sep::i_visitor,
  t_asmcpplike2016::i_param::i_visitor,
  t_asmcpplike2016::i_stat::i_visitor,
  t_asmcpplike2016::i_item::i_visitor{
/*  F(t_asmcpplike2016::t_str_item_raw)
  F(t_asmcpplike2016::t_str_item_hex)
  F(t_asmcpplike2016::t_str_item_num)
  F(t_asmcpplike2016::t_str_item_fix)
  F(t_asmcpplike2016::t_str_item::t_impl)
  F(t_asmcpplike2016::t_str_item)
  F(t_asmcpplike2016::t_char_item_raw)
  F(t_asmcpplike2016::t_char_item_hex)
  F(t_asmcpplike2016::t_char_item_num)
  F(t_asmcpplike2016::t_char_item_fix)
  F(t_asmcpplike2016::t_char_item::t_impl)
  F(t_asmcpplike2016::t_char_item)
  F(t_asmcpplike2016::t_sep_seq)
  F(t_asmcpplike2016::t_c_comment)
  F(t_asmcpplike2016::t_cpp_comment)
  F(t_asmcpplike2016::t_sep::t_impl)
  F(t_asmcpplike2016::t_sep)
  F(t_asmcpplike2016::t_name::t_keyword)
  F(t_asmcpplike2016::t_name::t_impl)
  F(t_asmcpplike2016::t_name::t_impl_ex)
  F(t_asmcpplike2016::t_name)
  F(t_asmcpplike2016::t_sign)
  F(t_asmcpplike2016::t_offset_impl)
  F(t_asmcpplike2016::t_num_impl)
  F(t_asmcpplike2016::t_num)
  F(t_asmcpplike2016::t_char_param)
  F(t_asmcpplike2016::t_str_param)
  F(t_asmcpplike2016::t_num_param)
  F(t_asmcpplike2016::t_arg)
  F(t_asmcpplike2016::t_ptr_reg_soft_param)
  F(t_asmcpplike2016::t_ptr_reg_raw_param)
  F(t_asmcpplike2016::t_reg_param)
  F(t_asmcpplike2016::t_ptr_raw_param)
  F(t_asmcpplike2016::t_mem_param)
  F(t_asmcpplike2016::t_raw_param)
  F(t_asmcpplike2016::t_ptr_reg_offset_param)
  F(t_asmcpplike2016::t_ptr_reg_param)
  F(t_asmcpplike2016::t_ptr_num_param)
  F(t_asmcpplike2016::t_fptr_reg_soft_param)
  F(t_asmcpplike2016::t_freg_param)
  F(t_asmcpplike2016::t_fptr_raw_param)
  F(t_asmcpplike2016::t_fmem_param)
  F(t_asmcpplike2016::t_fraw_param)
  F(t_asmcpplike2016::t_fptr_reg_param)
  F(t_asmcpplike2016::t_fptr_num_param)
  F(t_asmcpplike2016::t_name_param::t_ext)
  F(t_asmcpplike2016::t_name_param)
  F(t_asmcpplike2016::t_cmd_stat)
  F(t_asmcpplike2016::t_block_stat)
  F(t_asmcpplike2016::t_sep_stat)
  F(t_asmcpplike2016::t_proc_item)
  F(t_asmcpplike2016::t_field)
  F(t_asmcpplike2016::t_sep_item)
  F(t_asmcpplike2016::t_struct_item)
  F(t_asmcpplike2016)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_asmcpplike2016::t_str_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_item::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item_raw&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_raw");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item_hex&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_hex");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item_num&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_num");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item_fix&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_item_fix");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item::t_impl&r){
    out.begin_object();
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_item&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sep_seq&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_seq");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_c_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_c_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_cpp_comment&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_cpp_comment");poly=false;}
    out.key("body");
    Do(r.body);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sep::t_impl&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sep&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name::t_keyword&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name::t_impl&r){
    out.begin_object();
    out.key("A");
    Do(r.A);
    out.key("B");
    Do(r.B);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name::t_impl_ex&r){
    out.begin_object();
    out.key("impl");
    Do(r.impl);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sign&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_offset_impl&r){
    out.begin_object();
    out.key("sign");
    Do(r.sign);
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_num_impl&r){
    out.begin_object();
    out.key("sign");
    Do(r.sign);
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_num&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_char_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_char_param");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_str_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_str_param");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_num_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_num_param");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_arg&r){
    out.begin_object();
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_reg_soft_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_reg_soft_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_reg_raw_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_reg_raw_param");poly=false;}
    out.key("reg");
    Do(r.reg);
    out.key("raw");
    Do(r.raw);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_reg_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_reg_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_raw_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_raw_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_mem_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_mem_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_raw_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_raw_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_reg_offset_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_reg_offset_param");poly=false;}
    out.key("reg");
    Do(r.reg);
    out.key("offset");
    Do(r.offset);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_reg_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_reg_param");poly=false;}
    out.key("reg");
    Do(r.reg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_ptr_num_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_ptr_num_param");poly=false;}
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fptr_reg_soft_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fptr_reg_soft_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_freg_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_freg_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fptr_raw_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fptr_raw_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fmem_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fmem_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fraw_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fraw_param");poly=false;}
    out.key("arg");
    Do(r.arg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fptr_reg_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fptr_reg_param");poly=false;}
    out.key("reg");
    Do(r.reg);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_fptr_num_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_fptr_num_param");poly=false;}
    out.key("num");
    Do(r.num);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name_param::t_ext&r){
    out.begin_object();
    out.key("field");
    Do(r.field);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_name_param&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_name_param");poly=false;}
    out.key("name");
    Do(r.name);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_cmd_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_cmd_stat");poly=false;}
    out.key("cmd");
    Do(r.cmd);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_block_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_block_stat");poly=false;}
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sep_stat&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_stat");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_proc_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_proc_item");poly=false;}
    out.key("name");
    Do(r.name);
    out.key("sep");
    Do(r.sep);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_field&r){
    out.begin_object();
    out.key("type");
    Do(r.type);
    out.key("name");
    Do(r.name);
    out.key("sep");
    Do(r.sep);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_sep_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_sep_item");poly=false;}
    out.key("value");
    Do(r.value);
    out.end_object();
  }
  void Do(t_asmcpplike2016::t_struct_item&r){
    out.begin_object();
    if(poly){out.key("#");out.set_value("t_struct_item");poly=false;}
    out.key("name");
    Do(r.name);
    out.key("sep");
    Do(r.sep);
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
  void Do(t_asmcpplike2016&r){
    out.begin_object();
    out.key("arr");
    Do(r.arr);
    out.end_object();
  }
};
struct t_ast_vistor:  t_asmcpplike2016::i_str_item::i_visitor,
  t_asmcpplike2016::i_char_item::i_visitor,
  t_asmcpplike2016::i_sep::i_visitor,
  t_asmcpplike2016::i_param::i_visitor,
  t_asmcpplike2016::i_stat::i_visitor,
  t_asmcpplike2016::i_item::i_visitor{
/*  F(t_asmcpplike2016::t_str_item_raw)
  F(t_asmcpplike2016::t_str_item_hex)
  F(t_asmcpplike2016::t_str_item_num)
  F(t_asmcpplike2016::t_str_item_fix)
  F(t_asmcpplike2016::t_str_item::t_impl)
  F(t_asmcpplike2016::t_str_item)
  F(t_asmcpplike2016::t_char_item_raw)
  F(t_asmcpplike2016::t_char_item_hex)
  F(t_asmcpplike2016::t_char_item_num)
  F(t_asmcpplike2016::t_char_item_fix)
  F(t_asmcpplike2016::t_char_item::t_impl)
  F(t_asmcpplike2016::t_char_item)
  F(t_asmcpplike2016::t_sep_seq)
  F(t_asmcpplike2016::t_c_comment)
  F(t_asmcpplike2016::t_cpp_comment)
  F(t_asmcpplike2016::t_sep::t_impl)
  F(t_asmcpplike2016::t_sep)
  F(t_asmcpplike2016::t_name::t_keyword)
  F(t_asmcpplike2016::t_name::t_impl)
  F(t_asmcpplike2016::t_name::t_impl_ex)
  F(t_asmcpplike2016::t_name)
  F(t_asmcpplike2016::t_sign)
  F(t_asmcpplike2016::t_offset_impl)
  F(t_asmcpplike2016::t_num_impl)
  F(t_asmcpplike2016::t_num)
  F(t_asmcpplike2016::t_char_param)
  F(t_asmcpplike2016::t_str_param)
  F(t_asmcpplike2016::t_num_param)
  F(t_asmcpplike2016::t_arg)
  F(t_asmcpplike2016::t_ptr_reg_soft_param)
  F(t_asmcpplike2016::t_ptr_reg_raw_param)
  F(t_asmcpplike2016::t_reg_param)
  F(t_asmcpplike2016::t_ptr_raw_param)
  F(t_asmcpplike2016::t_mem_param)
  F(t_asmcpplike2016::t_raw_param)
  F(t_asmcpplike2016::t_ptr_reg_offset_param)
  F(t_asmcpplike2016::t_ptr_reg_param)
  F(t_asmcpplike2016::t_ptr_num_param)
  F(t_asmcpplike2016::t_fptr_reg_soft_param)
  F(t_asmcpplike2016::t_freg_param)
  F(t_asmcpplike2016::t_fptr_raw_param)
  F(t_asmcpplike2016::t_fmem_param)
  F(t_asmcpplike2016::t_fraw_param)
  F(t_asmcpplike2016::t_fptr_reg_param)
  F(t_asmcpplike2016::t_fptr_num_param)
  F(t_asmcpplike2016::t_name_param::t_ext)
  F(t_asmcpplike2016::t_name_param)
  F(t_asmcpplike2016::t_cmd_stat)
  F(t_asmcpplike2016::t_block_stat)
  F(t_asmcpplike2016::t_sep_stat)
  F(t_asmcpplike2016::t_proc_item)
  F(t_asmcpplike2016::t_field)
  F(t_asmcpplike2016::t_sep_item)
  F(t_asmcpplike2016::t_struct_item)
  F(t_asmcpplike2016)*/
public:DEF_PRO_VISITOR_IMPL();public:
  void Do(t_asmcpplike2016::t_str_item_raw&r){
  }
  void Do(t_asmcpplike2016::t_str_item_hex&r){
  }
  void Do(t_asmcpplike2016::t_str_item_num&r){
  }
  void Do(t_asmcpplike2016::t_str_item_fix&r){
  }
  void Do(t_asmcpplike2016::t_str_item::t_impl&r){
  }
  void Do(t_asmcpplike2016::t_str_item&r){
  }
  void Do(t_asmcpplike2016::t_char_item_raw&r){
  }
  void Do(t_asmcpplike2016::t_char_item_hex&r){
  }
  void Do(t_asmcpplike2016::t_char_item_num&r){
  }
  void Do(t_asmcpplike2016::t_char_item_fix&r){
  }
  void Do(t_asmcpplike2016::t_char_item::t_impl&r){
  }
  void Do(t_asmcpplike2016::t_char_item&r){
  }
  void Do(t_asmcpplike2016::t_sep_seq&r){
  }
  void Do(t_asmcpplike2016::t_c_comment&r){
  }
  void Do(t_asmcpplike2016::t_cpp_comment&r){
  }
  void Do(t_asmcpplike2016::t_sep::t_impl&r){
  }
  void Do(t_asmcpplike2016::t_sep&r){
  }
  void Do(t_asmcpplike2016::t_name::t_keyword&r){
  }
  void Do(t_asmcpplike2016::t_name::t_impl&r){
  }
  void Do(t_asmcpplike2016::t_name::t_impl_ex&r){
  }
  void Do(t_asmcpplike2016::t_name&r){
  }
  void Do(t_asmcpplike2016::t_sign&r){
  }
  void Do(t_asmcpplike2016::t_offset_impl&r){
  }
  void Do(t_asmcpplike2016::t_num_impl&r){
  }
  void Do(t_asmcpplike2016::t_num&r){
  }
  void Do(t_asmcpplike2016::t_char_param&r){
  }
  void Do(t_asmcpplike2016::t_str_param&r){
  }
  void Do(t_asmcpplike2016::t_num_param&r){
  }
  void Do(t_asmcpplike2016::t_arg&r){
  }
  void Do(t_asmcpplike2016::t_ptr_reg_soft_param&r){
  }
  void Do(t_asmcpplike2016::t_ptr_reg_raw_param&r){
  }
  void Do(t_asmcpplike2016::t_reg_param&r){
  }
  void Do(t_asmcpplike2016::t_ptr_raw_param&r){
  }
  void Do(t_asmcpplike2016::t_mem_param&r){
  }
  void Do(t_asmcpplike2016::t_raw_param&r){
  }
  void Do(t_asmcpplike2016::t_ptr_reg_offset_param&r){
  }
  void Do(t_asmcpplike2016::t_ptr_reg_param&r){
  }
  void Do(t_asmcpplike2016::t_ptr_num_param&r){
  }
  void Do(t_asmcpplike2016::t_fptr_reg_soft_param&r){
  }
  void Do(t_asmcpplike2016::t_freg_param&r){
  }
  void Do(t_asmcpplike2016::t_fptr_raw_param&r){
  }
  void Do(t_asmcpplike2016::t_fmem_param&r){
  }
  void Do(t_asmcpplike2016::t_fraw_param&r){
  }
  void Do(t_asmcpplike2016::t_fptr_reg_param&r){
  }
  void Do(t_asmcpplike2016::t_fptr_num_param&r){
  }
  void Do(t_asmcpplike2016::t_name_param::t_ext&r){
  }
  void Do(t_asmcpplike2016::t_name_param&r){
  }
  void Do(t_asmcpplike2016::t_cmd_stat&r){
  }
  void Do(t_asmcpplike2016::t_block_stat&r){
  }
  void Do(t_asmcpplike2016::t_sep_stat&r){
  }
  void Do(t_asmcpplike2016::t_proc_item&r){
  }
  void Do(t_asmcpplike2016::t_field&r){
  }
  void Do(t_asmcpplike2016::t_sep_item&r){
  }
  void Do(t_asmcpplike2016::t_struct_item&r){
  }
  void Do(t_asmcpplike2016&r){
  }
};