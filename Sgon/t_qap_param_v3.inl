//time = 14.28 ms.

class t_qap_run_v3{
public:
  //===>>===i_qap_param_visitor
  #define LIST(ADDBEG,ADD,ADDEND)\
  ADDBEG()\
  ADD(t_qap_param_epilogue)\
  ADD(t_qap_param_clfrom)\
  ADD(t_qap_param_cpplike)\
  ADD(t_qap_param_out)\
  ADD(t_qap_param_inp)\
  ADD(t_qap_param_from)\
  ADD(t_qap_param_args)\
  ADDEND()

  class i_qap_param;

  #define DEF_PRO_BLANK()
  #define ADD(TYPE)class TYPE;
  LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
  #undef ADD
  #undef DEF_PRO_BLANK

  #define DEF_PRO_BLANK()
  class i_qap_param_visitor{
  public:
    typedef t_qap_run_v3::i_qap_param i_qap_param;
  public:
    #define ADD(TYPE)virtual void Do(TYPE*p)=0;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    #define ADD(U)typedef t_qap_run_v3::U U;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
  public:
    template<class TYPE,class Visitor>
    struct Is:public Visitor{
      TYPE*ptr;
      Is():ptr(nullptr){}
    public:
      template<class U>static TYPE*get(U*p){return nullptr;}
      template<>static TYPE*get<TYPE>(TYPE*p){return p;}
    public:
      #define ADD(U)void Do(U*p){ptr=get(p);}
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    };
    template<class TYPE>
    static TYPE*UberCast(i_qap_param*p){
      if(!p)return nullptr;Is<TYPE,i_qap_param_visitor> IS;p->Use(IS);return IS.ptr;
    }
  };
  #undef DEF_PRO_BLANK
  #undef LIST
public:
  class i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDEND()
  //=====+>>>>>i_qap_param
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====i_qap_param
  public:
    typedef i_qap_param_visitor i_visitor;
    virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(this);*/}
  public:
    virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
    struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
    {
      #include "QapLexPolyBeg.inl"
      bool load()
      {
        F(t_qap_param_epilogue);
        F(t_qap_param_clfrom);
        F(t_qap_param_cpplike);
        F(t_qap_param_out);
        F(t_qap_param_inp);
        F(t_qap_param_from);
        F(t_qap_param_args);
        (void)count;(void)first_id;(void)out_arr;(void)this;
        main();
        return scope.ok;
      }
      #include "QapLexPolyEndNoTemplate.inl"
    };
  };
  class t_cppeater{
  public:
    //===>>===i_item_visitor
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
  
    #define DEF_PRO_BLANK()
    #define ADD(TYPE)class TYPE;
    LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
    #undef ADD
    #undef DEF_PRO_BLANK
  
    #define DEF_PRO_BLANK()
    class i_item_visitor{
    public:
      typedef t_cppeater::i_item i_item;
    public:
      #define ADD(TYPE)virtual void Do(TYPE*p)=0;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      #define ADD(U)typedef t_cppeater::U U;
      LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
      #undef ADD
    public:
      template<class TYPE,class Visitor>
      struct Is:public Visitor{
        TYPE*ptr;
        Is():ptr(nullptr){}
      public:
        template<class U>static TYPE*get(U*p){return nullptr;}
        template<>static TYPE*get<TYPE>(TYPE*p){return p;}
      public:
        #define ADD(U)void Do(U*p){ptr=get(p);}
        LIST(DEF_PRO_BLANK,ADD,DEF_PRO_BLANK)
        #undef ADD
      };
      template<class TYPE>
      static TYPE*UberCast(i_item*p){
        if(!p)return nullptr;Is<TYPE,i_item_visitor> IS;p->Use(IS);return IS.ptr;
      }
    };
    #undef DEF_PRO_BLANK
    #undef LIST
  public:
    class i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>i_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====i_item
    public:
      typedef i_item_visitor i_visitor;
      virtual void Use(i_visitor&A){QapDebugMsg("no way.");/*A.Do(this);*/}
    public:
      virtual bool go(i_dev&dev){QapDebugMsg("no way.");return false;};
      struct t_poly_impl:public t_poly_tool::go_poly<SelfClass>
      {
        #include "QapLexPolyBeg.inl"
        bool load()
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
        }
        #include "QapLexPolyEndNoTemplate.inl"
      };
    };
    class t_sep_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_sep_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(t_sep,sep,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_sep_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_sep_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        D+=dev.go_auto(sep);
        if(!ok)return ok;
        return ok;
      }
    };
    class t_s_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_s_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_s_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_s_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        D+=dev.go_str<t_str_item::t_impl>(value);
        if(!ok)return ok;
        return ok;
      }
    };
    class t_c_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_c_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,value,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_c_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_c_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        D+=dev.go_str<t_char_item::t_impl>(value);
        if(!ok)return ok;
        return ok;
      }
    };
    class t_code_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_code_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(string,code,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_code_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_code_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        static const auto g_static_var_0=CharMask::fromStr(gen_dips("AZaz09")+"+-*?<>[](),.:;~!@#$_=%^&\\|");
        D+=dev.go_any(code,g_static_var_0);
        if(!ok)return ok;
        return ok;
      }
    };
    class t_div_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_div_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDEND()
    //=====+>>>>>t_div_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_div_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        D+=dev.go_const("/");
        if(!ok)return ok;
        return ok;
      }
    };
    class t_block_item:public i_item{
    #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_block_item)PARENT(i_item)OWNER(t_cppeater)
    #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
    ADDBEG()\
    ADDVAR(TAutoPtr<t_cppeater>,body,DEF,$,$)\
    ADDEND()
    //=====+>>>>>t_block_item
    #include "QapGenStructNoTemplate.inl"
    //<<<<<+=====t_block_item
    public:
      void Use(i_visitor&A){A.Do(this);}
      static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
    public:
      bool go(i_dev&dev){
        t_fallback scope(dev,__FUNCTION__);
        auto&ok=scope.ok;
        auto&D=scope.mandatory;
        auto&M=scope.mandatory;
        auto&O=scope.optional;
        D+=dev.go_auto(body);
        if(!ok)return ok;
        return ok;
      }
    };
  public:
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
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(vector<TAutoPtr<i_item>>,arr,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_cppeater
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_cppeater
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      O+=dev.go_auto(sep0);
      if(!ok)return ok;
      M+=dev.go_const("{");
      if(!ok)return ok;
      O+=dev.go_auto(arr);
      if(!ok)return ok;
      M+=dev.go_const("}");
      if(!ok)return ok;
      O+=dev.go_auto(sep1);
      if(!ok)return ok;
      return ok;
    }
  public:
  };
  class t_qap_param_epilogue:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_epilogue)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDVAR(t_str,tab_name,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_epilogue
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_epilogue
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("epilogue");
      if(!ok)return ok;
      O+=dev.go_auto(sep);
      if(!ok)return ok;
      M+=dev.go_auto(tab_name);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_clfrom:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_clfrom)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep,DEF,$,$)\
  ADDVAR(t_str,tab_name,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_clfrom
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_clfrom
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("clfrom");
      if(!ok)return ok;
      O+=dev.go_auto(sep);
      if(!ok)return ok;
      M+=dev.go_auto(tab_name);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_cpplike:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_cpplike)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_cpplike
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_cpplike
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      D+=dev.go_const("cpplike");
      if(!ok)return ok;
      D+=dev.go_str<t_cppeater>(body);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_out:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_out)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_str,tab_name,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_out
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_out
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("out");
      if(!ok)return ok;
      O+=dev.go_auto(sep0);
      if(!ok)return ok;
      M+=dev.go_auto(tab_name);
      if(!ok)return ok;
      O+=dev.go_auto(sep1);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_inp:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_inp)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_inp
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_inp
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("inp");
      if(!ok)return ok;
      M+=dev.go_str<t_cppeater>(body);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_from:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_from)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(t_sep,sep0,DEF,$,$)\
  ADDVAR(t_str,tab_name,DEF,$,$)\
  ADDVAR(t_sep,sep1,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_from
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_from
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("from");
      if(!ok)return ok;
      O+=dev.go_auto(sep0);
      if(!ok)return ok;
      M+=dev.go_auto(tab_name);
      if(!ok)return ok;
      O+=dev.go_auto(sep1);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param_args:public i_qap_param{
  #define DEF_PRO_STRUCT_INFO(NAME,PARENT,OWNER)NAME(t_qap_param_args)PARENT(i_qap_param)OWNER(t_qap_run_v3)
  #define DEF_PRO_VARIABLE(ADDBEG,ADDVAR,ADDEND)\
  ADDBEG()\
  ADDVAR(string,body,DEF,$,$)\
  ADDEND()
  //=====+>>>>>t_qap_param_args
  #include "QapGenStructNoTemplate.inl"
  //<<<<<+=====t_qap_param_args
  public:
    void Use(i_visitor&A){A.Do(this);}
    static SelfClass*UberCast(ParentClass*ptr){return i_visitor::UberCast<SelfClass>(ptr);}
  public:
    bool go(i_dev&dev){
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      M+=dev.go_const("args");
      if(!ok)return ok;
      M+=dev.go_str<t_cppeater>(body);
      if(!ok)return ok;
      return ok;
    }
  };
  class t_qap_param{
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
      t_fallback scope(dev,__FUNCTION__);
      auto&ok=scope.ok;
      auto&D=scope.mandatory;
      auto&M=scope.mandatory;
      auto&O=scope.optional;
      D+=dev.go_const(">:");
      if(!ok)return ok;
      D+=dev.go_auto(body);
      if(!ok)return ok;
      return ok;
    }
  };
