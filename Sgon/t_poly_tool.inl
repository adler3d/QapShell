struct t_poly_tool:public t_config_2013{
  //struct t_lex{
  //  std::function<void(t_poly_tool*)> func;
  //  CharMask m;
  //};
  t_doc doc;
  static bool config_api(string&inout/*,string&fn*/,bool save){
    static const string rfn="config.cfg";
    static string fn=g_qap_poly_tool_config_path+rfn;// near grammar file
    if(save){
      return file_put_contents_v2(fn,inout);
    }
    CrutchIO IO;
    bool ok=IO.LoadFile(fn);
    if(ok){inout=IO.mem;return true;}
    fn=rfn;//in working dir
    ok=IO.LoadFile(fn);
    if(ok){inout=IO.mem;return true;}
    fn=g_qap_poly_tool_config_path2+rfn;//near app
    ok=IO.LoadFile(fn);
    if(ok){inout=IO.mem;return true;}
    return false;
  }
  static t_poly_tool&get(/*IEnvRTTI&Env*/){
    static t_poly_tool tool;
    static t_doc&doc=tool.doc;
    static QapClock clock;
    static bool first=true;
    if(first){clock.Start();/*doc.lines.reserve(2048);*/}
    if(clock.MS()<360*1000)if(!first)return tool;
    first=false;
    clock.Stop();clock.Start();
    CrutchIO IO;
    bool ok=config_api(IO.mem,false);
    if(IO.mem.find("\r")!=string::npos){
      if(IO.mem.find("\n")!=string::npos){
        IO.mem=join(split(IO.mem,"\r"),"");
      }else{
        IO.mem=join(split(IO.mem,"\r"),"\n");
      }
    }
    if(ok){t_doc tmp;doc=std::move(tmp);/*doc.lines.reserve(2048);*/}
    if(!ok){
      IO.mem.clear();
      if(doc.lines.size())QapAssert(save_obj(/*Env,*/doc,IO.mem));
      config_api(IO.mem,true);
      return tool;
    }
    clock.Stop();clock.Start();
    if(IO.mem.size()){
      string msg;
      auto r=load_obj_full(/*Env,*/doc,IO.mem,true,&msg);
      if(!r.ok)QapDebugMsg(r.msg);clock.Stop();clock.Start();
    }
    real time=clock.MS();
    clock.Stop();clock.Start();
    //doc.lines.reserve(2048);
    return tool;
  }
  void save_doc(/*IEnvRTTI&Env,const string&fn*/){
    CrutchIO IO;
    QapAssert(save_obj(/*Env,*/this->doc,IO.mem));
    config_api(IO.mem,true);
  }
public:
  t_line&find(const string&type){
    auto&arr=doc.lines;
    for(int i=0;i<arr.size();i++)
    {
      auto&ex=arr[i];
      if(ex.head==type)return ex;
    }
    arr.push_back(t_line());
    auto&back=arr.back();
    back.head=type;
    return back;
  }
  template<class TYPE>
  vector<t_item>&get_base_arr(/*IEnvRTTI&Env,*/const string&basetype,vector<TYPE>&inp,const vector<string>&types){
    auto&base=find(basetype);
    auto&arr=base.arr;
    arr.resize(1);arr.back().type="unused";
    return arr;
    #if(0)
    if(arr.size()==inp.size())return arr;
    if(arr.size()){
      if(arr.size()!=types.size())QapNoWay();
      for(auto&ex:arr){
        QapAssert(qap_includes(types,ex.type));
      }
      return arr;
    }
    QapAssert(base.arr.empty());
    arr.resize(inp.size());
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      ex.type=inp[i].info;
    }
    save_doc(/*Env,"config.cfg"*/);
    #endif
    return arr;
  }
  static int get_mass(const vector<t_item>&arr,const string&type){
    for(int i=0;i<arr.size();i++){
      auto&ex=arr[i];
      if(ex.type==type)return i;
    }
    QapAssert(false);
    return -1;
  }
public:
  struct t_point{
    int id;
    string name;
    vector<int> inp;
    vector<int> out;
    bool passed;
    int group;
  };
public:
  template<class TYPE>
  struct t_out_rec{
    const char*info;
    TAutoPtr<TYPE> object;
    int pos;
    int mass;
    t_out_rec(){pos=-1;mass=-1;}
    t_out_rec(t_out_rec&&ref){info=std::move(ref.info);object=std::move(ref.object);pos=ref.pos;mass=ref.mass;}
  };
public:
  struct t_points{
    vector<t_point> arr;
    t_point*pfind(const string&name){
      for(int i=0;i<arr.size();i++){
        auto&ex=arr[i];
        if(name==ex.name)return &ex;
      }
      return nullptr;
    }
    t_point&find(const string&name){
      for(int i=0;i<arr.size();i++){
        auto&ex=arr[i];
        if(name==ex.name)return ex;
      }
      QapAssert(false);
      return *(t_point*)nullptr;
    }
    void set_passed(bool value){
      for(int i=0;i<arr.size();i++){
        auto&ex=arr[i];
        ex.passed=value;
      }
    }
    void load_points(const vector<string>&inp){
      arr.resize(inp.size());
      for(int i=0;i<inp.size();i++){
        auto&ex=inp[i];
        auto&p=arr[i];
        p.name=ex;
        p.id=i;
        p.passed=false;
        p.group=-1;
      }
    }
    void load_edges_from_events(const vector<t_event>&events){
      for(int i=0;i<events.size();i++){
        auto&ex=events[i];
        auto*pa=pfind(ex.A.type);
        auto*pb=pfind(ex.B.type);
        if(!pa||!pb)continue;
        pa->inp.push_back(pb->id);
        pb->out.push_back(pa->id);
      }
    }
    struct t_wave{
      t_points&points;
      vector<int> prev;
      vector<int> next;
      int first_id;
      int group;
      bool result;
      void update(int id)
      {
        auto&ex=points.arr[id];
        ex.group=group;
        ex.passed=true;
        auto&arr=ex.out;
        for(int i=0;i<arr.size();i++){
          auto&id=arr[i];
          auto&ex=points.arr[id];
          QapAssert(id!=first_id);
          if(first_id==id)result=true;
          next.push_back(ex.id);
        }
      }
      void run()
      {
        points.set_passed(false);
        next.push_back(first_id);
        for(int iter=0;!next.empty();iter++)
        {
          prev=std::move(next);
          for(int i=0;i<prev.size();i++){
            auto&id=prev[i];
            auto&ex=points.arr[id];
            if(ex.passed)continue;
            update(ex.id);
          }
        }
      }
    };
    bool isCyclical(){
      t_wave wave={*this};
      wave.result=false;
      string view;view.resize(arr.size());
      for(int i=0;i<arr.size();i++){
        auto&ex=arr[i];
        for(int i=0;i<arr.size();i++){view[i]=arr[i].group<0?'N':'0'+arr[i].group;}
        if(ex.group>=0)continue;
        wave.first_id=ex.id;
        wave.group=ex.id;
        wave.run();
      }
      return wave.result;
    }
    vector<string> toList(){
      vector<string> out;
      set_passed(false);
      vector<int> heads;
      for(int i=0;i<arr.size();i++){
        auto&ex=arr[i];
        if(!ex.out.empty())continue;
        heads.push_back(ex.id);
      }
      vector<int> next;
      for(int iter=0;!heads.empty();iter++)
      {
        vector<int> next_heads;
        for(int i=0;i<heads.size();i++){
          auto&id=heads[i];
          auto&ex=arr[id];
          auto&inp=ex.inp;
          for(int i=0;i<inp.size();i++){
            auto&id=inp[i];
            auto&ex=arr[id];
            if(ex.passed)continue;
            bool found=false;
            for(int i=0;i<next_heads.size();i++)if(next_heads[i]==ex.id)found=true;
            if(found)continue;
            next_heads.push_back(ex.id);
          }
        }
        for(int i=0;i<next_heads.size();i++){
          auto&id=next_heads[i];
          auto&ex=arr[id];
          auto&out=ex.out;
          bool ok=true;
          for(int i=0;i<out.size();i++){
            auto&id=out[i];
            for(int i=0;i<next_heads.size();i++){
              if(next_heads[i]==id)ok=false;
            }
          }
          if(!ok)continue;
          next.push_back(ex.id);
        }
        for(int i=0;i<next.size();i++){
          auto&id=next[i];
          auto&ex=arr[id];
          ex.passed=true;
        }
        std::sort(heads.begin(),heads.end());
        for(int i=0;i<heads.size();i++){
          auto&id=heads[i];
          auto&ex=arr[id];
          out.push_back(ex.name);
        }
        heads=std::move(next);
      }
      return out;
    }
  };
