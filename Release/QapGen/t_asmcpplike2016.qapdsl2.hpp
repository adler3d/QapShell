t_asmcpplike2016{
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
  t_sign{
    char value=any_char("+-");
  }
  t_offset_impl{
    string sign=str<t_sign>();
    string num=any(gen_dips("09"));
  }
  t_num_impl{
    string sign=str<t_sign>()?;
    string num=any(gen_dips("09"));
  }
  t_num{
    string value=str<t_num_impl>();
  }
  t_char_param:i_param{
    t_char_item value;
  }
  t_str_param:i_param{
    t_str_item value;
  }
  t_num_param:i_param{
    t_num value;
  }
  t_arg{
    string value=any_str_from_vec(split("dest,src,a,b",","));
  }
  t_ptr_reg_soft_param:i_param{
    "ptr("
    string arg=str<t_arg>();
    ")"
  }
  t_ptr_reg_raw_param:i_param{
    "ptr[reg["
    string reg=str<t_arg>();
    "]+raw["
    string raw=str<t_arg>();
    "]]"
  }
  t_reg_param:i_param{
    "reg["
    string arg=str<t_arg>();
    "]"
  }
  t_ptr_raw_param:i_param{
    "reg[raw["
    string arg=str<t_arg>();
    "]]"
  }
  t_mem_param:i_param{
    "mem["
    string arg=str<t_arg>();
    "]"
  }
  t_raw_param:i_param{
    "raw["
    string arg=str<t_arg>();
    "]"
  }
  t_ptr_reg_offset_param:i_param{
    "ptr["
    string reg=str<t_name>();
    string offset=str<t_offset_impl>();
    "]"
  }
  t_ptr_reg_param:i_param{
    "ptr["
    string reg=str<t_name>();
    "]"
  }
  t_ptr_num_param:i_param{
    "ptr["
    string num=str<t_num>();
    "]"
  }
  t_fptr_reg_soft_param:i_param{
    "fptr("
    string arg=str<t_arg>();
    ")"
  }/*
  t_fptr_reg_raw_param:i_param{
    "fptr[reg["
    string reg=str<t_arg>();
    "]+raw["
    string raw=str<t_arg>();
    "]]"
  }*/
  t_freg_param:i_param{
    "freg["
    string arg=str<t_arg>();
    "]"
  }
  t_fptr_raw_param:i_param{
    "freg[raw["
    string arg=str<t_arg>();
    "]]"
  }
  t_fmem_param:i_param{
    "fmem["
    string arg=str<t_arg>();
    "]"
  }
  t_fraw_param:i_param{
    "fraw["
    string arg=str<t_arg>();
    "]"
  }/*
  t_fptr_reg_offset_param:i_param{
    "fptr["
    string reg=str<t_name>();
    string offset=str<t_offset_impl>();
    "]"
  }*/
  t_fptr_reg_param:i_param{
    "fptr["
    string reg=str<t_name>();
    "]"
  }
  t_fptr_num_param:i_param{
    "fptr["
    string num=str<t_num>();
    "]"
  }
  t_name_param:i_param{
    t_ext{
      "[\""
      string field=str<t_name>();
      "\"]"
    }
    t_name name;
    vector<t_ext> arr?;
  }
  t_cmd_stat:i_stat{
    string cmd=str<t_name>();
    "("
    vector<TAutoPtr<i_param>> arr=vec(",")?;
    ");"
  }
  t_block_stat:i_stat{
    "{"
    vector<TAutoPtr<i_stat>> arr?;
    "}"
  }
  t_sep_stat:i_stat{
    string value=str<t_sep>();
  }
  t_proc_item:i_item{
    "{proc("
    t_str_item name;
    "){"
    string sep=str<t_sep>()?;
    vector<TAutoPtr<i_stat>> arr;
    "}}"
  }
  t_field{
    "FIELD("
    t_str_item type;
    ","
    t_str_item name;
    ");"
    string sep=str<t_sep>()?;
  }
  t_sep_item:i_item{
    string value=str<t_sep>();
  }
  t_struct_item:i_item{
    "{STRUCT("
    t_str_item name;
    "){"
    string sep=str<t_sep>()?;
    vector<t_field> arr;
    "}}"
  }
  "{"
  vector<TAutoPtr<i_item>> arr;
  "}"
}