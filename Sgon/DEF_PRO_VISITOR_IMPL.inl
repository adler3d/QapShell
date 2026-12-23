
struct Json{
  struct t_ctx{
    bool is_array=false;
    bool need_comma=false;
  };
  string out;
  vector<t_ctx> stack;
  void comma_if_needed(){
    if(!stack.empty() && stack.back().need_comma){
      out.push_back(',');
    }
    if(!stack.empty()){
      stack.back().need_comma=true;
    }
  }
  void begin_array(){
    comma_if_needed();
    out.push_back('[');
    stack.push_back({true,false});
  }
  void end_array(){
    out.push_back(']');
    stack.pop_back();
  }
  void begin_object(){
    comma_if_needed();
    out.push_back('{');
    stack.push_back({false,false});
  }
  void end_object(){
    out.push_back('}');
    stack.pop_back();
  }
  void null(){
    comma_if_needed();
    out += "null";
  }
  void set_value(const string& s){
    comma_if_needed();
    out.push_back('"');
    out += escape_cpp_string(s,true);
    out.push_back('"');
  }
  void key(const string& s){
    comma_if_needed();
    out.push_back('"');
    out += escape_cpp_string(s,true);
    out += "\":";
    stack.back().need_comma=false;
  }
};

#define DEF_PRO_VISITOR_IMPL()        \
  Json out;                           \
  template<class T>                   \
  void Do(T* p){                      \
    if(!p){ out.null(); return; }     \
    Do(*p);                           \
  }                                   \
  bool poly=false;                    \
  template<class T>                   \
  void Do(T& r){                      \
    poly=true;                        \
    r.Use(*this);                     \
  }                                   \
  template<class T>                   \
  void Do(vector<T>& arr){            \
    out.begin_array();                \
    for(auto& ex:arr) Do(ex);         \
    out.end_array();                  \
  }                                   \
  template<class T>                   \
  void Do(vector<TAutoPtr<T>>& arr){  \
    out.begin_array();                \
    for(auto& ex:arr){                \
      if(ex) Do(*ex.get());           \
      else out.null();                \
    }                                 \
    out.end_array();                  \
  }                                   \
  template<class T>                   \
  void Do(TAutoPtr<T>& p){            \
    if(!p){ out.null(); return; }     \
    Do(*p.get());                     \
  }                                   \
  void Do(string&r){out.set_value(r);}\
  void Do(char&r){                    \
    string s=" ";s[0]=r;              \
    out.set_value(s);                 \
  }                                   \
  template<size_t N>                  \
  void Do(array<char,N>&arr){         \
    out.begin_array();                \
    for(auto&ex:arr)Do(ex);           \
    out.end_array();                  \
  }                                   \
  //DEF_PRO_VISITOR_IMPL()