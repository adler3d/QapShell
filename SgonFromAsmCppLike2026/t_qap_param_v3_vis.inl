struct t_qap_run_v3_visitor:t_qap_run_v3,t_qap_run_v3::i_qap_param_visitor{
  #define F(TYPE)typedef t_qap_run_v3::TYPE TYPE;
  F(t_qap_param_epilogue);
  F(t_qap_param_clfrom);
  F(t_qap_param_cpplike);
  F(t_qap_param_out);
  F(t_qap_param_inp);
  F(t_qap_param_from);
  F(t_qap_param_args);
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
  string cpplike;
  void Do(t_qap_param_epilogue*p)override{
    epilogue_tn=BinString::fullCppStr2RawStr(p->tab_name.body.value,true);
  }
  void Do(t_qap_param_clfrom*p)override{
    clfrom_tn=BinString::fullCppStr2RawStr(p->tab_name.body.value,true);
  }
  void Do(t_qap_param_cpplike*p)override{
    cpplike=p->body;
  }
  void Do(t_qap_param_out*p)override{
    out_tn=BinString::fullCppStr2RawStr(p->tab_name.body.value,true);
  }
  void Do(t_qap_param_inp*p)override{
    inp_body=p->body;
  }
  void Do(t_qap_param_from*p)override{
    from_tn=BinString::fullCppStr2RawStr(p->tab_name.body.value,true);
  }
  void Do(t_qap_param_args*p)override{
    args=p->body;
  }
};