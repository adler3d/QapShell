#define ADD(TYPE,NAME,VALUE)TYPE NAME;
DEF_PRO_VARIABLE(ADD)
#undef ADD
//===
void DoReset()
{
  t_$ $;

  #ifdef DEF_PRO_CLASSPARENT
    #ifndef DEF_PRO_CLASSNAME
      static_assert(false,"DEF_PRO_CLASSNAME not defined but DEF_PRO_CLASSPARENT is defined? WTH!");
    #endif
  (*(DEF_PRO_CLASSPARENT()*)this).DoReset();
  #endif
  #define ADD(TYPE,NAME,VALUE)t_$::set(this->NAME,VALUE);
  DEF_PRO_VARIABLE(ADD)
  #undef ADD
}
#ifdef DEF_PRO_CLASSNAME
  #ifndef DEF_PRO_UNSAVEABLE
    #ifdef DEF_PRO_TEMPLATE_DATAIO
      // Delay lookup until the serializer specializations are defined.
      #define DEF_PRO_SERIALIZER Serializer
    #else
      #define DEF_PRO_SERIALIZER Sys$$
    #endif
    struct ProxySys$${
      #ifdef DEF_PRO_TEMPLATE_DATAIO
        template<class TDataIO, template<class> class Serializer=Sys$$>
      #endif //DEF_PRO_TEMPLATE_DATAIO
      static void Save(TDataIO&IO,DEF_PRO_CLASSNAME()&ref)
      {
        #ifdef DEF_PRO_CLASSPARENT
        DEF_PRO_SERIALIZER<DEF_PRO_CLASSPARENT()>::Save(IO,ref);
        #endif
        #define F(TYPE,NAME,VALUE)DEF_PRO_SERIALIZER<TYPE>::Save(IO,ref.NAME);
        DEF_PRO_VARIABLE(F);
        #undef F
      }
      #ifdef DEF_PRO_TEMPLATE_DATAIO
        template<class TDataIO, template<class> class Serializer=Sys$$>
      #endif //DEF_PRO_TEMPLATE_DATAIO
      static void Load(TDataIO&IO,DEF_PRO_CLASSNAME()&ref)
      {
        #ifdef DEF_PRO_CLASSPARENT
        DEF_PRO_SERIALIZER<DEF_PRO_CLASSPARENT()>::Load(IO,ref);
        #endif
        #define F(TYPE,NAME,VALUE)DEF_PRO_SERIALIZER<TYPE>::Load(IO,ref.NAME);
        DEF_PRO_VARIABLE(F);
        #undef F
      }
      #ifdef DEF_PRO_TEMPLATE_DATAIO
        #undef DEF_PRO_TEMPLATE_DATAIO
      #endif //DEF_PRO_TEMPLATE_DATAIO
    };
    #undef DEF_PRO_SERIALIZER
  #endif //DEF_PRO_UNSAVEABLE
  void operator=(DEF_PRO_CLASSNAME()&&ref){oper_set(std::move(ref));}
  DEF_PRO_CLASSNAME()(DEF_PRO_CLASSNAME()&&ref){DoReset();oper_set(std::move(ref));}
  void oper_set(DEF_PRO_CLASSNAME()&&ref)
  {
    #ifdef DEF_PRO_CLASSPARENT
    (*(DEF_PRO_CLASSPARENT()*)this)=std::move((DEF_PRO_CLASSPARENT()&)ref);
    #endif
    #define F(TYPE,NAME,VALUE)this->NAME=std::move(ref.NAME);
    DEF_PRO_VARIABLE(F);
    #undef F
  }
  void operator=(const DEF_PRO_CLASSNAME()&ref){oper_set(ref);}
  DEF_PRO_CLASSNAME()(const DEF_PRO_CLASSNAME()&ref){DoReset();oper_set(ref);}
  void oper_set(const DEF_PRO_CLASSNAME()&ref)
  {
    #ifdef DEF_PRO_CLASSPARENT
    (*(DEF_PRO_CLASSPARENT()*)this)=(DEF_PRO_CLASSPARENT()&)ref;
    #endif
    #define F(TYPE,NAME,VALUE)this->NAME=ref.NAME;
    DEF_PRO_VARIABLE(F);
    #undef F
  }
  DEF_PRO_CLASSNAME()(){DoReset();}
  #undef DEF_PRO_CLASSNAME
#endif //DEF_PRO_CLASSNAME
  
#ifdef DEF_PRO_CLASSPARENT
  #undef DEF_PRO_CLASSPARENT
#endif //DEF_PRO_CLASSPARENT

#ifdef DEF_PRO_UNSAVEABLE
  #undef DEF_PRO_UNSAVEABLE
#endif

#undef DEF_PRO_VARIABLE