struct TMouseVMImpl:IMouseVMInput{
  TD3DGameBox*box=nullptr;
  bool enabled=false; // VM активна
  bool sink_mode=false; // получать ввод и без фокуса
  vec2i frame_delta{0,0}; // накоплено с прошлого кадра
  vec2i pending_delta{0,0}; // накоплено, но ещЄ не отправлено в VM
  vec2i last_pos{0,0}; // абсолютна€ позици€ (дл€ пары с клавой)
  bool last_pos_valid=false;
  bool setup_called=false;
  bool shutdown_called=false;
  // --- reg window ---
  void MountToWindow(HWND hwnd)override{
    main_hwnd=hwnd;
  }
  // --- регистраци€ raw input ---
  void Setup()override{
    if(setup_called)return;setup_called=true;shutdown_called=false;raw_input_mode=true;
    RAWINPUTDEVICE rid;
    rid.usUsagePage=0x01;
    rid.usUsage=0x02; // мышь
    rid.dwFlags=sink_mode?RIDEV_INPUTSINK:0;
    rid.hwndTarget=main_hwnd;
    RegisterRawInputDevices(&rid,1,sizeof(rid));
  }
  void Shutdown()override{
    if(shutdown_called)return;shutdown_called=true;setup_called=false;raw_input_mode=false;
    RAWINPUTDEVICE rid;
    rid.usUsagePage=0x01;
    rid.usUsage=0x02;
    rid.dwFlags=RIDEV_REMOVE;
    rid.hwndTarget=main_hwnd;
    RegisterRawInputDevices(&rid,1,sizeof(rid));
  }
  void SetSinkMode(bool v){
    if(sink_mode==v)return;
    sink_mode=v;
    Shutdown();Setup();
  }
  void OnEnable(){ Setup(); }
  void OnDisable(){ Shutdown(); }

  // --- вызываетс€ из цикла сообщений ---
  void OnInput(WPARAM wParam,LPARAM lParam)override{
    UINT dwSize=0;
    if(GetRawInputData((HRAWINPUT)lParam,RID_INPUT,NULL,&dwSize,sizeof(RAWINPUTHEADER))==((UINT)-1))return;
    static std::vector<BYTE> buf; buf.resize(dwSize);
    if(GetRawInputData((HRAWINPUT)lParam,RID_INPUT,buf.data(),&dwSize,sizeof(RAWINPUTHEADER))==((UINT)-1))return;
    RAWINPUT*raw=(RAWINPUT*)buf.data();
    if(raw->header.dwType!=RIM_TYPEMOUSE)return;
    auto&m=raw->data.mouse;
    if(m.usButtonFlags)OnButtons(m.usButtonFlags); // кнопки мыши тоже в очередь
    if(m.usFlags&MOUSE_MOVE_RELATIVE){
      frame_delta.x+=m.lLastX;
      frame_delta.y+=m.lLastY;
      last_pos_valid=false; // абсолютна€ позици€ после SetCursorPos неизвестна до эха
    }
  }
  void OnButtons(USHORT flags){
    auto down=[&](USHORT f){ return flags&f; };
    if(down(RI_MOUSE_LEFT_BUTTON_DOWN))OnMouseButtonVK(VK_LBUTTON,true);
    if(down(RI_MOUSE_LEFT_BUTTON_UP))OnMouseButtonVK(VK_LBUTTON,false);
    if(down(RI_MOUSE_RIGHT_BUTTON_DOWN))OnMouseButtonVK(VK_RBUTTON,true);
    if(down(RI_MOUSE_RIGHT_BUTTON_UP))OnMouseButtonVK(VK_RBUTTON,false);
    if(down(RI_MOUSE_MIDDLE_BUTTON_DOWN))OnMouseButtonVK(VK_MBUTTON,true);
    if(down(RI_MOUSE_MIDDLE_BUTTON_UP))OnMouseButtonVK(VK_MBUTTON,false);
    if(down(RI_MOUSE_BUTTON_4_DOWN))OnMouseButtonVK(VK_XBUTTON1,true);
    if(down(RI_MOUSE_BUTTON_4_UP))OnMouseButtonVK(VK_MBUTTON,false); // TODO: VK_XBUTTON2
  }
  virtual void OnMouseButtonVK(int vk,bool down){} // переопредели в хосте: сюда кладЄшь в клаву-снимок
  // --- рецентр по команде VM ---
  void Recenter(const vec2i&newpos,int W,int H)override{
    // всЄ недоотправленное движение + накопленное за кадр Ч в отложенный пакет
    pending_delta+=frame_delta; frame_delta=vec2i(0,0);
    POINT p;
    p.x=newpos.x+W/2;
    p.y=newpos.y+H/2;
    SetCursorPos(p.x,p.y); // WM_INPUT эха Ќ≈ даЄт Ч дельта не портитс€
  }
  // абсолютна€ позици€ курсора после рецентра, если кому-то надо
  vec2i GetAbsPos() const{
    POINT p; GetCursorPos(&p);
    return vec2i(p.x,p.y);
  }

  // --- отправка в VM раз в кадр ---
  void DoPreMove(IGameVM&vm,int zDelta,QapKeyboard&gvm_kb)override{
    //if(!vm.enabled)return;
    vec2i delta=pending_delta+frame_delta;
    pending_delta=vec2i(0,0);
    frame_delta=vec2i(0,0);
    vm.DoPreMove(delta,zDelta,gvm_kb); // клава-снимок живЄт своей жизнью, мышь теперь независима
  }
  void OnActivate()override{
    frame_delta=vec2i(0,0); pending_delta=vec2i(0,0); // как ты сбрасываешь Keyboard при активации
  }
  void OnMouseWheel(WPARAM wParam)override{
    // zDelta в raw input приходит в usButtonFlags как RI_MOUSE_WHEEL; если уже ловишь WM_MOUSEWHEEL Ч можно не дублировать
  }
  void UpdateRawInputMode(bool rawinputmode)override{
    if(raw_input_mode==rawinputmode)return;
    return rawinputmode?Setup():Shutdown();
  }
  TMouseVMImpl(){
    gpMouseVM=this;
  }
} mouse_vm_impl;