public:
  typedef t_config_2013::t_event t_event;
  typedef t_config_2013::t_item t_item;
  static vector<string> list_apply_events(const vector<string>&arr,vector<t_event>&events){
    t_points points;
    points.load_points(arr);
    points.load_edges_from_events(events);
    bool ok=!points.isCyclical();
    QapAssert(ok);
    auto list=points.toList();
    return list;
  }
  void remake(vector<t_item>&points,vector<t_event>&events){
    vector<string> arr;
    arr.resize(points.size());
    for(int i=0;i<arr.size();i++){
      arr[i]=points[i].type;
    }
    auto out=list_apply_events(arr,events);
    QapAssert(out.size()==points.size());
    for(int i=0;i<arr.size();i++){
      points[i].type=out[i];
    }
  }
public:
  struct TypeIndex {
    unordered_map<string, int> name_to_id;
    vector<string> id_to_name;
  
    int get_id(const string& name) {
      auto it = name_to_id.find(name);
      if (it != name_to_id.end()) return it->second;
      int id = (int)id_to_name.size();
      name_to_id[name] = id;
      id_to_name.push_back(name);
      return id;
    }
  
    const string& get_name(int id) const {
      static string empty;
      if (id < 0 || id >= (int)id_to_name.size()) return empty;
      return id_to_name[id];
    }
  
    int size() const { return (int)id_to_name.size(); }
  };

  /*struct ConflictMatrix {
    // matrix[a][b]:
    //  1 - a победил b (a.pos > b.pos)
    //  -1 - b победил a (a.pos < b.pos)
    //  0 - нет данных о победе
    vector<vector<int>> matrix;
  
    // tie_matrix[a][b] = true -> была ничья (a.pos == b.pos)
    // tie_matrix[a][b] = false -> не было ничьи
    vector<vector<bool>> tie_matrix;
  
    // has_data[a][b] = true -> было событие (победа ИЛИ ничья)
    vector<vector<bool>> has_data;
  
    // Транзитивное замыкание (кэш)
    vector<vector<int>> transitive;
  
    TypeIndex& types;
    int version = 0;
  
    ConflictMatrix(TypeIndex& idx) : types(idx) {}
  
    void resize(int n) {
      if (n <= (int)matrix.size()) return;
    
      matrix.resize(n);
      tie_matrix.resize(n);
      has_data.resize(n);
      transitive.resize(n);
    
      for (int i = 0; i < n; i++) {
        matrix[i].resize(n, 0);
        tie_matrix[i].resize(n, false);
        has_data[i].resize(n, false);
        transitive[i].resize(n, 0);
      }
    }
  
    void rebuild_from_events(const vector<t_config_2013::t_event>& events) {
      int n = types.size();
      resize(n);
    
      // Очищаем
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
          matrix[i][j] = 0;
          tie_matrix[i][j] = false;
          has_data[i][j] = false;
          transitive[i][j] = 0;
        }
      }
    
      // Загружаем события
      for (auto& ev : events) {
        int a = types.get_id(ev.A.type);
        int b = types.get_id(ev.B.type);
        if (a < 0 || b < 0 || a >= n || b >= n) continue;
      
        int pos_a = atoi(ev.A.pos.c_str());
        int pos_b = atoi(ev.B.pos.c_str());
      
        // Проверяем, не было ли уже события
        if (has_data[a][b]) {
          // Уже есть - пропускаем (или логируем)
          continue;
        }
      
        has_data[a][b] = true;
        has_data[b][a] = true;
      
        int diff = pos_a - pos_b;
        if (diff == 0) {
          // Ничья
          tie_matrix[a][b] = true;
          tie_matrix[b][a] = true;
          matrix[a][b] = 0;
          matrix[b][a] = 0;
        } else if (diff > 0) {
          // a победил b
          matrix[a][b] = 1;
          matrix[b][a] = -1;
          tie_matrix[a][b] = false;
          tie_matrix[b][a] = false;
        } else {
          // b победил a
          matrix[a][b] = -1;
          matrix[b][a] = 1;
          tie_matrix[a][b] = false;
          tie_matrix[b][a] = false;
        }
      }
    
      rebuild_transitive();
      version++;
    }
  
    void rebuild_transitive() {
      int n = (int)matrix.size();
      transitive = matrix;
    
      // Флойд-Уоршелл с учётом знаков
      for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
          if (transitive[i][k] == 0) continue;
          for (int j = 0; j < n; j++) {
            if (transitive[k][j] == 0) continue;
          
            // Если оба имеют одинаковый знак
            if (transitive[i][k] > 0 && transitive[k][j] > 0) {
              if (transitive[i][j] == 0) {
                transitive[i][j] = 1;
              } else if (transitive[i][j] < 0) {
                // Противоречие! Но мы не падаем
                transitive[i][j] = 0;
              }
            } else if (transitive[i][k] < 0 && transitive[k][j] < 0) {
              if (transitive[i][j] == 0) {
                transitive[i][j] = -1;
              } else if (transitive[i][j] > 0) {
                // Противоречие! Но мы не падаем
                transitive[i][j] = 0;
              }
            }
          }
        }
      }
    }
  
    // Проверка: a побеждает b?
    bool beats(int a, int b) const {
      if (a < 0 || b < 0) return false;
      if (a >= (int)transitive.size() || b >= (int)transitive.size()) return false;
      return transitive[a][b] > 0;
    }
  
    // Проверка: была ничья?
    bool is_tie(int a, int b) const {
      if (a < 0 || b < 0) return false;
      if (a >= (int)tie_matrix.size() || b >= (int)tie_matrix.size()) return false;
      return tie_matrix[a][b];
    }
  
    // Проверка: было событие?
    bool has_event(int a, int b) const {
      if (a < 0 || b < 0) return false;
      if (a >= (int)has_data.size() || b >= (int)has_data.size()) return false;
      return has_data[a][b];
    }
  
    // Получить знак победы
    int get_sign(int a, int b) const {
      if (a < 0 || b < 0) return 0;
      if (a >= (int)matrix.size() || b >= (int)matrix.size()) return 0;
      return matrix[a][b];
    }
  
    // Добавить событие
    void add_event(int a, int b, int pos_a, int pos_b) {
      if (a == b) return;
    
      int n = max(a, b) + 1;
      if (n > (int)matrix.size()) resize(n);
    
      if (has_data[a][b]) {
        // Уже есть событие
        int diff = pos_a - pos_b;
        int sign = (diff > 0) ? 1 : (diff < 0) ? -1 : 0;
      
        if (sign == 0) {
          // Ничья
          if (!tie_matrix[a][b]) {
            // Ничья + победа в истории -> WARNING
            tie_matrix[a][b] = true;
            tie_matrix[b][a] = true;
            matrix[a][b] = 0;
            matrix[b][a] = 0;
            rebuild_transitive();
            version++;
          }
          return;
        }
      
        // Победа
        if (matrix[a][b] != 0 && matrix[a][b] != sign) {
          // ПЕРЕИГРЫВАНИЕ - легально!
          matrix[a][b] = sign;
          matrix[b][a] = -sign;
          rebuild_transitive();
          version++;
        }
        return;
      }
    
      // Новое событие
      has_data[a][b] = true;
      has_data[b][a] = true;
    
      int diff = pos_a - pos_b;
      if (diff == 0) {
        // Ничья
        tie_matrix[a][b] = true;
        tie_matrix[b][a] = true;
        matrix[a][b] = 0;
        matrix[b][a] = 0;
      } else if (diff > 0) {
        matrix[a][b] = 1;
        matrix[b][a] = -1;
        tie_matrix[a][b] = false;
        tie_matrix[b][a] = false;
      } else {
        matrix[a][b] = -1;
        matrix[b][a] = 1;
        tie_matrix[a][b] = false;
        tie_matrix[b][a] = false;
      }
    
      rebuild_transitive();
      version++;
    }
  
    // Найти победителей среди кандидатов
    vector<int> find_winners(const vector<int>& candidates) const {
      vector<int> winners;
    
      for (int i = 0; i < (int)candidates.size(); i++) {
        bool is_winner = true;
        int a = candidates[i];
      
        for (int j = 0; j < (int)candidates.size(); j++) {
          if (i == j) continue;
          int b = candidates[j];
        
          // Если b побеждает a - a не победитель
          if (beats(b, a)) {
            is_winner = false;
            break;
          }
        }
      
        if (is_winner) {
          winners.push_back(a);
        }
      }
    
      return winners;
    }
  
    // Проверка: есть ли цикл и ничья одновременно?
    bool has_cycle_and_tie() const {
      int n = (int)matrix.size();
      for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
          // Есть цикл (переигрывание)
          if (matrix[i][j] != 0 && matrix[j][i] != 0) {
            // И при этом была ничья
            if (tie_matrix[i][j]) {
              return true; // ОШИБКА!
            }
          }
        }
      }
      return false;
    }
  };*/

  struct ConflictMatrix {
    // m[a][b]:
    //  '0' - нет данных
    //  'T' - a > b (top win)
    //  'L' - b > a (low win) 
    //  'D' - a == b (draw)
    //  't' - a > b + draw
    //  'l' - b > a + draw
    //  'M' - a > b и b > a (mixed/cycle)
    //  'E' - a > b и b > a + draw (ERROR!)
    vector<vector<char>> m;
  
    // beats_cache[a][b] = true -> a побеждает b (с учётом транзитивности)
    // beats_cache[a][b] = false -> a НЕ побеждает b
    vector<vector<bool>> beats_cache;
  
    // tie_cache[a][b] = true -> была ничья
    // tie_cache[a][b] = false -> не было ничьи
    vector<vector<bool>> tie_cache;
  
    // cycle_cache[a][b] = true -> есть цикл (переигрывание)
    // cycle_cache[a][b] = false -> нет цикла
    vector<vector<bool>> cycle_cache;
  
    // error_cache[a][b] = true -> есть ошибка (цикл + ничья)
    // error_cache[a][b] = false -> нет ошибки
    vector<vector<bool>> error_cache;
  
    // has_event_cache[a][b] = true -> было событие
    // has_event_cache[a][b] = false -> не было события
    vector<vector<bool>> has_event_cache;
  
    // winner_cache[a][b] = 1 -> a победил b
    // winner_cache[a][b] = -1 -> b победил a
    // winner_cache[a][b] = 0 -> нет победы
    vector<vector<int>> winner_cache;
  
    TypeIndex& types;
    int version = 0;
    int cache_version = -1;
  
    ConflictMatrix(TypeIndex& idx) : types(idx) {}
  
    void resize(int n) {
      if (n <= (int)m.size()) return;
    
      m.resize(n);
      beats_cache.resize(n);
      tie_cache.resize(n);
      cycle_cache.resize(n);
      error_cache.resize(n);
      has_event_cache.resize(n);
      winner_cache.resize(n);
    
      for (int i = 0; i < n; i++) {
        m[i].resize(n, '0');
        beats_cache[i].resize(n, false);
        tie_cache[i].resize(n, false);
        cycle_cache[i].resize(n, false);
        error_cache[i].resize(n, false);
        has_event_cache[i].resize(n, false);
        winner_cache[i].resize(n, 0);
      }
    
      cache_version = -1; // инвалидируем кэш
    }
  
    void rebuild_cache() {
      int n = (int)m.size();
    
      // Очищаем кэши
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
          beats_cache[i][j] = false;
          tie_cache[i][j] = false;
          cycle_cache[i][j] = false;
          error_cache[i][j] = false;
          has_event_cache[i][j] = false;
          winner_cache[i][j] = 0;
        }
      }
    
      // 1. Заполняем прямые отношения из матрицы
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
          char c = m[i][j];
        
          if (c != '0') {
            has_event_cache[i][j] = true;
          }
        
          switch (c) {
            case 'T': case 't': case 'M': case 'E':
              beats_cache[i][j] = true;
              winner_cache[i][j] = 1;
              break;
            case 'L': case 'l':
              // L хранится в m[j][i] как 'L'
              // Здесь i - победитель, j - проигравший
              beats_cache[i][j] = true;
              winner_cache[i][j] = 1;
              break;
            default: break;
          }
        
          if (c == 'D' || c == 't' || c == 'l' || c == 'E') {
            tie_cache[i][j] = true;
            tie_cache[j][i] = true;
          }
        
          if (c == 'M' || c == 'E') {
            cycle_cache[i][j] = true;
            cycle_cache[j][i] = true;
          }
        
          if (c == 'E') {
            error_cache[i][j] = true;
            error_cache[j][i] = true;
          }
        }
      }
    
      // 2. Транзитивное замыкание для beats (Флойд-Уоршелл)
      for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
          if (!beats_cache[i][k]) continue;
          for (int j = 0; j < n; j++) {
            if (beats_cache[k][j]) {
              beats_cache[i][j] = true;
              if (winner_cache[i][j] == 0) {
                winner_cache[i][j] = 1;
              }
            }
          }
        }
      }
    
      // 3. Проверяем циклы после транзитивного замыкания
      for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
          if (beats_cache[i][j] && beats_cache[j][i]) {
            cycle_cache[i][j] = true;
            cycle_cache[j][i] = true;
          }
        }
      }
    
      // 4. Проверяем ошибки: цикл + ничья
      for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
          if (cycle_cache[i][j] && tie_cache[i][j]) {
            error_cache[i][j] = true;
            error_cache[j][i] = true;
          }
        }
      }
    
      cache_version = version;
    }
  
    void ensure_cache() {
      if (cache_version != version) {
        rebuild_cache();
      }
    }
    void rebuild_from_events(const vector<t_config_2013::t_event>& events) {
      int n = types.size();
      resize(n);
    
      // Очищаем
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
          m[i][j] = '0';
        }
      }
    
      // Загружаем события
      for (auto& ev : events) {
        int a = types.get_id(ev.A.type);
        int b = types.get_id(ev.B.type);
        if (a < 0 || b < 0 || a >= n || b >= n) continue;
      
        int pos_a = atoi(ev.A.pos.c_str());
        int pos_b = atoi(ev.B.pos.c_str());
      
        add_event(a, b, pos_a, pos_b);
      }
    
      version++;
      cache_version = -1;
      ensure_cache();
    }
  
    void add_event(int a, int b, int pos_a, int pos_b) {
      if (a == b) return;
      if (a < 0 || b < 0) return;
    
      int n = max(a, b) + 1;
      if (n > (int)m.size()) resize(n);
    
      int diff = pos_a - pos_b;
      char cur = m[a][b];
    
      // НИЧЬЯ
      if (diff == 0) {
        switch (cur) {
          case '0': m[a][b] = 'D'; break;
          case 'T': m[a][b] = 't'; break;
          case 'L': m[a][b] = 'l'; break;
          case 'M': m[a][b] = 'E'; break;
          default: break;
        }
        m[b][a] = m[a][b];
        version++;
        cache_version = -1;
        ensure_cache();
        return;
      }
    
      // ПОБЕДА a > b
      if (diff > 0) {
        switch (cur) {
          case '0': m[a][b] = 'T'; break;
          case 'D': m[a][b] = 't'; break;
          case 'L': m[a][b] = 'M'; break;
          case 'l': m[a][b] = 'E'; break;
          default: break;
        }
        version++;
        cache_version = -1;
        ensure_cache();
        return;
      }
    
      // ПОБЕДА b > a
      if (diff < 0) {
        char rev = m[b][a];
        switch (rev) {
          case '0': m[b][a] = 'L'; break;
          case 'D': m[b][a] = 'l'; break;
          case 'T': m[b][a] = 'M'; break;
          case 't': m[b][a] = 'E'; break;
          default: break;
        }
        version++;
        cache_version = -1;
        ensure_cache();
        return;
      }
    }

    bool has_event(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)has_event_cache.size() || b >= (int)has_event_cache.size()) return false;
      return has_event_cache[a][b];
    }
  
    bool beats(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)beats_cache.size() || b >= (int)beats_cache.size()) return false;
      return beats_cache[a][b];
    }
  
    bool is_tie(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)tie_cache.size() || b >= (int)tie_cache.size()) return false;
      return tie_cache[a][b];
    }
  
    bool is_cycle(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)cycle_cache.size() || b >= (int)cycle_cache.size()) return false;
      return cycle_cache[a][b];
    }
  
    bool has_error(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)error_cache.size() || b >= (int)error_cache.size()) return false;
      return error_cache[a][b];
    }
  
    int get_winner(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return 0;
      if (a >= (int)winner_cache.size() || b >= (int)winner_cache.size()) return 0;
      return winner_cache[a][b]; // 1 = a, -1 = b, 0 = нет
    }
  
    char get_state(int a, int b) {
      if (a < 0 || b < 0) return '0';
      if (a >= (int)m.size() || b >= (int)m.size()) return '0';
      return m[a][b];
    }
  
      bool has_any_error() {
      ensure_cache();
      for (int i = 0; i < (int)error_cache.size(); i++) {
      for (int j = 0; j < (int)error_cache.size(); j++) {
        if (error_cache[i][j]) return true;
      }
      }
      return false;
    }
  
    // ТОЛЬКО ПОБЕДА (без ничьей и циклов)
    bool has_win_only(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)m.size() || b >= (int)m.size()) return false;
      char c = m[a][b];
      return c == 'T'; // только победа, без ничьей и циклов
    }
  
    // ПОБЕДА ЛЮБАЯ (включая ничью и циклы)
    bool has_any_win(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)beats_cache.size() || b >= (int)beats_cache.size()) return false;
      return beats_cache[a][b];
    }
  
    // НИЧЬЯ (любая, включая циклы)
    bool has_any_tie(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)tie_cache.size() || b >= (int)tie_cache.size()) return false;
      return tie_cache[a][b];
    }
  
    // ТОЛЬКО НИЧЬЯ (без побед)
    bool has_tie_only(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)m.size() || b >= (int)m.size()) return false;
      char c = m[a][b];
      return c == 'D'; // только ничья
    }
  
    // ЦИКЛ (переигрывание)
    bool has_cycle(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return false;
      if (a >= (int)cycle_cache.size() || b >= (int)cycle_cache.size()) return false;
      return cycle_cache[a][b];
    }
    
    // ПОЛНОЕ СОСТОЯНИЕ (одним методом)
    int get_state_id(int a, int b) {
      ensure_cache();
      if (a < 0 || b < 0) return 0;
      if (a >= (int)m.size() || b >= (int)m.size()) return 0;
      char c = m[a][b];
      switch (c) {
        case '0': return 0; // нет данных
        case 'T': return 1; // a > b
        case 'L': return 2; // b > a
        case 'D': return 3; // a == b
        case 't': return 4; // a > b + ничья
        case 'l': return 5; // b > a + ничья
        case 'M': return 6; // цикл
        case 'E': return 7; // ошибка
        default: return 0;
      }
    }
    vector<int> find_winners(const vector<int>& candidates) {
      ensure_cache();
      vector<int> winners;
    
      for (int i = 0; i < (int)candidates.size(); i++) {
        bool is_winner = true;
        int a = candidates[i];
      
        for (int j = 0; j < (int)candidates.size(); j++) {
          if (i == j) continue;
          int b = candidates[j];
        
          // Если b побеждает a - a не победитель
          if (beats(b, a)) {
            is_winner = false;
            break;
          }
        }
      
        if (is_winner) {
          winners.push_back(a);
        }
      }
    
      return winners;
    }
  
    int get_version() const { return version; }
  };

  template<size_t N=8>
  struct BitCacheN {
    static constexpr uint8_t S_EMPTY = 0;
    static constexpr uint8_t S_AB  = 1;
    static constexpr uint8_t S_BA  = 2;
    static constexpr uint8_t S_TIE  = 3;
    static constexpr uint8_t S_TIEAB = 4;
    static constexpr uint8_t S_TIEBA = 5;
    static constexpr uint8_t S_CYCLE = 6;
    static constexpr uint8_t S_ERROR = 7;

    // ═══════════════════════════════════════════════════════════════
    // ВСТРОЕННАЯ ПАМЯТЬ ДЛЯ 3 ЛЕКСЕРОВ
    // ═══════════════════════════════════════════════════════════════
    std::array<uint8_t, N*N> small{};
    bool use_small = true;

    // ═══════════════════════════════════════════════════════════════
    // ПЛОСКИЙ ВЕКТОР ДЛЯ N+ ЛЕКСЕРОВ
    // ═══════════════════════════════════════════════════════════════
    std::vector<uint8_t> flat;
    int flat_size = 0;

    std::vector<uint8_t> error_row;
    int error_rows = 0;

    // ═══════════════════════════════════════════════════════════════
    // ПЕРЕЕЗД: small - flat
    // ═══════════════════════════════════════════════════════════════

    void migrate_to_flat(int new_size) {
      if (!use_small) return;
      if (new_size <= N) return;

      flat_size = new_size;
      flat.assign(new_size * new_size, S_EMPTY);

      for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
          flat[i * new_size + j] = small[i * N + j];
        }
      }

      small.fill(S_EMPTY);
      use_small = false;

      // ИНИЦИАЛИЗИРУЕМ error_row!
      error_row.resize(new_size, 0);
    }

    // ═══════════════════════════════════════════════════════════════
    // ДОСТУП К ЯЧЕЙКЕ
    // ═══════════════════════════════════════════════════════════════

    inline uint8_t& cell(int a, int b) {
      int n = std::max(a, b) + 1;

      if (use_small) {
        if (n > N) {
          migrate_to_flat(n);
          return flat[a * flat_size + b];
        }
        return small[a * N + b];
      } else {
        if (n > flat_size) {
          int old_size = flat_size;
          std::vector<uint8_t> new_flat(n * n, S_EMPTY);
          for (int i = 0; i < old_size; i++) {
            for (int j = 0; j < old_size; j++) {
              new_flat[i * n + j] = flat[i * old_size + j];
            }
          }
          flat = std::move(new_flat);
          flat_size = n;
          error_row.resize(n, 0);
        }
        return flat[a * flat_size + b];
      }
    }

    inline uint8_t cell_read(int a, int b) const {
      int n = std::max(a, b) + 1;

      if (use_small) {
        if (a >= N || b >= N) return S_EMPTY;
        return small[a * N + b];
      } else {
        if (a >= flat_size || b >= flat_size) return S_EMPTY;
        return flat[a * flat_size + b];
      }
    }

    // ═══════════════════════════════════════════════════════════════
    // MARK ERROR (с проверкой размера)
    // ═══════════════════════════════════════════════════════════════

    inline void mark_error(int a, int b) {
      uint8_t& s = cell(a, b);
      if (s != S_ERROR) {
        s = S_ERROR;
        // ПРОВЕРЯЕМ РАЗМЕР error_row!
        if (a >= (int)error_row.size()) {
          error_row.resize(a + 1, 0);
        }
        if (!error_row[a]) {
          error_row[a] = 1;
          ++error_rows;
        }
      }

      uint8_t& rs = cell(b, a);
      if (rs != S_ERROR) {
        rs = S_ERROR;
        if (b >= (int)error_row.size()) {
          error_row.resize(b + 1, 0);
        }
        if (!error_row[b]) {
          error_row[b] = 1;
          ++error_rows;
        }
      }
    }

    // ═══════════════════════════════════════════════════════════════
    // ADD EVENT
    // ═══════════════════════════════════════════════════════════════

    bool add_event(int a, int b, int pos_a, int pos_b) {
      //cout<<"add_event "<<a<<" "<<b<<" "<<pos_a<<" "<<pos_b<<endl;
      uint8_t& s = cell(a, b);
      uint8_t& rs = cell(b, a);

      // Запоминаем исходное состояние
      uint8_t old_s = s;
      uint8_t old_rs = rs;

      int diff = pos_a - pos_b;

      if (diff == 0) {
        switch (s) {
          case S_EMPTY: s = rs = S_TIE; break;
          case S_AB:  s = rs = S_TIEAB; break;
          case S_BA:  s = rs = S_TIEBA; break;
          case S_CYCLE: mark_error(a, b); break;
          default: break;
        }
      } else if (diff > 0) {
        switch (s) {
          case S_EMPTY: s = S_AB; break;
          case S_BA:  s = rs = S_CYCLE; break;
          case S_TIE:  s = S_TIEAB; rs = S_TIEAB; break;
          case S_TIEBA: mark_error(a, b); break;
          default: break;
        }
      } else {
        switch (s) {
          case S_EMPTY: s = S_BA; break;
          case S_AB:  s = rs = S_CYCLE; break;
          case S_TIE:  s = S_TIEBA; rs = S_TIEBA; break;
          case S_TIEAB: mark_error(a, b); break;
          default: break;
        }
      }

      // Если состояние не изменилось — это дубль!
      return (s != old_s || rs != old_rs);
    }

    // ═══════════════════════════════════════════════════════════════
    // ПРОВЕРКИ
    // ═══════════════════════════════════════════════════════════════

    bool has_error(int id) const {
      return id < (int)error_row.size() && error_row[id];
    }

    bool has_any_error() const {
      return error_rows != 0;
    }

    int get_single_error_id() const {
      for (int i = 0; i < (int)error_row.size(); ++i)
        if (error_row[i])
          return i;
      return -1;
    }

    uint8_t get_state(int a, int b) const {
      return cell_read(a, b);
    }
  };

