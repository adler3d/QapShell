struct t_qap_run_v3_visitor:t_qap_run_v3,t_qap_run_v3::i_qap_param_visitor{
  #define F(TYPE)typedef t_qap_run_v3::TYPE TYPE;
  F(t_qap_param_cpplike);
  F(t_qap_param_inp);
  F(t_qap_param_args);
  F(t_qap_param_kw);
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
  }/*
  string epilogue_tn;
  string clfrom_tn;
  string out_tn;
  string from_tn;
  string mode="log";
  string out_fs;*/
  string cpplike;
  string inp_body;
  string args;
  //
  string cpplike_from_file_system;
  string epilogue_from_tab_name;
  string out_to_tab_name;
  string out_to_file_system;
  string inp_from_file_system;
  string cpplike_from_tab_name;
  string app_mode="log"; // [log or geom2i]
  bool app_mode_set = false;
  string inp_from_tab_name;
  string with_tss;
  string append;
  string nots;

  string err;
/*
    приоритеты тут слева на право сделай на случай конфликтов:
    cpplike_from_file_system == clfrom_fs
    epilogue_from_tab_name == epilogue == epilog
    out_to_tab_name == out == out_tn == to
    out_to_file_system == out_fs == to_fs
    inp_from_file_system == from_fs
    cpplike_from_tab_name == clfrom == clfrom_tn
    app_mode == mode // default="log" // [log or geom2i]
    inp_from_tab_name == from == inp_from == ifrom == inp_from_tn
*//*
  string err;
  void Do(t_qap_param_kw&ref)override{
    string&kw=ref.kw;
    string value=BinString::nakedCppStr2RawStr(ref.value.value);
    if("out_to_file_system"==kw)out_to_file_system=value;
    // тут сам разберёшься что делать по аналогии
    //err="epilogue_from_tab_name conflict with 'epilogue' vs 'epilog' as both defined" // инглишь поправь я хз граммотно написал или нет.
  }
  */
  void Do(t_qap_param_kw& ref) override {
    const string& kw = ref.kw;
    string value = BinString::nakedCppStr2RawStr(ref.value.value);

    // Вспомогательная лямбда: присвоить поле по списку алиасов.
    // Возвращает true, если kw совпал с одним из алиасов.
    // Если поле уже заполнено — пишет конфликт в err.
    auto assign = [&](string& field, const string& canonical,std::initializer_list<const char*> aliases,string def={}) -> bool {
      for (const char* a : aliases) {
        if (kw != a) continue;
        if (!field.empty()&&(field!=def&&def.size())) {
          err += canonical + ": conflict between '" + a +
              "' and already-set value (both map to the same field)\n";
        } else {
          field = value;
        }
        return true;
      }
      return false;
    };

    // Приоритеты слева направо (порядок в списке алиасов = приоритет
    // для сообщения о конфликте: первый алиас — «канонический»).
    if (assign(cpplike_from_file_system, "cpplike_from_file_system",
          {"cpplike_from_file_system", "clfrom_fs"})) return;

    if (assign(epilogue_from_tab_name, "epilogue_from_tab_name",
          {"epilogue_from_tab_name", "epilogue", "epilog"})) return;

    if (assign(out_to_tab_name, "out_to_tab_name",
          {"out_to_tab_name", "out", "out_tn", "to"})) return;

    if (assign(out_to_file_system, "out_to_file_system",
          {"out_to_file_system", "out_fs", "to_fs"})) return;

    if (assign(inp_from_file_system, "inp_from_file_system",
          {"inp_from_file_system", "from_fs"})) return;

    if (assign(cpplike_from_tab_name, "cpplike_from_tab_name",
          {"cpplike_from_tab_name", "clfrom", "clfrom_tn"})) return;

    if (assign(inp_from_tab_name, "inp_from_tab_name",
          {"inp_from_tab_name", "from", "inp_from", "ifrom", "inp_from_tn"})) return;

    if (assign(with_tss, "with_tss", {"with_tss"})) return;
    if (assign(append, "append", {"append"})) return;
    if (assign(append, "nots", {"nots"})) return;
    // app_mode: default="log", но явное значение перезаписывает.
    // Повторное явное задание — конфликт.
    if (kw == "app_mode" || kw == "mode") {
      if (app_mode_set) {
        err += "app_mode: conflict between '" + kw +
            "' and already-set value (both map to the same field)\n";
      } else {
        app_mode = value;
        app_mode_set = true;
      }
      return;
    }

    // Неизвестный kw — тоже ошибка.
    err += "unknown qap parameter keyword: '" + kw + "'\n";
  }
  void Do(t_qap_param_cpplike&ref)override{
    cpplike=ref.body;
  }
  void Do(t_qap_param_inp&ref)override{
    inp_body=ref.body;
  }
  void Do(t_qap_param_args&ref)override{
    args=ref.body;
  }

  void calc_errors() {
    // --- 1. Источник CppLike-кода: ровно один из трёх ---
    {
      int n = 0;
      n += !cpplike.empty();
      n += !cpplike_from_tab_name.empty();
      n += !cpplike_from_file_system.empty();
      if (n > 1) {
        err += "cpplike: multiple sources specified ("
            "cpplike / cpplike_from_tab_name / cpplike_from_file_system) — "
            "only one allowed\n";
      }
    }

    // --- 2. Источник ввода: ровно один из трёх ---
    {
      int n = 0;
      n += !inp_body.empty();
      n += !inp_from_tab_name.empty();
      n += !inp_from_file_system.empty();
      if (n > 1) {
        err += "inp: multiple sources specified ("
            "inp / inp_from_tab_name / inp_from_file_system) — "
            "only one allowed\n";
      }
    }

    // --- 3. Куда выводить: ровно один из двух ---
    /*{
      int n = 0;
      n += !out_to_tab_name.empty();
      n += !out_to_file_system.empty();
      if (n > 1) {
        err += "out: multiple destinations specified ("
            "out_to_tab_name / out_to_file_system) — "
            "only one allowed\n";
      }
    }*/

    // --- 4. app_mode: только "log" или "geom2i" ---
    if (app_mode != "log" && app_mode != "geom2i" && app_mode != "geom3f") {
      err += "app_mode: unknown value '" + app_mode +
          "' (expected 'log' or 'geom2i' or 'geom3f')\n";
    }

    // --- 5. epilogue_from_tab_name: если задан, но cpplike пуст — предупреждение? ---
    // Пока не ошибка: эпилог может быть и без cpplike (например, для geom2i).
    // Но если хочешь — раскомментируй:
    // if (!epilogue_from_tab_name.empty() && cpplike.empty()
    //   && cpplike_from_tab_name.empty() && cpplike_from_file_system.empty()) {
    //   err += "epilogue: epilogue_from_tab_name set but no cpplike source specified\n";
    // }
  }
};