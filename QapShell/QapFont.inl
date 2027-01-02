#include <functional>

typedef QapTex QapTex;
#if(0)
class QapTex{
public:
  #ifdef _WIN32
  IDirect3DTexture9*Tex=nullptr;
  #else
  int Tex;
  #endif
  int W=0,H=0;
  string Name;
  int ID=-1;
public:
  #ifdef _WIN32
  QapTex(QapTexMem*TexMem,IDirect3DTexture9*Tex):Tex(Tex){W=TexMem->W;H=TexMem->H;Name=TexMem->Name;RegTex(this);};
  ~QapTex(){
    UnRegTex(this);
    Tex->Release();
    Tex=0;
  };
  #else
  QapTex(QapTexMem*TexMem,int Tex):Tex(Tex){W=TexMem->W;H=TexMem->H;Name=TexMem->Name;/*RegTex(this);*/};
  ~QapTex(){
  };
  #endif
};
#endif
/*
class QapBitmapInfo{
public:
  BITMAPINFO BI;
  BITMAPINFOHEADER&BH;
public:
  QapBitmapInfo(int W,int H):BH(BI.bmiHeader){
    ZeroMemory(&BI,sizeof(BI));
    BH.biSize=sizeof(BI.bmiHeader);
    BH.biWidth=W;BH.biHeight=H;
    BH.biPlanes=1;BH.biBitCount=32;
    BH.biSizeImage=W*H*4;
  }
};
*/
typedef QapFont QapFont2;
#if(0)
struct QapFont2
{
  QapTex*Tex;
  int W[256],H[256],Size;
  QapFont2():Tex(NULL),Size(0){};
  QapFont2(QapTex*Tex,int Size):Tex(Tex),Size(Size){};
  ~QapFont2(){
    if(Tex)delete Tex;
  };
  void Transmit(QapFont2&ref)
  {
    if(Tex)delete Tex;
    Tex=ref.Tex;ref.Tex=NULL;
    for(int i=0;i<256;i++)W[i]=ref.W[i];
    for(int i=0;i<256;i++)H[i]=ref.H[i];
    Size=ref.Size;
  }
  QapFont2(QapFont2&ref):Tex(NULL),Size(0){Transmit(ref);}
  QapFont2&operator=(QapFont2&ref){Transmit(ref);return *this;}
  #ifdef _WIN32
  QapTexMem*CreateFontMem(string Name,int Size,bool Bold,int TexSize,HWND Sys_hWnd)
  {
    QapColor*pix=new QapColor[TexSize*TexSize];
    this->Size=TexSize;
    {
      HDC DC=GetDC(Sys_hWnd);
      int W=Bold?FW_BOLD:FW_NORMAL;
      int H=-MulDiv(Size,GetDeviceCaps(DC,LOGPIXELSY),72);
      {
        HFONT FNT=CreateFontA(H,0,0,0,W,0,0,0,RUSSIAN_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,Name.c_str());
        {
          HDC MDC=CreateCompatibleDC(DC);
          {
            HBITMAP BMP=CreateCompatibleBitmap(DC,TexSize,TexSize);
            SelectObject(MDC,BMP);
            RECT Rect; SetRect(&Rect,0,0,TexSize,TexSize);
            FillRect(MDC,&Rect,(HBRUSH)GetStockObject(BLACK_BRUSH));
            SelectObject(MDC,FNT);
            SetBkMode(MDC,TRANSPARENT);
            SetTextColor(MDC,0xFFFFFF);
            for(int i=0;i<256;i++)TextOutA(MDC,i%16*(TexSize/16),i/16*(TexSize/16),(LPCSTR)&i,1);
            {QapBitmapInfo QBI(TexSize,TexSize);GetDIBits(MDC,BMP,0,TexSize,pix,&QBI.BI,DIB_RGB_COLORS);}
            for(int i=0;i<TexSize*TexSize;i++){pix[i].a=pix[i].r;pix[i].r=255;pix[i].g=255;pix[i].b=255;}
            for(int i=0;i<256;i++){SIZE cs;GetTextExtentPoint32A(MDC,(LPCSTR)&i,1,&cs);this->W[i]=cs.cx;this->H[i]=cs.cy;}
            DeleteObject(BMP);
          }
          DeleteDC(MDC);
        }
        DeleteObject(FNT); 
      }
      ReleaseDC(Sys_hWnd,DC);
    }
    //for(int i=0;i<TexSize*TexSize;i++){
    //  QapAssert(pix[i]==QapColor(0x00ffffff));
    //}
    QapTexMem*pMem=new QapTexMem("Font_"+Name+"_"+to_string(TexSize),TexSize,TexSize,(QapColor*)pix);
    return pMem;
  }
  #else
  QapTexMem*CreateFontMem(string Name,int Size,bool Bold,int TexSize,...)
  {
    QapColor*pix=new QapColor[TexSize*TexSize];
    this->Size=TexSize;
    emscripten_run_script(string("g_font=initFont("+to_string(Size)+",'"+Name+"',"+to_string(TexSize)+","+to_string(int(Bold))+");").c_str());
    EM_ASM({
      initFont_v2(g_font,$0,$1,$2);
    },int(pix),int(&W[0]),int(&H[0]));
    QapTexMem*pMem=new QapTexMem("Font_"+Name+"_"+to_string(TexSize),TexSize,TexSize,(QapColor*)pix);
    pMem->InvertY();
    return pMem;
  }
  #endif
};
#endif
#if(1)
#ifdef _WIN32
QapTex GenFontMipMap(
  QapDev& qDev,
  const QapTexMem& InpTex,
  int MaxLevelCount = 16,
  bool inv_y = false,
  int SolidLevel = 3
)
{
  if (!InpTex) return {};

  auto Tex = InpTex;
  if (inv_y) Tex.InvertY();

  const int W = Tex.W;
  const int H = Tex.H;

  if (W != H || W % 16 != 0) return {};

  int cell = W / 16;
  if ((cell & (cell - 1)) != 0) return {};

  int levels = 1;
  for (int s = cell; s > 1; s /= 2) levels++;

  levels = min(levels, MaxLevelCount);
  levels = min(levels, 16);

  IDirect3DTexture9* tex = nullptr;

  HRESULT hr = qDev.pDev->CreateTexture(
    W, H, levels, 0,
    D3DFMT_A8R8G8B8,
    D3DPOOL_MANAGED,
    &tex, nullptr
  );

  if (FAILED(hr) || !tex) return {};

  struct Pixel
  {
    uchar B, G, R, A;
  };

  D3DLOCKED_RECT rect[16] = {};

  for (int k = 0; k < levels; k++)
  {
    if (FAILED(tex->LockRect(k, &rect[k], nullptr, 0)))
    {
      for (int j = 0; j < k; j++)
        tex->UnlockRect(j);

      tex->Release();
      return {};
    }
  }

  // ”ровень 0: исходный атлас.
  {
    auto* dst = (uchar*)rect[0].pBits;
    auto* src = (const uchar*)Tex.Arr.Mem.ptr;

    for (int y = 0; y < H; y++)
    {
      memcpy(
        dst + y * rect[0].Pitch,
        src + y * W * 4,
        W * 4
      );
    }
  }

  int prevCell = cell;

  for (int k = 1; k < levels; k++)
  {
    const int size = prevCell / 2;
    const bool solid = k >= SolidLevel;

    auto* src = (Pixel*)rect[k-1].pBits;
    auto* dst = (Pixel*)rect[k].pBits;

    const int srcPitch = rect[k-1].Pitch / 4;
    const int dstPitch = rect[k].Pitch / 4;

    for (int cy = 0; cy < 16; cy++)
    for (int cx = 0; cx < 16; cx++)
    {
      const int ox = cx * size;
      const int oy = cy * size;

      if (solid)
      {
        bool occupied = false;

        // ѕровер€ем всю исходную €чейку.
        for (int y = 0; y < prevCell && !occupied; y++)
        for (int x = 0; x < prevCell; x++)
        {
          if (src[
            cx * prevCell + x +
            (cy * prevCell + y) * srcPitch
          ].A)
          {
            occupied = true;
            break;
          }
        }

        Pixel color = {255,255,255,255};
        if (!occupied) color = {255,255,255,0};

        for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
        {
          dst[ox+x+(oy+y)*dstPitch] = color;
        }
      }
      else
      {
        // ќбычное усреднение 2x2 внутри €чейки.
        for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
        {
          const int sx = cx * prevCell + x * 2;
          const int sy = cy * prevCell + y * 2;

          int alpha = 0;

          for (int dy = 0; dy < 2; dy++)
          for (int dx = 0; dx < 2; dx++)
          {
            alpha += src[
              sx+dx+(sy+dy)*srcPitch
            ].A;
          }

          alpha = (alpha + 2) / 4;

          dst[ox+x+(oy+y)*dstPitch] =
            Pixel{255,255,255,(uchar)alpha};
        }
      }
    }

    prevCell = size;
  }

  for (int k = 0; k < levels; k++)
    tex->UnlockRect(k);

  QapTex out;
  out.W = W;
  out.H = H;
  out.Tex = tex;

  return out;
}
QapTex GenTextureMipMap(QapDev&qDev,const QapTexMem&InpTex,int MaxLevelCount=16,bool inv_y=false)//only D3DFMT_A8R8G8B8
{
  return GenFontMipMap(qDev,InpTex,16,false,3);
  if(!InpTex)return {};
  auto Tex=InpTex;if(inv_y)Tex.InvertY();
  auto&W=Tex.W;auto&H=Tex.H;auto*pBits=(const QapColor*)Tex.Arr.Mem.ptr;
  if(0){fail:QapDebugMsg("NPOT texture ("+IToS(W)+"x"+IToS(H)+")");return {};}
  int SW=1,SWC=0;for(int &i=SWC;SW<W;i++)SW*=2; if(SW>W)goto fail;
  int SH=1,SHC=0;for(int &i=SHC;SH<H;i++)SH*=2; if(SH>H)goto fail;
  int Levels=min(MaxLevelCount,min(SWC,SHC));
  IDirect3DTexture9 *tex;
  qDev.pDev->CreateTexture(SW,SH,Levels,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&tex,NULL);
  D3DLOCKED_RECT rect[16]; struct QapARGB{uchar B,G,R,A;}; QapARGB*pBitsEx[16];
  for(int i=0;i<Levels;i++){tex->LockRect(i,&rect[i],NULL,0);pBitsEx[i]=(QapARGB*)rect[i].pBits;};
  {
    QapColor*pDestBits=(QapColor*)rect[0].pBits;
    memcpy_s(pDestBits,SW*SH*sizeof(QapColor),pBits,SW*SH*sizeof(QapColor));
    SW/=2; SH/=2;
  }
  for(int k=1;k<Levels;k++)
  {
    QapARGB *PC=(QapARGB*)rect[k].pBits;
    for(int j=0;j<SH;j++)
      for(int i=0;i<SW;i++)
      {
        #define F(X,Y)pBitsEx[k-1][X+2*Y*SW+2*i+4*j*SW]
          QapARGB A[4]={F(0,0),F(0,1),F(1,0),F(1,1)};
        #undef F
        float AF[4]={0,0,0,0};
        for(int t=0;t<4;t++)
        {
          AF[0]+=A[t].R;
          AF[1]+=A[t].G;
          AF[2]+=A[t].B;
          AF[3]+=A[t].A;
        };
        for(int t=0;t<4;t++)AF[t]*=0.25*(1.0/255.0);
        QapColor PCC=D3DCOLOR_COLORVALUE(AF[0],AF[1],AF[2],AF[3]);
        *PC=*((QapARGB*)&PCC);
        PC++;
      }
    SW/=2; SH/=2;
  }
  for(int i=0;i<Levels;i++)tex->UnlockRect(i);
  //MACRO_ADD_LOG("Loaded \""+Tex->Name+"\"",lml_HINT);
  QapTex out;
  out.W=W;out.H=H;
  out.Tex=tex;
  return out;
}
#else
QapTex*GenTextureMipMap(QapDev&qDev,QapTexMem*&pMem,int MaxLevelCount=16){
  int&W=pMem->W;int&H=pMem->H;QapColor*&pBits=pMem->pBits;
  auto tex=EM_ASM_INT({
    return makeTexture(qDev,$0,$1,$2);
  },W,H,int(pBits));
  auto*pTex=new QapTex(pMem,tex);
  delete pMem;pMem=NULL;
  return pTex;
}
#endif
QapTexMem*BlurTexture(QapTexMem*Tex,int PassCount)//only D3DFMT_A8R8G8B8
{
  int &W=Tex->W;int &H=Tex->H;QapColor*pBits=(QapColor*)Tex->Arr.Mem.ptr;
  #define BlurLog(X,Y)//MACRO_ADD_LOG(X,Y)
  BlurLog("Blur \""+Tex->Name+"\" x"+IToS(PassCount),lml_HINT);
  struct QapARGB{uchar B,G,R,A;};
  static QapARGB VoidMem[2048*2048*4];
  #define qap_memcpy_s(DEST,DSIZE,SRC,SIZE)memcpy(DEST,SRC,SIZE)
  qap_memcpy_s(VoidMem,sizeof(VoidMem),pBits,W*H*sizeof(QapARGB));
  static int BBM[9]={
    1,2,1, 
    2,4,2, 
    1,2,1};
  #define INIT_STATIC_VAR(TYPE,VALUE,INIT_CODE)static TYPE VALUE;{static bool _STATIC_SYS_FLAG=true;if(_STATIC_SYS_FLAG){INIT_CODE;_STATIC_SYS_FLAG=false;};};
    INIT_STATIC_VAR(int,MartixSum,for(int i=0;i<9;i++)MartixSum+=BBM[i];);
  #undef INIT_STATIC_VAR
  int PosRange[9]={
    -W-1,-W,-W+1,
    -1,0,+1,
    +W-1,+W,+W+1};
  float inv_255=1.0/255;
  for(int PassId=0;PassId<PassCount;PassId++)
  {
    QapARGB *PC=0;
    QapARGB *VM=0;
    for(int j=1;j<H-1;j++)
      for(int i=1;i<W-1;i++)
      {
        PC=(QapARGB*)pBits+j*W+i; VM=(QapARGB*)VoidMem+j*W+i;
        float AF[4]={0,0,0,0};
        for(int t=0;t<9;t++)
        {
          QapARGB T=*(VM+PosRange[t]);
          AF[0]+=T.R*BBM[t];
          AF[1]+=T.G*BBM[t];
          AF[2]+=T.B*BBM[t];
          AF[3]+=T.A*BBM[t];
        };    
        for(int i=0;i<4;i++)AF[i]/=MartixSum*255.0;
        #define F(r,g,b,a)QapColor((DWORD)((r)*255.f),(DWORD)((g)*255.f),(DWORD)((b)*255.f),(DWORD)((a)*255.f))
        QapColor PCC=F(AF[3],AF[0],AF[1],AF[2]);
        #undef F
        *PC=*((QapARGB*)&PCC);
      }
    //PassId++;
    qap_memcpy_s(VoidMem,sizeof(VoidMem),pBits,W*H*sizeof(QapARGB));
    #undef qap_memcpy_s
  }
  BlurLog("Blur \""+Tex->Name+"\" x"+IToS(PassCount),lml_HINT);
  #undef BlurLog
  return Tex;
}
#endif
void DrawQapText(QapDev&qDev,QapFont2&Font,float X,float Y,const string&Text)
{
  static QapColor CT[]={
    0xFF252525,0xFFFF0000,0xFF00FF00,0xFFFFFF00,
    0xFF0000FF,0xFFFF00FF,0xFF00FFFF,0xFFFFFFFF,
    0xFFFFFFA8,0xFFFFA8FF,
    0xFFFF8000,0xFF0080FF,0xFFA0A0A0,0xFF808080,0xFFF0F000,0xFF00F0F0,
  };
  bool _4it=!qDev.IsBatching();
  if(_4it)qDev.BeginBatch();
  int QuadCount=0;
  int VPos=qDev.GetVPos();
  {
    float xp=0; int i=0;
    while(i<(int)Text.length())
    {
      if(Text[i]!='^')
      {
        int I=(uchar)Text[i];
        float s=((float)(I%16))/16,t=((float)(I/16))/16;
        float cx=(float)Font.Info[I].x,cy=(float)Font.Info[I].y,ts=(float)Font.Info.TexSize;
        #define F(var,x,y,z,color,u,v)int var=qDev.AddVertex(QapDev::Ver(X+x,Y+y,color,u,v));
          F(A,xp+0,-cy,0,qDev.color,s,1-t-cy/ts);
          F(B,xp+cx,-cy,0,qDev.color,s+cx/ts,1-t-cy/ts);
          F(C,xp+cx,0,0,qDev.color,s+cx/ts,1-t);
          F(D,xp+0,0,0,qDev.color,s,1-t);
        #undef F
        qDev.AddTris(A,B,C);
        qDev.AddTris(C,D,A);
        xp+=cx; QuadCount++; i++; continue;
      };
      i++; if(i>(int)Text.length())continue;
      if((Text[i]>='0')&&(Text[i]<='9')){qDev.color=CT[Text[i]-'0']; i++; continue;};
      if((Text[i]>='A')&&(Text[i]<='F')){qDev.color=CT[Text[i]-'A'+10]; i++; continue;};
    }
  };
  if(_4it)qDev.EndBatch();
}
vec2i DrawNormalText(QapDev&qDev,QapFont2&Font,int Xi,int Yi,const std::string_view&Text)
{
  float X=Xi+0.5;
  float Y=Yi+0.5;
  bool _4it=!qDev.IsBatching();
  if(_4it)qDev.BeginBatch();
  int QuadCount=0;
  int VPos=qDev.GetVPos();
  float xp=0; int i=0;
  while(i<(int)Text.length())
  {
    int I=(uchar)Text[i];
    float s=((float)(I%16))/16,t=((float)(I/16))/16;
    float cx=(float)Font.Info[I].x,cy=(float)Font.Info[I].y,ts=(float)Font.Info.TexSize;
    #define F(var,x,y,z,color,u,v)int var=qDev.AddVertex(QapDev::Ver(X+x,Y+y,color,u,v));
      F(A,xp+0,-cy,0,qDev.color,s,1-t-cy/ts);
      F(B,xp+cx,-cy,0,qDev.color,s+cx/ts,1-t-cy/ts);
      F(C,xp+cx,0,0,qDev.color,s+cx/ts,1-t);
      F(D,xp+0,0,0,qDev.color,s,1-t);
    #undef F
    qDev.AddTris(A,B,C);
    qDev.AddTris(C,D,A);
    xp+=cx; QuadCount++; i++;
    continue;
  }
  if(_4it)qDev.EndBatch();
  return vec2i{int(X+xp-0.5),Yi};
}
template<class FUNC>
static vec2i DrawNormalText_v2(QapDev&qDev,QapFont2&Font,const vec2i&pos,const std::string_view&text,FUNC&&func)
{
  auto&mem=TD3DGameBoxBuilder::qap_text::get_mem(qDev.DynRes.pDev->PresParams.pp.hDeviceWindow);
  QapFontInfo&info=mem.info;
  vector<TD3DGameBoxBuilder::qap_text::t_simbol>&arr=mem.arr;
  //auto cell_size=16;
  //auto ps=cell_size*0.125*0.5;
  auto offset=pos;
  for(size_t i=0;i<text.size();i++)
  {
    unsigned char c=text[i];
    if(!func(text,i,c,offset))continue;
    auto size=info.Coords[c];
    offset=DrawNormalText(qDev,Font,offset.x,offset.y,text.substr(i,1));
    /*
    auto&ex=arr[c];
    if(ex.ps<0)ex.make_geom(ps);
    if(ex.ps==ps)
    {
      qDev.DrawGeomWithOffset(ex.geom,offset);
    }
    if(ex.ps!=ps)
    {
      auto&quads=ex.arr;
      for(int j=0;j<quads.size();j++)
      {
        auto&ex=quads[j];
        auto p=vec2d(ex.p.x,-ex.p.y)*ps+(vec2d(ex.s)-vec2d(1,1))*ps*0.5;
        auto sx=ps*ex.s.x;
        auto sy=ps*ex.s.y;
        qDev.DrawQuad(offset+p,sx,sy);
      }
    }*/
    //offset.x+=size.x*ps;
  }
  return offset;
}
string Q3TextToNormal(const string&Text)
{
  string s; int i=0;
  while(i<(int)Text.length())
  {
    if(Text[i]!='^'){s.push_back(Text[i++]);continue;}
    i++;if(i>(int)Text.length())continue;
    if((Text[i]>='0')&&(Text[i]<='9')){i++;continue;};
    if((Text[i]>='A')&&(Text[i]<='F')){i++;continue;};
  }
  return s;
}
int GetQ3TextLength(const QapFont2 &Font,const string &Text)
{
  float xp=0; int i=0;
  while(i<(int)Text.size())
  {
    if(Text[i]!='^')
    {
      int I=(uchar)Text[i];
      float cx=(float)Font.Info[I].x;
      xp+=cx; i++; continue;
    };
    i++; if(i>(int)Text.size())continue;
    if((Text[i]>='0')&&(Text[i]<='9')){i++; continue;};
    if((Text[i]>='A')&&(Text[i]<='F')){i++; continue;};
  }
  return xp;
}
int GetTextLength(const QapFont2 &Font,const string &Text)
{
  float xp=0; int i=0;
  while(i<(int)Text.size())
  {
    int I=(uchar)Text[i];
    float cx=(float)Font.Info[I].x;
    xp+=cx; i++;
    continue;
  }
  return xp;
}
class TextRender{
public:
  QapDev*RD;
  bool dummy=false;
  struct TextLine{
  public:
    string text;
    int x,y;
  public:
    TextLine(int x,int y,const string&text):x(x),y(y),text(text){}
  public:
    void DrawRaw(QapDev&qDev,QapFont2*Font,int dv){DrawQapText(qDev,*Font,x+dv+0.5,y-dv+0.5,Q3TextToNormal(text));}
    void DrawSys(QapDev&qDev,QapFont2*Font,int dv){DrawQapText(qDev,*Font,x+dv+0.5,y-dv+0.5,text);}
  };
  vector<TextLine> LV;
  TextRender(QapDev*RD):RD(RD){}
public:
  int x,y,ident,bx;
  QapFont2*NormFont;
  QapFont2*BlurFont;
  QapTex*pNormTex=nullptr;
  QapTex*pBlurTex=nullptr;
public:
  void BeginScope(int X,int Y,QapFont2*NormFont,QapFont2*BlurFont){
    bx=X;x=X;y=Y;ident=24;this->NormFont=NormFont;this->BlurFont=BlurFont;
  }
  void BR(){y-=ident;x=bx;}
  void AddText(const string&text)
  {
    LV.push_back(TextLine(x,y,text));BR();
  }
  int text_len(const string&text){return GetQ3TextLength(*NormFont,text);}
  void AddTextNext(const string&text)
  {
    LV.push_back(TextLine(x,y,text));x+=GetQ3TextLength(*NormFont,text);
  }
  void EndScope(){
    if(dummy)return;
    {
      RD->BindTex(0,pBlurTex);
      RD->SetColor(0xff000000);
      RD->BeginBatch();
      for(int i=0;i<LV.size();i++)LV[i].DrawRaw(*RD,BlurFont,1.0);
      RD->EndBatch();
    }
    {
      RD->BindTex(0,pNormTex);
      RD->SetColor(0xffffffff);
      RD->BeginBatch();
      for(int i=0;i<LV.size();i++)LV[i].DrawSys(*RD,NormFont,0.0);
      RD->EndBatch();
    }
  }
};
#ifdef _WIN32
#else
QapDev qDev;
#endif
/*
class QapAtlas{
public:
  int W,H;
  int X,Y;
  int Ident,dY;
  QapTexMem Mem{};
  QapTex*pTex{};
  struct TFrame{
    QapAtlas*atlas;
    int x,y,w,h;
    TFrame():atlas(NULL),x(0),y(0),w(0),h(0){}
    TFrame(QapAtlas*atlas,QapTexMem*Mem,int x,int y):atlas(atlas),x(x),y(y),w(Mem->W),h(Mem->H){}
    void Bind(QapDev&qDev){atlas->Bind(qDev,this);}
  };
  vector<TFrame> pool;
  vector<TFrame*>frames;
public:
  QapAtlas(),pTex(NULL),W(1024*2),H(1024*2),X(0),Y(0),Ident(8),dY(0),pool(256){
    Mem.Init(W,H);
  }
  TFrame*AddFrame(QapTexMem*Mem)
  {
    if(!Mem||!Mem->pBits)return NULL;
    if(X<Ident||Ident+X+Mem->W>W)
    {
      QapAssert(W>=Mem->W);
      X=Ident;Y+=dY+Ident;dY=Mem->H;
      pMem->FillLine(Y-Ident/2,0xff000000);
    }
    {
      TFrame*pFrame;
      pool.NewInstance(pFrame);
      *pFrame=TFrame(this,Mem,X,Y);
      frames.push_back(pFrame);
      pMem->FillBorder(X,Y,Mem);
      pMem->FillMem(X,Y,Mem);
      X+=Mem->W+Ident;dY=max(dY,Mem->H);
      //QAP_EM_LOG("AddFrame done");
      return pFrame;
    }
  }
  QapTex*AddTex(QapDev&qDev,QapTexMem*Mem)
  {
    AddFrame(Mem);
    return GenTextureMipMap(qDev,Mem);
  }
  QapTex*GenTex(QapDev&qDev){return pTex=GenTextureMipMap(qDev,pMem);}
  void Bind(QapDev&qDev,TFrame*frame)
  {
    b2Transform xf;
    float inv_w=1.f/float(W);
    float inv_h=1.f/float(H);
    xf.p=vec2f(float(frame->x)*inv_w,float(frame->y)*inv_h);
    xf.r=MakeZoomTransform(vec2d(float(frame->w)*inv_w,float(frame->h)*inv_h)).r;
    qDev.SetTextureTransform(xf);
  }
};*/
//QapKeyboard kb;
struct t_global_img{
  string fn;
  std::function<void(const string&,int,int,int)> on_load;
  bool done=false;
};
struct t_global_url{
  string url;
  std::function<void(const string&,int,int)> on_load;
  bool done=false;
};
map<string,t_global_img> g_global_imgs;
map<string,t_global_url> g_global_urls;
#define QAP_EM_LOG(...)
extern "C" {
  int qap_on_load_img(char*pfn,int ptr,int w,int h){
    string fn=pfn;
    QAP_EM_LOG("on_load:"+fn);
    auto it=g_global_imgs.find(fn);
    if(it==g_global_imgs.end())return 0;
    QAP_EM_LOG("on_load_bef:"+fn);
    it->second.on_load(fn,ptr,w,h);
    QAP_EM_LOG("on_load_aft:"+fn);
    it->second.done=true;
    return 0;
  }
  int qap_on_load_url(char*purl,int ptr,int size){
    string url=purl;
    QAP_EM_LOG("on_load_url:"+url);
    auto it=g_global_urls.find(url);
    if(it==g_global_urls.end())return 0;
    QAP_EM_LOG("on_load_url_bef:"+url);
    it->second.on_load(url,ptr,size);
    QAP_EM_LOG("on_load_url_aft:"+url);
    it->second.done=true;
    return 0;
  }
}