public:
#define DEF_PRO_NESTED(F)\
  /*<DEF_PRO_NESTED>*/\
  F(t_cppeater          )\
  F(t_qap_param_epilogue)\
  F(t_qap_param_clfrom  )\
  F(t_qap_param_cpplike )\
  F(t_qap_param_out     )\
  F(t_qap_param_inp     )\
  F(t_qap_param_from    )\
  F(t_qap_param_args    )\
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
    t_fallback scope(dev,__FUNCTION__);
    auto&ok=scope.ok;
    auto&D=scope.mandatory;
    auto&M=scope.mandatory;
    auto&O=scope.optional;
    M+=dev.go_auto(arr);
    if(!ok)return ok;
    M+=dev.go_const(">:qap:run");
    if(!ok)return ok;
    O+=dev.go_auto(sep);
    if(!ok)return ok;
    return ok;
  }
public:
};

/*
//list of types:
F(t_qap_run_v3)
//app:
adler3d.github.io/test2013/
//code:
return decodeURIComponent(POST['data'].split("\n").join(""));
//data:
t%5Fqap%5Frun%5Fv3%7B%0D%0A%20%20t%5Fcppeater%7B%0D%0A%20%20%20%20t%5Fsep%5Fitem
%3D%3Ei%5Fitem%7Bt%5Fsep%20sep%3B%7Bgo%5Fauto%28sep%29%3B%7D%7D%0D%0A%20%20%20%2
0t%5Fs%5Fitem%3D%3Ei%5Fitem%7Bstring%20value%3B%7Bgo%5Fstr%3Ct%5Fstr%5Fitem%3A%3
At%5Fimpl%3E%28value%29%3B%7D%7D%0D%0A%20%20%20%20t%5Fc%5Fitem%3D%3Ei%5Fitem%7Bs
tring%20value%3B%7Bgo%5Fstr%3Ct%5Fchar%5Fitem%3A%3At%5Fimpl%3E%28value%29%3B%7D%
7D%0D%0A%20%20%20%20t%5Fcode%5Fitem%3D%3Ei%5Fitem%7Bstring%20code%3B%7Bgo%5Fany%
28code%2Cgen%5Fdips%28%22AZaz09%22%29%2B%22%2B%2D%2A%3F%3C%3E%5B%5D%28%29%2C%2E%
3A%3B%7E%21%40%23%24%5F%3D%25%5E%26%5C%5C%7C%22%29%3B%7D%7D%0D%0A%20%20%20%20t%5
Fdiv%5Fitem%3D%3Ei%5Fitem%7B%7Bgo%5Fconst%28%22%2F%22%29%3B%7D%7D%0D%0A%20%20%20
%20t%5Fblock%5Fitem%3D%3Ei%5Fitem%7BTAutoPtr%3Ct%5Fcppeater%3E%20body%3B%7Bgo%5F
auto%28body%29%3B%7D%7D%0D%0A%20%20%20%20t%5Fsep%20sep0%3B%0D%0A%20%20%20%20vect
or%3CTAutoPtr%3Ci%5Fitem%3E%3E%20arr%3B%0D%0A%20%20%20%20t%5Fsep%20sep1%3B%0D%0A
%20%20%20%20%7B%0D%0A%20%20%20%20%20%20O%2B%3Dgo%5Fauto%28sep0%29%3B%0D%0A%20%20
%20%20%20%20M%2B%3Dgo%5Fconst%28%22%7B%22%29%3B%0D%0A%20%20%20%20%20%20O%2B%3Dgo
%5Fauto%28arr%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fconst%28%22%7D%22%29%3B%0
D%0A%20%20%20%20%20%20O%2B%3Dgo%5Fauto%28sep1%29%3B%0D%0A%20%20%20%20%7D%0D%0A%2
0%20%7D%0D%0A%20%20%2F%2F%20epilogue%5Ffrom%5Ftab%5Fname%0D%0A%20%20t%5Fqap%5Fpa
ram%5Fepilogue%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20t%5Fsep%20sep%3B%0D%0A%2
0%20%20%20t%5Fstr%20tab%5Fname%3B%0D%0A%20%20%20%20%7B%0D%0A%20%20%20%20%20%20M%
2B%3Dgo%5Fconst%28%22epilogue%22%29%3B%0D%0A%20%20%20%20%20%20O%2B%3Dgo%5Fauto%2
8sep%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fauto%28tab%5Fname%29%3B%0D%0A%20%2
0%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20cpplike%5Ffrom%5Ftab%5Fname%0D%0A%
20%20t%5Fqap%5Fparam%5Fclfrom%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20t%5Fsep%2
0sep%3B%0D%0A%20%20%20%20t%5Fstr%20tab%5Fname%3B%0D%0A%20%20%20%20%7B%0D%0A%20%2
0%20%20%20%20M%2B%3Dgo%5Fconst%28%22clfrom%22%29%3B%0D%0A%20%20%20%20%20%20O%2B%
3Dgo%5Fauto%28sep%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fauto%28tab%5Fname%29%
3B%0D%0A%20%20%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20cpplike%5Fcode%0D%0A%
20%20t%5Fqap%5Fparam%5Fcpplike%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20string%2
0body%3B%0D%0A%20%20%20%20%7B%0D%0A%20%20%20%20%20%20go%5Fconst%28%22cpplike%22%
29%3B%0D%0A%20%20%20%20%20%20go%5Fstr%3Ct%5Fcppeater%3E%28body%29%3B%0D%0A%20%20
%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20out%5Ftab%5Fname%0D%0A%20%20t%5Fqap
%5Fparam%5Fout%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20t%5Fsep%20sep0%3B%0D%0A%
20%20%20%20t%5Fstr%20tab%5Fname%3B%0D%0A%20%20%20%20t%5Fsep%20sep1%3B%0D%0A%20%2
0%20%20%7B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fconst%28%22out%22%29%3B%0D%0A%20%2
0%20%20%20%20O%2B%3Dgo%5Fauto%28sep0%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fau
to%28tab%5Fname%29%3B%0D%0A%20%20%20%20%20%20O%2B%3Dgo%5Fauto%28sep1%29%3B%0D%0A
%20%20%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20inp%5Fstring%0D%0A%20%20t%5Fq
ap%5Fparam%5Finp%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20string%20body%3B%0D%0A
%20%20%20%20%7B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fconst%28%22inp%22%29%3B%0D%0A
%20%20%20%20%20%20M%2B%3Dgo%5Fstr%3Ct%5Fcppeater%3E%28body%29%3B%0D%0A%20%20%20%
20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20inp%5Ffrom%5Ftab%5Fname%0D%0A%20%20t%5F
qap%5Fparam%5Ffrom%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20t%5Fsep%20sep0%3B%0D
%0A%20%20%20%20t%5Fstr%20tab%5Fname%3B%0D%0A%20%20%20%20t%5Fsep%20sep1%3B%0D%0A%
20%20%20%20%7B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fconst%28%22from%22%29%3B%0D%0A
%20%20%20%20%20%20O%2B%3Dgo%5Fauto%28sep0%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo
%5Fauto%28tab%5Fname%29%3B%0D%0A%20%20%20%20%20%20O%2B%3Dgo%5Fauto%28sep1%29%3B%
0D%0A%20%20%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20%2F%2F%20args%5Ffrom%5Fstring%0D%
0A%20%20t%5Fqap%5Fparam%5Fargs%3D%3Ei%5Fqap%5Fparam%7B%0D%0A%20%20%20%20string%2
0body%3B%0D%0A%20%20%20%20%7B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fconst%28%22args
%22%29%3B%0D%0A%20%20%20%20%20%20M%2B%3Dgo%5Fstr%3Ct%5Fcppeater%3E%28body%29%3B%
0D%0A%20%20%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20t%5Fqap%5Fparam%7B%0D%0A%20%20%20
%20TAutoPtr%3Ci%5Fqap%5Fparam%3E%20body%3B%0D%0A%20%20%20%20%7B%0D%0A%20%20%20%2
0%20%20go%5Fconst%28%22%3E%3A%22%29%3B%0D%0A%20%20%20%20%20%20go%5Fauto%28body%2
9%3B%0D%0A%20%20%20%20%7D%0D%0A%20%20%7D%0D%0A%20%20vector%3Ct%5Fqap%5Fparam%3E%
20arr%3B%0D%0A%20%20t%5Fsep%20sep%3B%0D%0A%20%20%7B%0D%0A%20%20%20%20M%2B%3Dgo%5
Fauto%28arr%29%3B%0D%0A%20%20%20%20M%2B%3Dgo%5Fconst%28%22%3E%3Aqap%3Arun%22%29%
3B%0D%0A%20%20%20%20O%2B%3Dgo%5Fauto%28sep%29%3B%0D%0A%20%20%7D%0D%0A%7D
*/