public:
  template<class TYPE>
  struct go_poly{
    vector<t_out_rec<TYPE>>&out_arr;
    i_dev&dev;
    TAutoPtr<TYPE>&ref;
    t_fallback&scope;
    int&count;
    int&first_id;
    const string&strbasetype;
    //IEnvRTTI&Env;
    struct t_lex{
      const char*pname=nullptr;
      std::function<void(typename TYPE::t_poly_impl*)> func;
      CharMask m;
    };/*
    struct ConflictCache {
      // Кэш отношений: type1 -> set<type2> (type1 побеждает type2)
      unordered_map<string, unordered_set<string>> beats_cache;
      // Кэш цикличности: (type1, type2) -> bool
      unordered_map<string, unordered_map<string, bool>> cyclic_cache;
      // Версия базы (инкрементится при изменении)
      size_t cache_version = 0;
      size_t db_version = 0;
      void rebuild(const vector<t_event>& events) {
        beats_cache.clear();
        cyclic_cache.clear();
    
        // Строим отношение "побеждает"
        for (auto& ev : events) {
          beats_cache[ev.A.type].insert(ev.B.type);
        }
    
        // Строим кэш цикличности для всех пар
        for (auto& ev : events) {
          string a = ev.A.type;
          string b = ev.B.type;
      
          // Проверяем, есть ли обратное отношение
          if (beats_cache[b].count(a)) {
            cyclic_cache[a][b] = true;
            cyclic_cache[b][a] = true;
          } else {
            // Если нет обратного — не циклично
            cyclic_cache[a][b] = false;
            cyclic_cache[b][a] = false;
          }
        }
    
        db_version++;
        cache_version = db_version;
      }
  
      bool has_cyclic_dependency(const string& a, const string& b) {
        // Проверяем актуальность кэша
        if (cache_version != db_version) {
          rebuild(get_events()); // перестраиваем
        }
    
        // O(1) проверка!
        auto it = cyclic_cache.find(a);
        if (it == cyclic_cache.end()) {
          return false; // нет информации
        }
    
        auto it2 = it->second.find(b);
        if (it2 == it->second.end()) {
          return false; // нет информации
        }
    
        return it2->second;
      }
  
      bool is_new_conflict(const string& a, const string& b) {
        if (cache_version != db_version) {
          rebuild(get_events());
        }
    
        // Проверяем, есть ли отношение a > b
        auto it = beats_cache.find(a);
        if (it == beats_cache.end()) {
          return true; // нет информации — новый конфликт
        }
    
        return it->second.count(b) == 0;
      }
  
      // Добавление нового события в кэш (без перестроения)
      void add_event(const string& winner, const string& loser) {
        // Добавляем в кэш
        beats_cache[winner].insert(loser);
    
        // Проверяем, не стало ли циклично
        if (beats_cache[loser].count(winner)) {
          cyclic_cache[winner][loser] = true;
          cyclic_cache[loser][winner] = true;
        } else {
          cyclic_cache[winner][loser] = false;
          cyclic_cache[loser][winner] = false;
        }
    
        db_version++;
      }
    };*/
    template<class T>
    void go_for(){
      t_fallback scope(dev,__FUNCTION__);
      T tmp;
      scope.ok=tmp.go(dev);
      t_out_rec<TYPE> rec;
      static const string strtype=T::ProxySys$$::GetFullName();
      rec.info=strtype.c_str();
      if(scope.ok)
      {
        rec.object=make_unique<T>(std::move(tmp));
        //auto*p=rec.object.get();
        //*p=std::move(tmp);
        if(!count)first_id=out_arr.size();
        count++;
      }
      dev.getPos(rec.pos);
      out_arr.push_back(std::move(rec));
      scope.ok=false;
    }
    // ═══════════════════════════════════════════════════════════════
    // ОБНОВЛЕНИЕ КЭША ПРИ КОНФЛИКТЕ
    // ═══════════════════════════════════════════════════════════════
    static bool update_error_cache(BitCacheN<8>&error_cache,TypeIndex*type_index_ptr,int winner_id, int loser_id, int winner_pos, int loser_pos) {
      // Добавляем событие в кэш
      bool need_swap=winner_id>loser_id;
      if(need_swap){swap(winner_id,loser_id);swap(winner_pos,loser_pos);}
      auto r=error_cache.add_event(winner_id, loser_id, winner_pos, loser_pos);
    
      // Если появилась ошибка — логируем с именами!
      if (error_cache.has_any_error()) {
        string msg = "CRITICAL: Grammar error detected!\n";
        msg += " Conflict between lexers resulted in ERROR state (cycle + tie)\n";
        msg += " winner_pos="+to_string(winner_pos)+" loser_pos"+to_string(loser_pos)+"\n";
        msg += " Affected lexers:\n";
      
        // Проходим по всем ID с ошибкой и выводим читаемые имена
        for (int i = 0; i < (int)error_cache.error_row.size(); i++) {
          if (error_cache.error_row[i]) {
            string name = type_index_ptr ? type_index_ptr->get_name(i) : ("lexer_" + to_string(i));
            msg += "  - " + name + " (id=" + to_string(i) + ")\n";
          }
        }
      
        QapDebugMsg(msg);
      }
      return r;
    }
    bool has_grammar_error() const {
      return error_cache.has_any_error();
    }
    bool has_grammar_error(int id) const {
      return error_cache.has_error(id);
    }
    template<size_t N=0>
    void main(array<t_lex,N>*plexs=nullptr)
    {
      typedef t_poly_tool::t_out_rec<TYPE> t_out_rec;
      if(!count){scope.ok=false;return;}
      auto use=[this](t_out_rec&ex){
        QapAssert(ex.object);
        ref=std::move(ex.object);
        dev.setPos(ex.pos);
        scope.ok=true;
      };
      if(count==1)
      {
        auto&ex=out_arr[first_id];
        use(ex);
        return;
      }
      #ifndef QAP_POLY_TOOL_DEBUG
      auto id=QAP_MINVAL_ID_OF_VEC(out_arr,-ex.pos);
      use(out_arr[id]);
      return;
      #endif
      auto& tool = t_poly_tool::get();
      static vector<string> types;
      if(types.empty()&&plexs){
        for(auto&ex:*plexs)types.push_back(ex.pname);
      }
      auto&arr=tool.get_base_arr(/*Env,*/strbasetype,out_arr,types);
      /*vector<t_out_rec> out;
      for (int i = 0; i < out_arr.size(); i++) {
        auto& ex = out_arr[i];
        if (!ex.object) continue;
        out.push_back(std::move(ex));
      }
    
      if (out.empty()) {
        scope.ok = false;
        return;
      }
    
      if (out.size() == 1) {
        use(out[0]);
        return;
      }
    
      // 2. Получаем индексы типов
      auto& base = tool.find(strbasetype);
      auto& events = base.events;
    
      static TypeIndex type_index;
      static ConflictMatrix matrix(type_index);
    
      // 3. Преобразуем строки в индексы
      vector<int> ids;
      for (auto& ex : out) {
        ids.push_back(type_index.get_id(ex.info));
      }
    
      // 4. Размер матрицы
      int max_id = type_index.id_to_name.size();
    
      // 5. Строим матрицу из событий (если еще не построена)
      if ((events.size() > 0 && matrix.transitive.empty())||matrix.matrix.size() != max_id) {
        for (auto& ev : events) {
          int a = type_index.get_id(ev.A.type);
          int b = type_index.get_id(ev.B.type);
        }
        max_id = type_index.id_to_name.size();
        if (matrix.matrix.size() < max_id) {
          matrix.resize(max_id);
        }
        for (auto& ev : events) {
          int a = type_index.get_id(ev.A.type);
          int b = type_index.get_id(ev.B.type);
          matrix.add_event(a, b);
        }
      }
      int max_pos = out[0].pos;
      for (int i = 1; i < out.size(); i++) {
        if (out[i].pos > max_pos) {
          max_pos = out[i].pos;
        }
      }
      vector<int> top_candidates;
      for (int i = 0; i < out.size(); i++) {
        if (out[i].pos == max_pos) {
          top_candidates.push_back(i);
        }
      }
      int winner_idx = -1;
      if(top_candidates.size()==1){
        winner_idx=top_candidates[0];
      }else{
        // Проверяем историю: есть ли среди них явный победитель?
        vector<int> candidates_ids;
        for (int idx : top_candidates) {
          candidates_ids.push_back(ids[idx]);
        }
      
        // Находим тех, кто побеждает всех остальных
        vector<int> winners = matrix.find_winners(candidates_ids);
      
        if (winners.size() == 1) {
          // Есть явный победитель из истории
          int winner_id = winners[0];
          for (int idx : top_candidates) {
            if (ids[idx] == winner_id) {
              winner_idx = idx;
              break;
            }
          }
        } else if (winners.size() > 1) {
          // Несколько победителей - проверяем на циклы
          bool has_cycle = false;
          for (int i = 0; i < winners.size(); i++) {
            for (int j = i + 1; j < winners.size(); j++) {
              if (matrix.cyclic(winners[i], winners[j])) {
                has_cycle = true;
                break;
              }
            }
            if (has_cycle) break;
          }
        
          if (has_cycle) {
            // Циклы - ошибка грамматики
            string msg = "CRITICAL: Cyclic dependency between winners!\n";
            for (int w : winners) {
              msg += " - " + type_index.get_name(w) + "\n";
            }
            msg += "Please fix grammar!\n";
            QapDebugMsg(msg);
          }
        
          // Выбираем первого (по индексу)
          winner_idx = top_candidates[0];
        } else {
          string msg = "CRITICAL: Multiple candidates with same position, but no history!\n";
          for (int idx : top_candidates) {
            msg += " - " + string(out[idx].info) + " (pos: " + to_string(out[idx].pos) + ")\n";
          }
          msg += "Please fix grammar: add conflicts to history or use go_diff to exclude conflicts!\n";
          QapDebugMsg(msg);
        
          // Выбираем первого (по индексу) как fallback
          winner_idx = top_candidates[0];
        }
      }
    
      // 10. Победитель найден
      int winner_id = ids[winner_idx];
      auto& winner = out[winner_idx];
    
      // 11. Находим всех лузеров (все остальные)
      vector<int> losers;
      vector<int> loser_ids;
      for (int i = 0; i < out.size(); i++) {
        if (i == winner_idx) continue;
        losers.push_back(i);
        loser_ids.push_back(ids[i]);
      }
    
      // 12. Добавляем события: победитель побеждает всех лузеров
      vector<pair<int, int>> new_events;
      for (int loser_id : loser_ids) {
        if (!matrix.beats(winner_id, loser_id)) {
          new_events.push_back({winner_id, loser_id});
          matrix.add_event(winner_id, loser_id);
        }
      }
    
      // 13. Сохраняем события в базу
      if (!new_events.empty()) {
        for (auto& ev : new_events) {
          events.push_back(t_config_2013::t_event());
          auto& back = events.back();
          back.time = cur_date_str();
          back.A.pos = to_string(winner.pos);
          back.A.type = type_index.get_name(ev.first);
          int loser_out_idx = -1;
          for (int i = 0; i < out.size(); i++) {
            if (ids[i] == ev.second) {
              loser_out_idx = i;
              break;
            }
          }
          if(loser_out_idx<0)QapNoWay();
          back.B.pos = to_string(loser_out_idx<0?0:out[loser_out_idx].pos);
          back.B.type = type_index.get_name(ev.second);
        }
      
        matrix.rebuild_transitive();
        tool.remake(base.arr, events);
        tool.save_doc();
      }
    
      // 14. Выбираем победителя
      use(out[winner_idx]);*/

      // 1. Собираем все альтернативы, которые подошли
      vector<t_out_rec> out;
      for (int i = 0; i < (int)out_arr.size(); i++) {
        auto& ex = out_arr[i];
        if (!ex.object) continue;
        out.push_back(std::move(ex));
      }
    
      if (out.empty()) {
        scope.ok = false;
        return;
      }
    
      if (out.size() == 1) {
        use(out[0]);
        return;
      }
      auto& base = tool.find(strbasetype);
      auto& events = base.events;
    
      static TypeIndex type_index;
      static ConflictMatrix matrix(type_index);
      static BitCacheN<8> error_cache;
      // 3. Преобразуем строки в индексы
      vector<int> ids;
      for (auto& ex : out) {
        ids.push_back(type_index.get_id(ex.info));
      }
    
      // 4. Размер матрицы
      int max_id = type_index.id_to_name.size();
    
      // 5. Строим матрицу из событий (если еще не построена)
      if ((events.size() > 0 && !matrix.version)) {
        for (auto& ev : events) {
          int a = type_index.get_id(ev.A.type);
          int b = type_index.get_id(ev.B.type);
          auto r=update_error_cache(error_cache,&type_index,a,b,stoi(ev.A.pos),stoi(ev.B.pos));
          //QapAssert(!update_error_cache(error_cache,&type_index,a,b,stoi(ev.A.pos),stoi(ev.B.pos)));
          //QapAssert(!update_error_cache(error_cache,&type_index,b,a,stoi(ev.B.pos),stoi(ev.A.pos)));
        }
        max_id = type_index.id_to_name.size();
        //if (matrix.beats_cache.size() < max_id) {
        //  matrix.resize(max_id);
        //}
        //matrix.rebuild_from_events(events);
        matrix.version++;
      }
    
      // 6. Группируем кандидатов по позиции
      int max_pos = out[0].pos;
      for (int i = 1; i < (int)out.size(); i++) {
        if (out[i].pos > max_pos) {
          max_pos = out[i].pos;
        }
      }
    
      // 7. Кандидаты с максимальной позицией
      vector<int> top_candidates;
      for (int i = 0; i < (int)out.size(); i++) {
        if (out[i].pos == max_pos) {
          top_candidates.push_back(i);
        }
      }
      int winner_idx = top_candidates[0];
    
      int winner_id = ids[winner_idx];
      auto& winner = out[winner_idx];
      size_t news=0;
      for (int i = 0; i < (int)out.size(); i++) {
        if (i == winner_idx) continue;
        auto loser_id=ids[i];auto loser_pos=out[i].pos;
        auto ok=update_error_cache(error_cache,&type_index,winner_id, loser_id, winner.pos, loser_pos);
        if(!ok)continue;
        events.push_back(t_config_2013::t_event());
        auto& back = events.back();
        back.time = cur_date_str();
        back.A.pos = to_string(winner.pos);
        back.A.type = type_index.get_name(winner_id);
        back.B.pos = to_string(loser_pos);
        back.B.type = type_index.get_name(loser_id);
        news++;
      }
    
      // 11. Сохраняем события в базу
      if (news) {
        tool.remake(base.arr, events);
        tool.save_doc();
      }
    
      // 12. Выбираем победителя
      use(out[winner_idx]);
    /*
      int winner_idx = -1;
    
      // 8. Если один кандидат
      if (top_candidates.size() == 1) {
        winner_idx = top_candidates[0];
      }
      // 9. Если несколько кандидатов с одинаковой позицией
      else {
        vector<int> candidates_ids;
        for (int idx : top_candidates) {
          candidates_ids.push_back(ids[idx]);
        }
      
        // Проверяем, была ли ничья в истории
        bool has_tie_in_history = false;
        for (int i = 0; i < (int)candidates_ids.size(); i++) {
          for (int j = i + 1; j < (int)candidates_ids.size(); j++) {
            if (matrix.is_tie(candidates_ids[i], candidates_ids[j])) {
              has_tie_in_history = true;
              break;
            }
          }
          if (has_tie_in_history) break;
        }
      
        if (has_tie_in_history) {
          // В истории была ничья - это легально!
          winner_idx = top_candidates[0];
        } else {
          // Ищем победителя в истории
          vector<int> winners = matrix.find_winners(candidates_ids);
        
          if (winners.size() == 1) {
            int winner_id = winners[0];
            for (int idx : top_candidates) {
              if (ids[idx] == winner_id) {
                winner_idx = idx;
                break;
              }
            }
          } else if (winners.size() > 1) {
            // Несколько победителей - проверяем на циклы
            bool has_cycle = false;
            for (int i = 0; i < (int)winners.size(); i++) {
              for (int j = i + 1; j < (int)winners.size(); j++) {
                if (matrix.beats(winners[i], winners[j]) && 
                  matrix.beats(winners[j], winners[i])) {
                  has_cycle = true;
                  break;
                }
              }
              if (has_cycle) break;
            }
          
            if (has_cycle) {
              // Цикл + равенство = ОШИБКА!
              string msg = "CRITICAL: Cyclic dependency between winners with equal position!\n";
              for (int w : winners) {
                msg += " - " + type_index.get_name(w) + "\n";
              }
              msg += "Please fix grammar!\n";
              QapDebugMsg(msg);
            }
          
            winner_idx = top_candidates[0]; // fallback
          } else {
            // НЕТ ИСТОРИИ - ОШИБКА!
            string msg = "CRITICAL: Multiple candidates with same position, but no history!\n";
            for (int idx : top_candidates) {
              msg += " - " + string(out[idx].info) + " (pos: " + to_string(out[idx].pos) + ")\n";
            }
            msg += "Please fix grammar!\n";
            QapDebugMsg(msg);
          
            winner_idx = top_candidates[0]; // fallback
          }
        }
      }
    
      // 10. Победитель найден
      if (winner_idx == -1) {
        winner_idx = 0; // fallback
      }
    
      int winner_id = ids[winner_idx];
      auto& winner = out[winner_idx];
    
      // 11. Находим всех лузеров
      vector<int> loser_ids;
      for (int i = 0; i < (int)out.size(); i++) {
        if (i == winner_idx) continue;
        loser_ids.push_back(ids[i]);
      }
    
      // 12. Добавляем события: победитель побеждает всех лузеров
      vector<pair<int, int>> new_events;
      for (int loser_id : loser_ids) {
        if (!matrix.has_event(winner_id, loser_id)) {
          // Находим позицию лузера
          int loser_pos = 0;
          for (int i = 0; i < (int)out.size(); i++) {
            if (ids[i] == loser_id) {
              loser_pos = out[i].pos;
              break;
            }
          }
          matrix.add_event(winner_id, loser_id, winner.pos, loser_pos);
          new_events.push_back({winner_id, loser_id});
        }
      }
    
      // 13. Сохраняем события в базу
      if (!new_events.empty()) {
        for (auto& ev : new_events) {
          events.push_back(t_config_2013::t_event());
          auto& back = events.back();
          back.time = cur_date_str();
          back.A.pos = to_string(winner.pos);
          back.A.type = type_index.get_name(ev.first);
        
          // Находим лузера в out
          int loser_pos = 0;
          for (int i = 0; i < (int)out.size(); i++) {
            if (ids[i] == ev.second) {
              loser_pos = out[i].pos;
              break;
            }
          }
          back.B.pos = to_string(loser_pos);
          back.B.type = type_index.get_name(ev.second);
        }
      
        tool.remake(base.arr, events);
        tool.save_doc();
      }
    
      // 14. Выбираем победителя
      use(out[winner_idx]);*/
      #if(0)
      // 1. Собираем все альтернативы, которые подошли
      vector<t_out_rec> out;
      for (int i = 0; i < out_arr.size(); i++) {
        auto& ex = out_arr[i];
        if (!ex.object) continue;
        out.push_back(std::move(ex));
      }
    
      if (out.empty()) {
        scope.ok = false;
        return;
      }
    
      if (out.size() == 1) {
        use(out[0]);
        return;
      }
    
      // 2. Получаем индексы типов
      auto& tool = t_poly_tool::get();
      auto& base = tool.find(strbasetype);
      auto& events = base.events;
    
      static TypeIndex type_index;
      static ConflictMatrix matrix(type_index);
    
      // 3. Преобразуем строки в индексы
      vector<int> ids;
      for (auto& ex : out) {
        ids.push_back(type_index.get_id(ex.info));
      }
    
      // 4. Размер матрицы
      int max_id = type_index.id_to_name.size();
      if (matrix.matrix.size() < max_id) {
        matrix.resize(max_id);
      }
    
      // 5. Строим матрицу из событий (если еще не построена)
      if (events.size() > 0 && matrix.transitive.empty()) {
        for (auto& ev : events) {
          int a = type_index.get_id(ev.A.type);
          int b = type_index.get_id(ev.B.type);
          matrix.add_event(a, b);
        }
      }
    
      // 6. Находим победителей среди кандидатов
      vector<int> winners = matrix.find_winners(ids);
    
      // 7. Если победителей несколько
      if (winners.size() > 1) {
        // Проверяем, есть ли между ними циклы
        bool has_cycle = false;
        for (int i = 0; i < winners.size(); i++) {
          for (int j = i + 1; j < winners.size(); j++) {
            if (matrix.cyclic(winners[i], winners[j])) {
              has_cycle = true;
              string msg = "CRITICAL: Winners beat each other in history!\n";
              msg += " - " + type_index.get_name(winners[i]) + 
                  " and " + type_index.get_name(winners[j]) + 
                  " have cyclic dependency\n";
              msg += " - Please fix grammar: one must have higher priority or use go_diff to exclude conflicts!\n";
              QapDebugMsg(msg);
              use(out[winners[0]]);
              return;
              break;
            }
          }
          if (has_cycle) break;
        }
      
        // Если нет циклов - выбираем первого (по позиции)
        if (!has_cycle) {
          // Сортируем победителей по позиции (кто длиннее)
          sort(winners.begin(), winners.end(), [&](int a, int b) {
            return out[a].pos > out[b].pos;
          });
          use(out[winners[0]]);
          return;
        } else {
          // Если есть циклы - выбираем первого из победителей
          use(out[winners[0]]);
          return;
        }
      }
    
      // 8. Один победитель
      int winner_id = winners[0];
      auto& winner = out[winner_id];
    
      // 9. Находим лузеров
      vector<int> losers = matrix.find_losers(ids, winners);
    
      // 10. Добавляем новые события
      vector<pair<int, int>> new_events;
      for (int loser : losers) {
        if (!matrix.beats(winner_id, loser)) {
          new_events.push_back({winner_id, loser});
          matrix.add_event(winner_id, loser);
        }
      }
    
      // 11. Сохраняем события в базу
      if (!new_events.empty()) {
        for (auto& ev : new_events) {
          events.push_back(t_config_2013::t_event());
          auto& back = events.back();
          back.time = cur_date_str();
          back.A.pos = to_string(out[ev.first].pos);
          back.A.type = type_index.get_name(ev.first);
          back.B.pos = to_string(out[ev.second].pos);
          back.B.type = type_index.get_name(ev.second);
        }
      
        // Перестраиваем матрицу
        tool.remake(base.arr, events);
        tool.save_doc();
      
        // Обновляем кэш
        matrix.rebuild_transitive();
      }
    
      // 12. Выбираем победителя
      use(out[winner_id]);
      #endif
      #if(0)
      auto&tool=t_poly_tool::get(/*Env*/);
      static vector<string> types;
      if(types.empty()&&plexs){
        for(auto&ex:*plexs)types.push_back(ex.pname);
      }
      auto&arr=tool.get_base_arr(/*Env,*/strbasetype,out_arr,types);
      vector<t_out_rec> out;
      auto update_mass=[&](){
        for(int i=0;i<out.size();i++){
          auto&ex=out[i];
          ex.mass=t_poly_tool::get_mass(arr,ex.info);
        }
      };
      for(int i=0;i<out_arr.size();i++){
        auto&ex=out_arr[i];
        if(!ex.object)continue;
        out.push_back(std::move(ex));
      }
      update_mass();
      vector<int> idarr;idarr.resize(out.size());
      for(int i=0;i<out.size();i++){idarr[i]=i;}
      if(false)
      {
        auto comp_pos=[&out](const int&a,const int&b)->bool{return out[a].pos>out[b].pos;};
        std::sort(std::begin(idarr),std::end(idarr),comp_pos);
        QapAssert(out[idarr[0]].pos>out[idarr[1]].pos);
        int fix_count=0;
        for(int i=1;i<out.size();i++){
          auto&pa=idarr[i-1];
          auto&pb=idarr[i-0];
          auto&a=out[pa];
          auto&b=out[pb];
          //if(a.mass<b.mass)continue;
          auto&base=tool.find(strbasetype);
          auto&events=base.events;
          auto find_event=[&events](const string&a,const string&b)->bool{
            for(int i=0;i<events.size();i++){
              if(events[i].A.type!=a)continue;
              if(events[i].B.type!=b)continue;
              return true;
            }
            return false;
          };
          bool flag_ab=find_event(a.info,b.info);
          bool flag_ba=find_event(b.info,a.info);
          QapAssert(!flag_ba);
          if(flag_ab)continue;
          events.push_back(t_config_2013::t_event());
          auto&back=events.back();
          back.time=cur_date_str();
          back.A.pos=IToS(a.pos);
          back.A.type=a.info;
          back.B.pos=IToS(b.pos);
          back.B.type=b.info;
          fix_count++;
        }
        if(fix_count){
          auto&base=tool.find(strbasetype);
          auto&events=base.events;
          tool.remake(base.arr,events);
          tool.save_doc(/*Env,"config.cfg"*/);
          update_mass();
        }
      }
      #endif
      #if(0)
      auto& tool = t_poly_tool::get();
      auto& base = tool.find(strbasetype);
      auto& events = base.events;
      static vector<string> types;
      auto&arr=tool.get_base_arr(/*Env,*/strbasetype,out_arr,types);
      vector<t_out_rec> out;
      auto update_mass=[&](){
        for(int i=0;i<out.size();i++){
          auto&ex=out[i];
          ex.mass=t_poly_tool::get_mass(arr,ex.info);
        }
      };
      for(int i=0;i<out_arr.size();i++){
        auto&ex=out_arr[i];
        if(!ex.object)continue;
        out.push_back(std::move(ex));
      }
      update_mass();
      vector<int> idarr;idarr.resize(out.size());
      for(int i=0;i<out.size();i++){idarr[i]=i;}
      // Создаем кэш (один на весь парсинг)
      static ConflictCache cache;
      if(events.size()&&!cache.db_version)cache.rebuild(events); // или обновляем при изменении
      auto comp_func=[&out](const int&a,const int&b)->bool{return out[a].mass<out[b].mass;};
      std::sort(std::begin(idarr),std::end(idarr),comp_func);
      
      // 3. Определяем победителей
      vector<size_t> winners;
      int winner_mass = out[idarr[0]].mass;
    
      for (int i = 0; i < idarr.size(); i++) {
        auto& ex = out[idarr[i]];
        if (ex.mass == winner_mass) {
          winners.push_back(idarr[i]);
        } else {
          break;
        }
      }
      if (winners.size() > 1) {
        for (int i = 0; i < winners.size(); i++) {
          for (int j = i + 1; j < winners.size(); j++) {
            auto& a = out[winners[i]];
            auto& b = out[winners[j]];
          
            if (cache.has_cyclic_dependency(a.info, b.info)) {
              string msg = "CRITICAL: Winners beat each other in history!\n";
              msg += " - " + string(a.info) + " and " + string(b.info) + " have cyclic dependency\n";
              msg += " - They CANNOT be equal (both have mass " + to_string(winner_mass) + ")\n";
              msg += " - Please fix grammar: one must have higher priority or use go_diff to exclude conflicts!\n";
              QapDebugMsg(msg);
              use(out[winners[0]]);
              return;
            }
          }
        }
      
        use(out[winners[0]]);
        return;
      }
      int winner_id = winners[0];
      auto& winner = out[winner_id];
      vector<pair<string, string>> new_events;
      for(auto&loser_id:idarr){
        auto&loser=out[loser_id];
        if(loser.mass==winner_mass)continue;
        if (cache.is_new_conflict(winner.info, loser.info)) {
          new_events.push_back({winner.info, loser.info});
          cache.add_event(winner.info, loser.info);
        }
      }
      for (auto& ev : new_events) {
        auto&a=winner;auto&b=loser;
        events.push_back(t_config_2013::t_event());
        auto&back=events.back();
        back.time=cur_date_str();
        back.A.pos=to_string(a.pos);
        back.A.type=a.info;
        back.B.pos=to_string(b.pos);
        back.B.type=b.info;
        news++;
        //add_event(ev.first, ev.second, winner.pos, loser.pos);
      }
      use(out[winner_id]);
      if (!new_events.empty()) {
        auto&base=tool.find(strbasetype);
        auto&events=base.events;
        tool.remake(base.arr,events);
        tool.save_doc();
      }
      #endif
      /*
      vector<int> winners;
      int winner_mass = out[idarr[0]].mass;
      for (int i = 0; i < idarr.size(); i++) {
        auto& ex = out[idarr[i]];
        if (ex.mass == winner_mass) {
          winners.push_back(idarr[i]);
        } else {
          break;
        }
      }
      if (winners.size() > 1) {
        for (int i = 0; i < winners.size(); i++) {
          for (int j = i + 1; j < winners.size(); j++) {
            auto& a = out[winners[i]];
            auto& b = out[winners[j]];
            if (has_cyclic_dependency(a.info, b.info)) {
              string msg = "CRITICAL: Winners beat each other in history!\n";
              msg += " - " + string(a.info) + " and " + string(b.info) + " have cyclic dependency\n";
              msg += " - They CANNOT be equal (both have mass " + IToS(winner_mass) + ")\n";
              msg += " - Please fix grammar: one must have higher priority or use go_diff to exclude conflicts!\n";
              QapDebugMsg(msg);
              use(out[winners[0]]);
              return;
            }
          }
        }
        use(out[winners[0]]);
        return;
      }
      int winner_id = winners[0];
      auto& winner = out[winner_id];
      size_t news=0;
      for (auto& loser_id : losers) {
        auto& loser = out[loser_id];
        if (!find_event(winner.info, loser.info)) {
          auto&a=winner;auto&b=loser;
          events.push_back(t_config_2013::t_event());
          auto&back=events.back();
          back.time=cur_date_str();
          back.A.pos=to_string(a.pos);
          back.A.type=a.info;
          back.B.pos=to_string(b.pos);
          back.B.type=b.info;
          news++;
          //add_event(winner.info, loser.info, winner.pos, loser.pos);
        }
      }
      use(out[winner_id]);
      //tool.remake(base.arr,events);
      //update_mass();
      if(news)tool.save_doc();//*//*
      auto comp_func=[&out](const int&a,const int&b)->bool{return out[a].mass<out[b].mass;};
      std::sort(std::begin(idarr),std::end(idarr),comp_func);
      auto&top=out[idarr[0]];
      auto&low=out[idarr[1]];
      if(top.mass>=0&&low.mass>=0){
        QapAssert(top.mass<low.mass);
      }else{
        auto&a=top;auto&b=low;
        string msg="wrong mass for:\n";
        msg+="a.info = "+string(a.info)+"\n";
        msg+="a.pos = "+IToS(a.pos)+"\n";
        msg+="b.info = "+string(b.info)+"\n";
        msg+="b.pos = "+IToS(b.pos)+"\n";
        QapDebugMsg("top.mass=="+to_string(top.mass)+" vs "+to_string(low.mass)+"==low.mass\n"+msg);
      }
      for(int i=1;i<out.size();i++){
        auto&pa=idarr[i-1];
        auto&pb=idarr[i-0];
        auto&a=out[pa];
        auto&b=out[pb];
        if(a.pos>b.pos)continue;
        string msg="wrong mass for:\n";
        msg+="a.info = "+string(a.info)+"\n";
        msg+="a.pos = "+IToS(a.pos)+"\n";
        msg+="b.info = "+string(b.info)+"\n";
        msg+="b.pos = "+IToS(b.pos)+"\n";
        QapDebugMsg(msg);
      }
      use(out[idarr[0]]);*/
    }
  };
};