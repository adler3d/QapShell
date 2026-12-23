bool go(i_dev& dev) {
  t_fallback $(dev, "t_inl_file::t_sep", nullptr, this);
  auto& ok = $.ok;

  if (dev.isLoad()) {
    auto& mem = dev.get_lmem();
    int pos; 
    dev.getPos(pos);
    const char* p = mem.data() + pos;
    const char* b = p;
    const char* e = mem.data() + mem.size();

    while (p < e) {
      char c = *p;
      if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
        ++p;
        continue;
      }
      if (c != '/') break;
      if (p + 1 >= e) break;
  
      char c1 = p[1];
  
      // Обработка однострочного комментария //
      if (c1 == '/') {
        p += 2;
        const char* q = (const char*)memchr(p, '\n', e - p);
        if (q) {
          p = q + 1; // <-- КЛЮЧЕВОЙ БАГ ИСПРАВЛЕН: переходим ЗА символ '\n'
        } else {
          p = e;
        }
        continue;
      }
  
      // Обработка многострочного комментария /* ... */
      if (c1 == '*') {
        p += 2;
        bool found_end = false;
        while (p < e) {
          if (*p == '*' && p + 1 < e && p[1] == '/') {
            p += 2;
            found_end = true;
            break;
          }
          ++p;
        }
        if (!found_end) {
          ok = false;
          return false;
        }
        continue;
      }
  
      break; // Не комментарий - выходим
    }

    // Проверяем, нашли ли мы что-то кроме пробелов и комментариев
    if (p == b) {
      ok = false;
      return false;
    }

    // Сохраняем найденное значение
    if (dev.isLoad()) {
      value.assign(b, p - b);
    }

    dev.setPos(int(p - mem.data()));
    ok = true;
    return true;

  } else {
    ok = dev.go_str<t_impl>(value);
    $(ok, "t_impl,\"\\t\\n\\r /\"");
    if (!ok) return false;
    return true;
  }
}
/*
//t_name:
bool go(i_dev&dev){
  if(dev.isLoad()){
    auto r=dev.get_char_lt();
    if(!r.ok)return false;
    unsigned char c=r.c;
    bool ok=
      (c>='a'&&c<='g')||
      (c=='i')||
      (c>='n'&&c<='p')||
      (c>='r'&&c<='w');
    if(!ok)return false;
  }
  common:
  t_fallback $(dev,"t_inl_file::t_name::t_keyword",nullptr,this);
  auto&ok=$.ok;
  static const auto g_static_var_0=QapStrFinder::fromArr(split("new,delete,default,consteval,false,true,nullptr,this,struct,class,for,if,while,do,const,constexpr,else,operator,auto,continue,break,return,goto,virtual,override,public,private,protected,friend,template,typedef,using,namespace,decltype",","));
  ok=dev.go_any_str_from_vec(value,g_static_var_0);$(ok,",gen_dips(\"agnprw\")+\"i\"");
  if(!ok)return ok;
  return ok;
}
*/