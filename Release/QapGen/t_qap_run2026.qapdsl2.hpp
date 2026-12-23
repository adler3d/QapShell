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
  // epilogue_from_tab_name
  t_qap_param_epilogue:i_qap_param{
    "epilogue"
    " "?
    t_string tab_name;
    " "?
  }
  // cpplike_from_tab_name
  t_qap_param_clfrom:i_qap_param{
    "clfrom"
    " "?
    t_string tab_name;
    " "?
  }
  // cpplike_code
  t_qap_param_cpplike:i_qap_param{
    "cpplike"
    " "?
    string body=str<t_cppeater>();
    " "?
  }
  // out_tab_name
  t_qap_param_out:i_qap_param{
    "out"
    " "?
    t_string tab_name;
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
  // inp_from_tab_name
  t_qap_param_from:i_qap_param{
    "from"
    " "?
    t_string tab_name;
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
  // app_mode
  t_qap_param_mode:i_qap_param{
    "mode"
    " "?
    t_string str;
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