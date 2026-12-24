t_qap_run_v3{
  typedef array<char,2> ARRAY2char;
  typedef array<char,4> ARRAY4char;
  t_str_item_raw:i_str_item{
    string body=any(dip_inv("\"\\\n"));
  }
  t_str_item_hex:i_str_item{
    "\\x"
    ARRAY2char body=any_arr_char(gen_dips("09afAF"));
  }
  t_str_item_num:i_str_item{
    "\\u"
    ARRAY2char body=any_arr_char(gen_dips("09"));
  }
  t_str_item_fix:i_str_item{
    "\\"
    char body=any_char("tfbrn\\\"\'"+gen_dips("07"));
  }
  t_str_item{
    t_impl{
      "\""
      vector<TAutoPtr<i_str_item>> arr;
      "\""
    }
    string value=str<t_impl>();
  }
  t_char_item_raw:i_char_item{
    string body=any(dip_inv("'\\\n"));
  }
  t_char_item_hex:i_char_item{
    "\\x"
    ARRAY2char body=any_arr_char(gen_dips("09afAF"));
  }
  t_char_item_num:i_char_item{
    "\\u"
    ARRAY4char body=any_arr_char(gen_dips("09"));
  }
  t_char_item_fix:i_char_item{
    "\\"
    char body=any_char("tfbrn\\\"\'"+gen_dips("07"));
  }
  t_char_item{
    t_impl{
      "'"
      TAutoPtr<i_char_item> body;
      "'"
    }
    string value=str<t_impl>();
  }
  t_sep_seq:i_sep{
    string body=any(" \t\r\n");
  }
  t_c_comment:i_sep{
    "/*"
    string body=end("*/");
  }
  t_cpp_comment:i_sep{
    "//"
    string body=any(dip_inv("\n"))?;
  }
  t_sep{
    t_impl{
      vector<TAutoPtr<i_sep>> arr;
    }
    string value=str<t_impl>();
  }
  t_name{
    t_keyword{
      string value=any_str_from_vec(split("new,delete,default,consteval,false,true,nullptr,this,struct,class,for,if,while,do,const,constexpr,else,operator,auto,continue,break,return,goto,virtual,override,public,private,protected,friend,template,typedef,using,namespace,decltype",","));
    }
    t_impl{
      char A=any_char(gen_dips("azAZ")+"_$@");
      string B=any(gen_dips("azAZ09")+"_$@")?;
    }
    t_impl_ex{
      t_impl impl=diff<t_keyword>();
    }
    string value=str<t_impl_ex>();
  }
  t_string{
    "\""
    string value=str<vector<TAutoPtr<i_str_item>>>()?;
    "\""
  }
  using " " as t_sep;
  t_cppeater{
    t_sep_item:i_item{
      t_sep sep;
    }
    t_s_item:i_item{
      string value=str<t_str_item::t_impl>();
    }
    t_c_item:i_item{
      string value=str<t_char_item::t_impl>();
    }
    t_code_item:i_item{
      string code=any(gen_dips("AZaz09")+"+-*?<>[](),.:;~!@#$_=%^&\\|");
    }
    t_div_item:i_item{
      "/"
    }
    t_block_item:i_item{
      TAutoPtr<t_cppeater> body;
    }
    "{"
    vector<TAutoPtr<i_item>> arr?;
    "}"
  }
  // cpplike_code
  t_qap_param_cpplike:i_qap_param{
    "cpplike"
    " "?
    string body=str<t_cppeater>();
    " "?
  }
  // inp_string
  t_qap_param_inp:i_qap_param{
    "inp"
    " "?
    "{"
    string body=str<vector<TAutoPtr<t_cppeater::i_item>>>();
    "}"
    " "?
  }
  // args_from_string
  t_qap_param_args:i_qap_param{
    "args"
    " "?
    "{"
    string body=str<vector<TAutoPtr<t_cppeater::i_item>>>();
    "}"
    " "?
  }
  /*
    приоритеты тут сверху вниз слева на право сделай:
    cpplike_from_file_system == clfrom_fs
    epilogue_from_tab_name == epilogue == epilog
    out_to_tab_name == out == out_tn == to
    out_to_file_system == out_fs == to_fs
    inp_from_from_file_system == from_fs
    cpplike_from_tab_name == clfrom == clfrom_tn
    app_mode == mode // default="log" // [log or geom2i]
    inp_from_tab_name == from == inp_from == ifrom == inp_from_tn
  */
  t_qap_param_kw:i_qap_param{
    string kw=any_str_from_vec(split("with_tss,append,nots,epilogue,epilog,out,out_tn,to,out_fs,to_fs,from_fs,clfrom_fs,clfrom,clfrom_tn,mode,from,inp_from,ifrom,inp_from_tn,cpplike_from_file_system,epilogue_from_tab_name,out_to_tab_name,out_to_file_system,inp_from_from_file_system,cpplike_from_tab_name,app_mode,inp_from_tab_name",","));
    " "?
    t_string value;
    " "?
  }
  t_qap_param{
    ">:"
    TAutoPtr<i_qap_param> body;
  }
  vector<t_qap_param> arr;
  ">:qap:run"
  t_sep sep?;
}