struct t_qap_run_v3_visitor:t_qap_run_v3,t_qap_run_v3::i_qap_param_visitor{
  #define F(TYPE)typedef t_qap_run_v3::TYPE TYPE;
  F(t_qap_param_epilogue);
  F(t_qap_param_clfrom);
  F(t_qap_param_cpplike);
  F(t_qap_param_out);
  F(t_qap_param_inp);
  F(t_qap_param_from);
  F(t_qap_param_args);
  F(t_qap_param_mode);
  #undef F
  //TGame&g;
  void Do(TAutoPtr<t_qap_run_v3>&ref){
    if(!ref)return;
    auto*p=ref.get();
    for(auto&ex:p->arr){
      //QapAssert(ex);
      auto*p=ex.body.get();
      p->Use(*this);
    }
  }
  string epilogue_tn;
  string clfrom_tn;
  string out_tn;
  string inp_body;
  string from_tn;
  string args;
  string mode="log";
  string cpplike;
  void Do(t_qap_param_epilogue&ref)override{
    epilogue_tn=BinString::nakedCppStr2RawStr(ref.tab_name.value);
  }
  void Do(t_qap_param_clfrom&ref)override{
    clfrom_tn=BinString::nakedCppStr2RawStr(ref.tab_name.value);
  }
  void Do(t_qap_param_cpplike&ref)override{
    cpplike=ref.body;
  }
  void Do(t_qap_param_out&ref)override{
    out_tn=BinString::nakedCppStr2RawStr(ref.tab_name.value);
  }
  void Do(t_qap_param_inp&ref)override{
    inp_body=ref.body;
  }
  void Do(t_qap_param_from&ref)override{
    from_tn=BinString::nakedCppStr2RawStr(ref.tab_name.value);
  }
  void Do(t_qap_param_args&ref)override{
    args=ref.body;
  }
  void Do(t_qap_param_mode&ref)override{
    mode=BinString::nakedCppStr2RawStr(ref.str.value);
  }
};