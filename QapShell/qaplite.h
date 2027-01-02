#pragma once
//-------------------------------------------//
//   {<| author : Adler3D(Kashin Ivan) |>}   //
//   {<| e-mail : Adler3D@gmail.com    |>}   //
//-------------------------------------------//
// Warning! This is result of code generation. Don't try to read it!
//-------------------------------------------//
#if(defined(_CSTDLIB_)||defined(_WINDOWS_))
  static_assert(false,"fail");
#endif
//-------------------------------------------//
//#define NOMENUS
//#define NOHELP
#define NOMENUS
#define NOHELP
#define NOPROFILER
#define NOKANJI
#define NOWH
#define NOSERVICE
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#define UMDF_USING_NTSTATUS
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#include <ws2tcpip.h>

#include <windows.h>
#undef DrawText
#include <d3d9.h>
#pragma comment(lib,"d3d9")
#include <algorithm>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <array>
#include <bitset>
#include <time.h>
#include <math.h>
#include <thread>
#include <atomic>
#include <chrono>
auto now=std::chrono::high_resolution_clock::now;
typedef std::chrono::duration<double, std::milli> dms;
double dmsc(dms diff){return diff.count();}

#include <shellapi.h>
#pragma comment(lib,"shell32")
#include <intrin.h>
#include <powerbase.h>
#include <ntstatus.h>
#define NTSTATUS LONG
#pragma comment(lib,"PowrProf")
using std::string;
using std::vector;
using std::map;
using std::fstream;
using std::iostream;
using std::stringstream;
using std::array;
using std::set;
using std::to_string;
using std::swap;
typedef double real;
typedef INT64 int64;
typedef UINT64 uint64;
typedef unsigned int uint;
typedef unsigned char uchar;
#ifndef DEF_BUILD_MICRO
  #if(defined(_DEBUG)||defined(QAP_DEBUG))
    #define QapDbgBreak()DebugBreak();//_CrtDbgBreak();
    #define QapAssert(_Expression)if(!bool(_Expression)){static bool ignore=false;if(SysQapAssert((#_Expression),ignore,__FILE__,__LINE__,__FUNCSIG__))QapDbgBreak();}  
    #define QapDebugMsg(_Message){static bool ignore=false;if(SysQapDebugMsg((_Message),ignore,__FILE__,__LINE__,__FUNCSIG__))QapDbgBreak();}
    #define QapNoWay(){QapDebugMsg("no way!");}
  #else
    #define QapAssert(_Expression)if(bool(_Expression)){};
    #define QapDebugMsg(_Message)
    #define QapNoWay()
  #endif
#endif //DEF_BUILD_MICRO//
//-------------------------------------------//
inline bool SysQapAssert(const string&exp,bool&ignore,const string&filename,const int line,const string&funcname);
inline bool SysQapDebugMsg(const string&msg,bool&ignore,const string&filename,const int line,const string&funcname);
/*inline bool SysQapAssert(const string&exp,bool&ignore,const string&filename,const int line,const string&funcname);
inline bool SysQapDebugMsg(const string&msg,bool&ignore,const string&filename,const int line,const string&funcname);

#ifdef _DEBUG
#define QapAssert(_Expression)if(!bool(_Expression)){static bool ignore=false;if(SysQapAssert((#_Expression),ignore,__FILE__,__LINE__,__FUNCTION__))_CrtDbgBreak();}
#else
#define QapAssert(_Expression)if(bool(_Expression)){};
#endif
#ifdef _DEBUG
#define QapDebugMsg(_Message){static bool ignore=false;if(SysQapDebugMsg((_Message),ignore,__FILE__,__LINE__,__FUNCTION__))_CrtDbgBreak();}
#else
#define QapDebugMsg(_Message)
#endif
#ifdef _DEBUG
#define QapNoWay(){QapDebugMsg("no way!");}
#else
#define QapNoWay()
#endif*/
static vector<string> split(const std::string_view&s,const std::string_view&needle)
{
  vector<string> arr;
  if(s.empty())return arr;
  size_t p=0;
  for(;;){
    auto pos=s.find(needle,p);
    if(pos==std::string::npos){arr.push_back(string(s.substr(p)));return arr;}
    arr.push_back(string(s.substr(p,pos-p)));
    p=pos+needle.size();
  }
  return arr;
}
static string join(const vector<string>&arr,const string&glue)
{
  string out;
  size_t c=0;
  size_t dc=glue.size();
  for(int i=0;i<arr.size();i++){if(i)c+=dc;c+=arr[i].size();}
  out.reserve(c);
  for(int i=0;i<arr.size();i++){if(i)out+=glue;out+=arr[i];}
  return out;
}
FILETIME get_systime_percise_as_filetime(){FILETIME ft;GetSystemTimePreciseAsFileTime(&ft);return ft;}
SYSTEMTIME filetime_to_systime(const FILETIME&ft){SYSTEMTIME st;FileTimeToSystemTime(&ft,&st);return st;}
SYSTEMTIME get_localtime(const SYSTEMTIME&src){SYSTEMTIME out;SystemTimeToTzSpecificLocalTime(0,&src,&out);return out;}
SYSTEMTIME filetime_to_localtime(const FILETIME&ft){return get_localtime(filetime_to_systime(ft));}
SYSTEMTIME get_percise_localtime(){return filetime_to_localtime(get_systime_percise_as_filetime());}
string systime_to_str(const SYSTEMTIME&st){
  #define F(VAR,FIELD)auto&VAR=st.FIELD;
  F(Y,wYear);
  F(M,wMonth);
  F(D,wDay);
  F(h,wHour);
  F(m,wMinute);
  F(s,wSecond);
  F(x,wMilliseconds);
  #undef F
  char buff[]="YYYY.MM.DD hh:mm:ss.xxx";
  //           0123456789 123456789 12
  constexpr int q=10;constexpr int Z='0';
  #define F()buff[id--]=Z+v%q;v/=q;
  {int v=Y;int id=+3;F()F()F()F()}
  {int v=M;int id=+6;F()F()      }
  {int v=D;int id=+9;F()F()      }
  {int v=h;int id=12;F()F()      }
  {int v=m;int id=15;F()F()      }
  {int v=s;int id=18;F()F()      }
  {int v=x;int id=22;F()F()F()   }
  #undef F
  return buff;
}
//string systime_to_str_v1(const SYSTEMTIME&st){
//  #define F(VAR,FIELD,OFFSET)auto VAR=st.FIELD+OFFSET;
//  F(Y,wYear,0);
//  F(M,wMonth,0);
//  F(D,wDay,0);
//  F(h,wHour,0);
//  F(m,wMinute,0);
//  F(s,wSecond,0);
//  F(ms,wMilliseconds,0);
//  #undef F
//  char buff[32];
//  sprintf(&buff[0],"%04u.%02u.%02u %02u:%02u:%02u.%03u\0",
//    Y,M,D,
//    h,m,s,ms
//  );
//  return buff;
//}
string filetime_to_localstr(const FILETIME&ft){return systime_to_str(filetime_to_localtime(ft));}
string local_cur_date_str_v4(){auto lt=get_percise_localtime();return systime_to_str(lt);}
template<class TYPE>static bool qap_check_id(const vector<TYPE>&arr,int id){return id>=0&&id<arr.size();}
template<class TYPE>static bool qap_check_id(const vector<TYPE>&arr,int64 id){return id>=0&&id<arr.size();}
struct TScreenMode{int W,H,BPP,Freq;};
template<class TYPE>
inline static TYPE max(const TYPE&a,const TYPE&b)
{
  return a>b?a:b;
}
template<class TYPE>
inline static TYPE min(const TYPE&a,const TYPE&b)
{
  return a<b?a:b;
}
template<typename TYPE,size_t COUNT>
inline size_t lenof(TYPE(&)[COUNT])
{
  return COUNT;
}
inline static int max(int a,int b)
{
  return a>b?a:b;
}
inline static int min(int a,int b)
{
  return a<b?a:b;
}
inline static float max(float a,float b)
{
  return a>b?a:b;
}
inline static float min(float a,float b)
{
  return a<b?a:b;
}
inline static double max(double a,double b)
{
  return a>b?a:b;
}
inline static double min(double a,double b)
{
  return a<b?a:b;
}
template<typename TYPE>TYPE Sign(TYPE value)
{
  if(value>0)
  {
    return TYPE(+1);
  }
  else
  {
    return TYPE(value<0?-1:0);
  }
  ;
};
template<typename TYPE>bool InDip(TYPE min,TYPE val,TYPE max)
{
  return (val>=min)&&(val<=max);
};
inline TScreenMode GetScreenMode()
{
  HDC DC=GetDC(0);
  TScreenMode Res={GetDeviceCaps(DC,HORZRES),GetDeviceCaps(DC,VERTRES),GetDeviceCaps(DC,BITSPIXEL),GetDeviceCaps(DC,VREFRESH)};
  ReleaseDC(0,DC);
  return Res;
}
inline string IToS(const int&val)
{
  char c[16];
  _itoa_s(val,c,10);
  return string(c);
}
enum QapMsgBoxRetval
{
  qmbrSkip,qmbrBreak,qmbrIgnore
};
inline int WinMessageBox(const string&caption,const string&text)
{
  string full_text=text+"\n\n    [Skip]            [Break]            [Ignore]";
  const int nCode=MessageBoxA(NULL,full_text.c_str(),caption.c_str(),MB_CANCELTRYCONTINUE|MB_ICONHAND|MB_SETFOREGROUND|MB_TASKMODAL);
  QapMsgBoxRetval retval=qmbrSkip;
  if(IDCONTINUE==nCode)retval=qmbrIgnore;
  if(IDTRYAGAIN==nCode)retval=qmbrBreak;
  return retval;
}
typedef int(*TQapMessageBox)(const string&caption,const string&text);
struct TMessageBoxCaller
{
  static int Call(const string&caption,const string&text)
  {
    return Get()(caption,text);
  }
  static TQapMessageBox&Get()
  {
    static TQapMessageBox func=WinMessageBox;
    return func;
  }
  struct t_hack
  {
    TQapMessageBox old;
    t_hack(TQapMessageBox func)
    {
      old=Get();
      Get()=func;
    }
    ~t_hack()
    {
      Get()=old;
    }
  };
};
inline bool SysQapAssert(const string&exp,bool&ignore,const string&filename,const int line,const string&funcname)
{
  if(ignore)return false;
  std::string text="Source file :\n"+filename
      +"\n\nLine : "+IToS(line)
      +"\n\nFunction :\n"+funcname
      +"\n\nAssertion failed :\n"+exp;
  auto retval=(QapMsgBoxRetval)TMessageBoxCaller::Call("Assertion failed",text);
  if(qmbrIgnore==retval)ignore=true;
  return qmbrBreak==retval;
}
inline bool SysQapDebugMsg(const string&msg,bool&ignore,const string&filename,const int line,const string&funcname)
{
  if(ignore)return false;
  std::string text="Source file :\n"+filename
      +"\n\nLine : "+IToS(line)
      +"\n\nFunction :\n"+funcname
      +"\n\nDebug message :\n"+msg;
  auto retval=(QapMsgBoxRetval)TMessageBoxCaller::Call("Debug message",text);
  if(qmbrIgnore==retval)ignore=true;
  return qmbrBreak==retval;
}

struct t_${
  template<class TYPE>static void set(TYPE&,const t_$&){}
  template<class TYPE>static void set(TYPE&a,TYPE&b){a=b;}
  template<class TYPE>static void set(TYPE&a,const TYPE&b){a=b;}
  template<class TYPE>static void set(TYPE*&a,nullptr_t b){a=b;}
  static void set(int&a,int b){a=b;}
  static void set(unsigned&a,unsigned b){a=b;}
  //static void set(size_t&a,size_t b){a=b;}
  static void set(short&a,short b){a=b;}
  static void set(unsigned short&a,unsigned short b){a=b;}
  static void set(char&a,char b){a=b;}
  static void set(uchar&a,uchar b){a=b;}
  static void set(real&a,real b){a=b;}
  static void set(real&a,int b){a=b;}
  static void set(int64&a,int64 b){a=b;}
  static void set(uint64&a,uint64 b){a=b;}
  template<int n>
  static void set(string&a,const char(&b)[n]){a=b;}
};

namespace detail
{
  struct yes_type
  {
    char padding[1];
  };
  struct no_type
  {
    char padding[8];
  };
  template<bool condition,typename true_t,typename false_t>struct select;
  template<typename true_t,typename false_t>struct select<true,true_t,false_t>
  {
    typedef true_t type;
  };
  template<typename true_t,typename false_t>struct select<false,true_t,false_t>
  {
    typedef false_t type;
  };
  template<class U,U x>struct test;
  template<class TYPE>
  static void TryDoReset(void*) {}
  template<class TYPE>
  static void TryDoReset(TYPE*Self,void(TYPE::ParentClass::*pDoReset)()=&TYPE::ParentClass::DoReset)
  {
    (Self->*pDoReset)();
  }
  template<class TYPE>
  static void FieldTryDoReset(TYPE&p,...) {}
  template<class TYPE,size_t SIZE>static void FieldTryDoReset(array<TYPE,SIZE>&arr)
  {
    for (int i=0;i<SIZE;i++)FieldTryDoReset(arr[i]);
  }
  static void FieldTryDoReset(unsigned short&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(short&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(bool&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(int&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(size_t&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(float&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(double&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(char&ref)
  {
    ref=0;
  };
  static void FieldTryDoReset(uchar&ref)
  {
    ref=0;
  };
};
/*TMemory - дискриптор выделеной памяти*/
class TMemory
{
public:
  struct ptr_t {};
  ptr_t*ptr;
  int size;
  TMemory():ptr(nullptr),size(0) {}
  operator bool()const
  {
    QapAssert(bool(ptr)==bool(size));
    return ptr;
  }
  void operator=(nullptr_t)
  {
    ptr=nullptr;
    size=0;
  }
  void operator=(TMemory&&_Right)
  {
    ptr=_Right.ptr;
    _Right.ptr=nullptr;
    size=_Right.size;
    _Right.size=0;
  }
};
#pragma once
const real Pi  =4.0*atan(1.0);
const real Pi2 =8.0*atan(1.0);
const real PiD2=2.0*atan(1.0);
const real PiD4=1.0*atan(1.0);
template<typename TYPE>inline TYPE Lerp(const TYPE&A,const TYPE&B,const real&v)
{
  return A+(B-A)*v;
}
template<class TYPE>inline TYPE Clamp(const TYPE&v,const TYPE&a,const TYPE&b)
{
  return max(a,min(v, b));
}
template<class TYPE,class FUNC>
void clean_if(vector<TYPE>&Arr,FUNC&Pred)
{
  int last=0;
  for(int i=0;i<Arr.size();i++)
  {
    auto&ex=Arr[i];
    if(Pred(ex))continue;
    if(last!=i)
    {
      auto&ax=Arr[last];
      ax=std::move(ex);
    }
    last++;
  }
  if(last==Arr.size())return;
  Arr.resize(last);
}
template<class TYPE>static TYPE&vec_add_back(vector<TYPE>&arr){arr.resize(arr.size()+1);return arr.back();}
template<class TYPE>static TYPE&qap_add_back(vector<TYPE>&arr){arr.resize(arr.size()+1);return arr.back();}
class vec2d
{
public:
public:
  typedef vec2d SelfClass;
public:
  real x;
  real y;
public:
public:
  vec2d():x(0.0),y(0.0) {}
  vec2d(const real&x,const real&y):x(x),y(y) {}
  vec2d(const vec2d&v):x(v.x),y(v.y) {}
  void operator=(const vec2d&v)
  {
    x=v.x;
    y=v.y;
  }
  vec2d operator+()const
  {
    return *this;
  }
  vec2d operator-()const
  {
    return vec2d(-x,-y);
  }
  void operator+=(const vec2d&v)
  {
    x+=v.x;
    y+=v.y;
  }
  void operator-=(const vec2d&v)
  {
    x-=v.x;
    y-=v.y;
  }
  void operator*=(const real&f)
  {
    x*=f;
    y*=f;
  }
  void operator/=(const real&f)
  {
    x/=f;
    y/=f;
  }
public:
  vec2d Rot(const vec2d&OX)const
  {
    real M=OX.Mag();
    return vec2d(((x*+OX.x)+(y*OX.y))/M,((x*-OX.y)+(y*OX.x))/M);
  }
  vec2d UnRot(const vec2d&OX)const
  {
    real M=OX.Mag();
    if(M==0.0f)
    {
      return vec2d(0,0);
    }
    ;
    return vec2d(((x*OX.x)+(y*-OX.y))/M,((x*OX.y)+(y*+OX.x))/M);
  }
  vec2d Ort()const
  {
    return vec2d(-y,x);
  }
  vec2d Norm()const
  {
    if((x==0)&&(y==0))
    {
      return vec2d(0,0);
    }
    auto inv_m=1.0/this->Mag();
    return vec2d(x*inv_m,y*inv_m);
  }
  vec2d SetMag(const real&val)const
  {
    return this->Norm()*val;
  }
  vec2d Mul(const vec2d&v)const
  {
    return vec2d(x*v.x,y*v.y);
  }
  vec2d Div(const vec2d&v)const
  {
    return vec2d(v.x!=0?x/v.x:x,v.y!=0?y/v.y:y);
  }
  real GetAng()const
  {
    return atan2(y,x);
  }
  real Mag()const
  {
    return sqrt(x*x+y*y);
  }
  real SqrMag()const
  {
    return x*x+y*y;
  }
public:
  friend vec2d operator+(const vec2d&u,const vec2d&v)
  {
    return vec2d(u.x+v.x,u.y+v.y);
  }
  friend vec2d operator-(const vec2d&u,const vec2d&v)
  {
    return vec2d(u.x-v.x,u.y-v.y);
  }
  friend vec2d operator*(const vec2d&u,const real&v)
  {
    return vec2d(u.x*v,u.y*v);
  }
  friend vec2d operator*(const real&u,const vec2d&v)
  {
    return vec2d(u*v.x,u*v.y);
  }
  friend bool operator==(const vec2d&u,const vec2d&v)
  {
    return (u.x==v.x)&&(u.y==v.y);
  }
  friend bool operator!=(const vec2d&u,const vec2d&v)
  {
    return (u.x!=v.x)||(u.y!=v.y);
  }
public:
  real dist_to(const vec2d&p)const{return (p-*this).Mag();}
  real sqr_dist_to(const vec2d&p)const{return (p-*this).SqrMag();}
  bool dist_to_point_less_that_r(const vec2d&p,real r)const{return (p-*this).SqrMag()<r*r;}
public:
  friend inline real dot(const vec2d&a,const vec2d&b)
  {
    return a.x*b.x+a.y*b.y;
  }
  friend inline real cross(const vec2d&a,const vec2d&b)
  {
    return a.x*b.y-a.y*b.x;
  }
public:
  //static vec2d vec2d_min
  static vec2d min(const vec2d&a,const vec2d&b)
  {
    return vec2d(std::min(a.x,b.x),std::min(a.y,b.y));
  }
  //static vec2d vec2d_max
  static vec2d max(const vec2d&a,const vec2d&b)
  {
    return vec2d(std::max(a.x,b.x),std::max(a.y,b.y));
  }
  static void comin(vec2d&a,const vec2d&b){a=min(a,b);}
  static void comax(vec2d&a,const vec2d&b){a=max(a,b);}
  static vec2d sign(const vec2d&p){return vec2d(Sign(p.x),Sign(p.y));}
};
class QapColor
{
public:
  typedef uchar byte;
public:
public:
  typedef QapColor SelfClass;
public:
  uchar b;
  uchar g;
  uchar r;
  uchar a;
public:
public:
  QapColor():b(255),g(255),r(255),a(255) {}
  QapColor(byte A,byte R,byte G,byte B):a(A),r(R),g(G),b(B) {}
  QapColor(byte R,byte G,byte B):a(255),r(R),g(G),b(B) {}
  QapColor(const QapColor& v):a(v.a),r(v.r),g(v.g),b(v.b) {}
public:
  QapColor&operator=(const QapColor&v)
  {
    a=v.a;
    r=v.r;
    g=v.g;
    b=v.b;
    return *this;
  }
  QapColor operator+()const
  {
    return *this;
  }
public:
  QapColor&operator*=(const QapColor&v)
  {
    {
      a=Clamp(int(a)*int(v.a)/int(255),int(0),int(255));
    }
    {
      r=Clamp(int(r)*int(v.r)/int(255),int(0),int(255));
    }
    {
      g=Clamp(int(g)*int(v.g)/int(255),int(0),int(255));
    }
    {
      b=Clamp(int(b)*int(v.b)/int(255),int(0),int(255));
    }
    return *this;
  }
  QapColor&operator+=(const QapColor&v)
  {
    {
      a=Clamp(int(a)+int(v.a),int(0),int(255));
    }
    {
      r=Clamp(int(r)+int(v.r),int(0),int(255));
    }
    {
      g=Clamp(int(g)+int(v.g),int(0),int(255));
    }
    {
      b=Clamp(int(b)+int(v.b),int(0),int(255));
    }
    return *this;
  }
  QapColor&operator-=(const QapColor&v)
  {
    {
      a=Clamp(int(a)-int(v.a),int(0),int(255));
    }
    {
      r=Clamp(int(r)-int(v.r),int(0),int(255));
    }
    {
      g=Clamp(int(g)-int(v.g),int(0),int(255));
    }
    {
      b=Clamp(int(b)-int(v.b),int(0),int(255));
    }
    return *this;
  }
  QapColor operator*(const QapColor&v)const
  {
    return QapColor(int(int(a)*int(v.a))/int(255),int(int(r)*int(v.r))/int(255),int(int(g)*int(v.g))/int(255),int(int(b)*int(v.b))/int(255));
  }
  QapColor operator+(const QapColor&v)const
  {
    return QapColor(Clamp(int(a)+int(v.a),int(0),int(255)),Clamp(int(r)+int(v.r),int(0),int(255)),Clamp(int(g)+int(v.g),int(0),int(255)),Clamp(int(b)+int(v.b),int(0),int(255)));
  }
  QapColor operator-(const QapColor&v)const
  {
    return QapColor(Clamp(int(a)-int(v.a),int(0),int(255)),Clamp(int(r)-int(v.r),int(0),int(255)),Clamp(int(g)-int(v.g),int(0),int(255)),Clamp(int(b)-int(v.b),int(0),int(255)));
  }
public:
  QapColor&operator*=(real f)
  {
    {
      b=byte(Clamp(real(b)*f,0.0,255.0));
    }
    ;
    {
      g=byte(Clamp(real(g)*f,0.0,255.0));
    }
    ;
    {
      r=byte(Clamp(real(r)*f,0.0,255.0));
    }
    ;
    return *this;
  }
  QapColor&operator/=(real r)
  {
    real f=1.0/r;
    {
      b=byte(Clamp(real(b)*f,0.0,255.0));
    }
    ;
    {
      g=byte(Clamp(real(g)*f,0.0,255.0));
    }
    ;
    {
      r=byte(Clamp(real(r)*f,0.0,255.0));
    }
    ;
    return *this;
  }
public:
  QapColor(const D3DCOLOR& v)
  {
    *((D3DCOLOR*)(void*)this)=v;
  }
  operator D3DCOLOR&()const
  {
    return *(DWORD*)this;
  };
public:
public:
  byte GetLuminance()const
  {
    return int(int(r)+int(g)+int(b))/int(3);
  }
  QapColor toGray()const
  {
    auto l=GetLuminance();
    return QapColor(a,l,l,l);
  }
  inline static QapColor Mix(const QapColor&A,const QapColor&B,const real&t)
  {
    real ct=Clamp(t,0.0,1.0);
    real tA=1.0-ct;
    real tB=ct;
    QapColor O;
    {
      O.b=byte(Clamp(real(A.b)*tA+real(B.b)*tB,0.0,255.0));
    }
    {
      O.g=byte(Clamp(real(A.g)*tA+real(B.g)*tB,0.0,255.0));
    }
    {
      O.r=byte(Clamp(real(A.r)*tA+real(B.r)*tB,0.0,255.0));
    }
    {
      O.a=byte(Clamp(real(A.a)*tA+real(B.a)*tB,0.0,255.0));
    }
    return O;
  }
  inline static QapColor HalfMix(const QapColor&A,const QapColor&B)
  {
    QapColor O;
    {
      O.b=(int(A.b)+int(B.b))>>1;
    }
    {
      O.g=(int(A.g)+int(B.g))>>1;
    }
    {
      O.r=(int(A.r)+int(B.r))>>1;
    }
    {
      O.a=(int(A.a)+int(B.a))>>1;
    }
    return O;
  }
};
struct t_inv_y{QapColor*p;int w,h;__forceinline QapColor&operator[](int i){return p[i%w+(h-1-i/w)*w];}};
struct vec3d{
public:
  real x,y,z;
public:
  typedef vec3d SelfClass;
  vec3d():x(0.0),y(0.0),z(0.0){}
  vec3d(const real&x,const real&y,const real&z):x(x),y(y),z(z){}
  vec3d(const vec3d&v):x(v.x),y(v.y),z(v.z){}
  vec3d operator+()const{return *this;}
  vec3d operator-()const{return vec3d(-x,-y,-z);}
public:
  #define LIST(F,G)F(x,G)F(y,G)F(z,G)
  #define F(x,OPER)x##OPER##v.x;
  #define U(OPER)void operator##OPER##(const SelfClass&v){LIST(F,OPER)}
  U(=)U(+=)U(-=)
  #undef U
  #undef F
  #undef LIST
  void operator*=(const real&f)
  {
    x*=f;
    y*=f;
    z*=f;
  }
  void operator/=(const real&f)
  {
    x/=f;
    y/=f;
    z/=f;
  }
public:
  vec3d Norm()const
  {
    if((x==0)&&(y==0)&&(z==0))
    {
      return vec3d(0,0,0);
    }
    auto inv_m=1.0/this->Mag();
    return vec3d(x*inv_m,y*inv_m,z*inv_m);
  }
  vec3d SetMag(const real&val)const
  {
    return this->Norm()*val;
  }
  vec3d Mul(const vec3d&v)const
  {
    return vec3d(x*v.x,y*v.y,z*v.z);
  }
  vec3d Div(const vec3d&v)const
  {
    return vec3d(v.x!=0?x/v.x:x,v.y!=0?y/v.y:y,v.z!=0?z/v.z:z);
  }
  real Mag()const
  {
    return sqrt(x*x+y*y+z*z);
  }
  real SqrMag()const
  {
    return x*x+y*y+z*z;
  }
public:
  friend vec3d operator+(const vec3d&u,const vec3d&v)
  {
    return vec3d(u.x+v.x,u.y+v.y,u.z+v.z);
  }
  friend vec3d operator-(const vec3d&u,const vec3d&v)
  {
    return vec3d(u.x-v.x,u.y-v.y,u.z-v.z);
  }
  friend vec3d operator*(const vec3d&u,const real&v)
  {
    return vec3d(u.x*v,u.y*v,u.z*v);
  }
  friend vec3d operator*(const real&u,const vec3d&v)
  {
    return vec3d(u*v.x,u*v.y,u*v.z);
  }
  friend bool operator==(const vec3d&u,const vec3d&v)
  {
    return (u.x==v.x)&&(u.y==v.y)&&(u.z==v.z);
  }
  friend bool operator!=(const vec3d&u,const vec3d&v)
  {
    return (u.x!=v.x)||(u.y!=v.y)||(u.z!=v.z);
  }

  vec3d cross(const vec3d&b)const
  {
    auto&a=*this;
    return vec3d(
      +(a.y*b.z-a.z*b.y),
      -(a.x*b.z-a.z*b.x),
      +(a.x*b.y-a.y*b.x)
    );
  }
  real dot(const vec3d&b)const
  {
    auto&a=*this;
    return (
      a.x*b.x+
      a.y*b.y+
      a.z*b.z
    );
  }
};
union vec4i
{
public:
  struct
  {
    int x,y,z,w;
  };
  struct
  {
    int b,g,r,a;
  };
  vec4i(int b,int g,int r,int a):b(b),g(g),r(r),a(a) {}
  vec4i(const QapColor&ref):b(ref.b),g(ref.g),r(ref.r),a(ref.a) {}
  vec4i&operator+=(const vec4i&v)
  {
    b+=v.b;
    g+=v.g;
    r+=v.r;
    a+=v.a;
    return *this;
  }
  vec4i operator*(const int&v)
  {
    return vec4i(x*v,y*v,z*v,w*v);
  }
  vec4i operator/(const int&v)
  {
    return vec4i(x/v,y/v,z/v,w/v);
  }
  vec4i operator+(const vec4i&v)
  {
    return vec4i(x+v.x,y+v.y,z+v.z,w+v.w);
  }
  QapColor GetColor()
  {
    return QapColor(Clamp(int(a),int(0),int(255)),Clamp(int(r),int(0),int(255)),Clamp(int(g),int(0),int(255)),Clamp(int(b),int(0),int(255)));
  }
};
struct vec3f
{
public:
  float x,y,z;
  vec3f():x(0),y(0),z(0) {}
  vec3f(float x,float y,float z):x(x),y(y),z(z) {}
};
struct vec4f
{
public:
  float b,g,r,a;
  vec4f():b(1.0),g(1.0),r(1.0),a(1.0) {}
  vec4f(float b,float g,float r,float a):b(b),g(g),r(r),a(a) {}
  vec4f(const QapColor&ref):b(ref.b/255.f),g(ref.g/255.f),r(ref.r/255.f),a(ref.a/255.f) {}
  vec4f&operator+=(const vec4f&v)
  {
    b+=v.b;
    g+=v.g;
    r+=v.r;
    a+=v.a;
    return *this;
  }
  friend vec4f operator*(const float&u,const vec4f&v)
  {
    return vec4f(u*v.b,u*v.g,u*v.r,u*v.a);
  }
  friend vec4f operator+(const vec4f&u,const vec4f&v)
  {
    return vec4f(u.b+v.b,u.g+v.g,u.r+v.r,u.a+v.a);
  }
  QapColor GetColor()
  {
    return QapColor(Clamp(int(a*255),int(0),int(255)),Clamp(int(r*255),int(0),int(255)),Clamp(int(g*255),int(0),int(255)),Clamp(int(b*255),int(0),int(255)));
  }
};
class vec2f
{
public:
public:
  typedef vec2f SelfClass;
public:
  float x;
  float y;
public:
public:
  vec2f():x(0),y(0) {}
  vec2f(const vec2d&v)
  {
    x=v.x;
    y=v.y;
  }
  vec2f(float x,float y):x(x),y(y) {};
  void set_zero()
  {
    x=0.0f;
    y=0.0f;
  }
public:
  friend vec2f operator*(const vec2f&u,const float&v)
  {
    return vec2f(u.x*v,u.y*v);
  }
  friend vec2f operator*(const float&u,const vec2f&v)
  {
    return vec2f(u*v.x,u*v.y);
  }
  friend vec2f operator+(const vec2f&u,const vec2f&v)
  {
    return vec2f(u.x+v.x,u.y+v.y);
  }
  friend vec2f operator-(const vec2f&u,const vec2f&v)
  {
    return vec2f(u.x-v.x,u.y-v.y);
  }
  friend void operator*=(vec2f&ref,float r){ref.x*=r;ref.y*=r;}
public:
  void operator+=(const vec2d&v)
  {
    x+=v.x;
    y+=v.y;
  }
  void operator-=(const vec2d&v)
  {
    x-=v.x;
    y-=v.y;
  }
public:
  friend vec2f operator*(float u,const vec2f&v)
  {
    return vec2f(u*v.x,u*v.y);
  }
  operator vec2d()const
  {
    return vec2d(x,y);
  }
public:
  friend bool operator==(const vec2f&u,const vec2f&v)
  {
    return (u.x==v.x)&&(u.y==v.y);
  }
  friend bool operator!=(const vec2f&u,const vec2f&v)
  {
    return (u.x!=v.x)||(u.y!=v.y);
  }
};
class vec2i
{
public:
public:
  typedef vec2i SelfClass;
public:
  int x;
  int y;
public:
public:
  vec2i():x(0),y(0) {}
  vec2i(int x,int y):x(x),y(y) {};
  friend vec2i operator*(int u,const vec2i&v)
  {
    return vec2i(u*v.x,u*v.y);
  }
  friend vec2i operator*(const vec2i&v,int u)
  {
    return vec2i(u*v.x,u*v.y);
  }
  friend vec2i operator/(const vec2i&v,int d)
  {
    return vec2i(v.x/d,v.y/d);
  }
  friend vec2i operator+(const vec2i&u,const vec2i&v)
  {
    return vec2i(u.x+v.x,u.y+v.y);
  }
  friend vec2i operator-(const vec2i&u,const vec2i&v)
  {
    return vec2i(u.x-v.x,u.y-v.y);
  }
  void operator+=(const vec2i&v)
  {
    x+=v.x;
    y+=v.y;
  }
  void operator-=(const vec2i&v)
  {
    x-=v.x;
    y-=v.y;
  }
  int SqrMag()
  {
    return x*x+y*y;
  }
  float Mag()
  {
    return sqrt(float(x*x+y*y));
  }
  operator vec2d()const
  {
    return vec2d(x,y);
  }
  operator vec2f()const
  {
    return vec2f(x,y);
  }
  vec2i operator+()const
  {
    return vec2i(+x,+y);
  }
  vec2i operator-()const
  {
    return vec2i(-x,-y);
  }
  friend bool operator==(const vec2i&u,const vec2i&v)
  {
    return (u.x==v.x)&&(u.y==v.y);
  }
  friend bool operator!=(const vec2i&u,const vec2i&v)
  {
    return (u.x!=v.x)||(u.y!=v.y);
  }
  static vec2i fromVec2d(const vec2d&v){return vec2i(v.x,v.y);}
};
struct Dip2i
{
public:
  int a,b;
  Dip2i(int a,int b):a(a),b(b) {};
  void Take(int x)
  {
    a=min(a,x);
    b=max(b,x);
  }
  Dip2i Norm()const
  {
    return Dip2i(min(a,b),max(a,b));
  }
  int Mag()const
  {
    return b-a;
  }
public:
  struct Transform
  {
    float x,s;
    Transform(float x,float s):x(x),s(s) {}
    Transform(const Dip2i&from,const Dip2i&to)
    {
      s=float(to.Norm().Mag())/float(from.Norm().Mag());
      x=to.a-from.a;
    }
    float operator*(int v)
    {
      return x+v*s;
    }
  };
};
struct rot2f
{
public:
  float s;
  float c;
  rot2f():s(0.0f),c(1.0f) {}
  explicit rot2f(float ang)
  {
    set(ang);
  }
  void set(float ang)
  {
    s=sinf(ang);
    c=cosf(ang);
  }
  void set_ident()
  {
    s=0.0f;
    c=1.0f;
  }
  float GetAng()const
  {
    return std::atan2(s,c);
  }
  vec2f GetXAxis()const
  {
    return vec2f(+c,+s);
  }
  vec2f GetYAxis()const
  {
    return vec2f(-s,+c);
  }
public:
  friend vec2f operator*(const rot2f&q,const vec2d&v)
  {
    return vec2f(q.c*v.x-q.s*v.y,q.s*v.x+q.c*v.y);
  }
};
class QapMat22
{
public:
  vec2f col1;
  vec2f col2;
public:
  QapMat22():col1(1,0),col2(0,1) {}
  QapMat22(const vec2f&c1,const vec2f&c2)
  {
    col1=c1;
    col2=c2;
  }
  QapMat22(float a11,float a12,float a21,float a22)
  {
    col1.x=a11;
    col1.y=a21;
    col2.x=a12;
    col2.y=a22;
  }
  explicit QapMat22(float ang)
  {
    float c=cosf(ang);
    float s=sinf(ang);
    col1.x=c;
    col2.x=-s;
    col1.y=s;
    col2.y=+c;
  }
  void set(const vec2f&c1,const vec2f&c2)
  {
    col1=c1;
    col2=c2;
  }
  void set(float ang)
  {
    float c=cosf(ang);
    float s=sinf(ang);
    col1.x=c;
    col2.x=-s;
    col1.y=s;
    col2.y=+c;
  }
  void set_ident()
  {
    col1.x = 1.0f;
    col2.x = 0.0f;
    col1.y = 0.0f;
    col2.y = 1.0f;
  }
  void set_zero()
  {
    col1.x = 0.0f;
    col2.x = 0.0f;
    col1.y = 0.0f;
    col2.y = 0.0f;
  }
  float GetAngle()const
  {
    return atan2(col1.y, col1.x);
  }
  void mul(real r){col1*=r;col2*=r;}
};
class transform2f
{
public:
  vec2f p;
  QapMat22 r;
public:
  transform2f() {}
  transform2f(const vec2f&p,const QapMat22&r):p(p),r(r) {}
  explicit transform2f(const vec2f&p):p(p) {}
  void set_ident()
  {
    p.set_zero();
    r.set_ident();
  }
  void set(const vec2d&p,float ang)
  {
    this->p=p;
    this->r.set(ang);
  }
  float getAng()const
  {
    return atan2(r.col1.y,r.col1.x);
  }
public:
  friend vec2f operator*(const transform2f&T,const vec2f&v)
  {
    float x=(+T.r.col1.x*v.x+T.r.col2.x*v.y)+T.p.x;
    float y=(+T.r.col1.y*v.x+T.r.col2.y*v.y)+T.p.y;
    return vec2f(x,y);
  }
};
const vec2d vec2d_zero(0.0,0.0);
const vec2i vec2i_zero(0,0);
const vec2f vec2f_zero(0,0);
const rot2f rot2f_ident(0.0);
typedef vector<QapColor> ColorArray;
typedef ColorArray* PColorArray;
typedef vector<vec2d> PointArray;
typedef PointArray* PPointArray;
typedef vector<int> IntArray;
typedef IntArray* PIntArray;
inline transform2f MakeZoomTransform(const vec2d&zoom)
{
  transform2f tmp(vec2f_zero,QapMat22(vec2f(zoom.x,0.f),vec2f(0.f,zoom.y)));
  return tmp;
}
inline vec2d Vec2dEx(const real&ang,const real&mag)
{
  return vec2d(cos(ang)*mag,sin(ang)*mag);
}
inline real vec2d_cross(const vec2d&a,const vec2d&b)
{
  return a.x*b.y-a.y*b.x;
}
struct QapMat4:public D3DMATRIX
{
public:
  QapMat4() {}
  QapMat4(
    const float m00, const float m01, const float m02, const float m03,
    const float m10, const float m11, const float m12, const float m13,
    const float m20, const float m21, const float m22, const float m23,
    const float m30, const float m31, const float m32, const float m33
  )
  {
    {
      {
        m[0][0]=m00;
      }
      ;
      {
        m[0][1]=m01;
      }
      ;
      {
        m[0][2]=m02;
      }
      ;
      {
        m[0][3]=m03;
      }
      ;
    };
    {
      {
        m[1][0]=m10;
      }
      ;
      {
        m[1][1]=m11;
      }
      ;
      {
        m[1][2]=m12;
      }
      ;
      {
        m[1][3]=m13;
      }
      ;
    };
    {
      {
        m[2][0]=m20;
      }
      ;
      {
        m[2][1]=m21;
      }
      ;
      {
        m[2][2]=m22;
      }
      ;
      {
        m[2][3]=m23;
      }
      ;
    };
    {
      {
        m[3][0]=m30;
      }
      ;
      {
        m[3][1]=m31;
      }
      ;
      {
        m[3][2]=m32;
      }
      ;
      {
        m[3][3]=m33;
      }
      ;
    };
  }
public:
  friend QapMat4 operator+(const QapMat4&m,const QapMat4&n)
  {
    QapMat4 O;
    for (int i=0;i<4;i++)for (int j=0;j<4;j++)O.m[i][j]=m.m[i][j]+n.m[i][j];
    return O;
  }
  friend QapMat4 operator-(const QapMat4&m,const QapMat4&n)
  {
    QapMat4 O;
    for (int i=0;i<4;i++)for (int j=0;j<4;j++)O.m[i][j]=m.m[i][j]-n.m[i][j];
    return O;
  }
  friend QapMat4 operator-(const QapMat4&m)
  {
    QapMat4 O;
    for (int i=0;i<4;i++)for (int j=0;j<4;j++)O.m[i][j]=-m.m[i][j];
    return O;
  }
  friend QapMat4 operator*(const QapMat4&m,const QapMat4&n)
  {
    return QapMat4(
          (m.m[0][0]*n.m[0][0]+m.m[0][1]*n.m[1][0]+m.m[0][2]*n.m[2][0]+m.m[0][3]*n.m[3][0]),(m.m[0][0]*n.m[0][1]+m.m[0][1]*n.m[1][1]+m.m[0][2]*n.m[2][1]+m.m[0][3]*n.m[3][1]),(m.m[0][0]*n.m[0][2]+m.m[0][1]*n.m[1][2]+m.m[0][2]*n.m[2][2]+m.m[0][3]*n.m[3][2]),(m.m[0][0]*n.m[0][3]+m.m[0][1]*n.m[1][3]+m.m[0][2]*n.m[2][3]+m.m[0][3]*n.m[3][3]),
          (m.m[1][0]*n.m[0][0]+m.m[1][1]*n.m[1][0]+m.m[1][2]*n.m[2][0]+m.m[1][3]*n.m[3][0]),(m.m[1][0]*n.m[0][1]+m.m[1][1]*n.m[1][1]+m.m[1][2]*n.m[2][1]+m.m[1][3]*n.m[3][1]),(m.m[1][0]*n.m[0][2]+m.m[1][1]*n.m[1][2]+m.m[1][2]*n.m[2][2]+m.m[1][3]*n.m[3][2]),(m.m[1][0]*n.m[0][3]+m.m[1][1]*n.m[1][3]+m.m[1][2]*n.m[2][3]+m.m[1][3]*n.m[3][3]),
          (m.m[2][0]*n.m[0][0]+m.m[2][1]*n.m[1][0]+m.m[2][2]*n.m[2][0]+m.m[2][3]*n.m[3][0]),(m.m[2][0]*n.m[0][1]+m.m[2][1]*n.m[1][1]+m.m[2][2]*n.m[2][1]+m.m[2][3]*n.m[3][1]),(m.m[2][0]*n.m[0][2]+m.m[2][1]*n.m[1][2]+m.m[2][2]*n.m[2][2]+m.m[2][3]*n.m[3][2]),(m.m[2][0]*n.m[0][3]+m.m[2][1]*n.m[1][3]+m.m[2][2]*n.m[2][3]+m.m[2][3]*n.m[3][3]),
          (m.m[3][0]*n.m[0][0]+m.m[3][1]*n.m[1][0]+m.m[3][2]*n.m[2][0]+m.m[3][3]*n.m[3][0]),(m.m[3][0]*n.m[0][1]+m.m[3][1]*n.m[1][1]+m.m[3][2]*n.m[2][1]+m.m[3][3]*n.m[3][1]),(m.m[3][0]*n.m[0][2]+m.m[3][1]*n.m[1][2]+m.m[3][2]*n.m[2][2]+m.m[3][3]*n.m[3][2]),(m.m[3][0]*n.m[0][3]+m.m[3][1]*n.m[1][3]+m.m[3][2]*n.m[2][3]+m.m[3][3]*n.m[3][3])
        );
  }
  friend QapMat4 operator*(const QapMat4 &m,float x)
  {
    QapMat4 O;
    for (int i=0;i<4;i++)for (int j=0;j<4;j++)O.m[i][j]=x*m.m[i][j];
    return O;
  }
};
inline QapMat4 Transpose(const QapMat4&m)
{
  return QapMat4(
        m.m[0][0],m.m[1][0],m.m[2][0],m.m[3][0],
        m.m[0][1],m.m[1][1],m.m[2][1],m.m[3][1],
        m.m[0][2],m.m[1][2],m.m[2][2],m.m[3][2],
        m.m[0][3],m.m[1][3],m.m[2][3],m.m[3][3]
      );
}
inline QapMat4 RotateZ(float angle)
{
  float c=cosf(angle),s=sinf(angle);
  return QapMat4(
        +c,+s,+0,+0,
        -s,+c,+0,+0,
        +0,+0,+1,+0,
        +0,+0,+0,+1
      );
}
inline QapMat4 Translate(const float x,const float y,const float z)
{
  return QapMat4(
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        x,y,z,1
      );
}
inline QapMat4 Scale(const float x,const float y,const float z)
{
  return QapMat4(
        x,0,0,0,
        0,y,0,0,
        0,0,z,0,
        0,0,0,1
      );
}
inline QapMat4 Identity4()
{
  return QapMat4(
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        0,0,0,1
      );
}

#include "t_quad.inl"

class CrutchIO{
public:
  static void SAY(...){}
public:
  static bool FileExist(const string&FN)
  {
    std::fstream f;
    f.open(FN.c_str(),std::ios::in|std::ios::binary);
    return f.is_open();
  }
private:
  static size_t FileLength(iostream&f)
  {
    using namespace std;
    f.seekg(0,ios::end);
    auto L=f.tellg();
    f.seekg(0,ios::beg);
    return size_t(L);
  };
public:
  size_t pos;
  string mem;
  CrutchIO():mem(""),pos(0){};
  bool LoadFile(const string&FN)
  {
    using namespace std;
    fstream f;
    f.open(FN.c_str(),ios::in|ios::binary);
    if(!f)return false;
    auto L=FileLength(f);
    mem.resize(L);
    if(L)f.read(&mem[0],L);
    //printf("f->size=%i\n",L);
    //printf("f->Chcount=%i\n",f._Chcount);
    f.close(); pos=0;
    SAY("'"+FN+"' : "+"["+IToS(L)+"]");
    return true;
  };
  bool SaveFile(const string&FN)
  {
    using namespace std;
    fstream f;
    f.open(FN.c_str(),ios::out|ios::binary);
    if(!f)return false;
    if(!mem.empty())f.write(&mem[0],mem.size());
    f.close(); pos=0; auto L=mem.size();
    SAY("'"+FN+"' : "+"["+IToS(L)+"]");
    return true;
  };
  void read(char*c,int count)
  {
    for(int i=0;i<count;i++)c[i]=mem[pos++];//FIXME: тут можно юзать memcpy
  };
  void write(char*c,int count)
  {
    //mem.reserve(max(mem.capacity(),mem.size()+count));
    int n=mem.size();
    mem.resize(n+count);//Hint: resize гарантировано копирует содержимое.
    for(int i=0;i<count;i++)mem[n+i]=c[i];//FIXME: тут можно юзать memcpy
    pos+=count;
  };
};
//-------------------------------------------//
class QapIO{
public:
  QapIO(){}
public:
  virtual void SavePOD(void*p,int count)=0;
  virtual void LoadPOD(void*p,int count)=0;
  virtual bool TryLoad(int count)=0;
  virtual void Crash()=0;
  virtual bool IsCrashed()=0;
  virtual bool IsSizeIO()=0;
  virtual int GetSize()=0;
  virtual void WriteTo(QapIO&ref)=0;
public:
  #define LIST(F)F(int)F(unsigned int)F(char)F(unsigned char)F(bool)F(int64)F(uint64)F(float)F(real)F(short)F(unsigned short)F(vec2i)F(vec2d)F(vec2f)
  #define F(TYPE)void load(TYPE&ref){if(!TryLoad(sizeof(ref))){Crash();return;}LoadPOD(&ref,sizeof(ref));}
  LIST(F)
  #undef F
  #define F(TYPE)void save(TYPE&ref){SavePOD(&ref,sizeof(ref));}
  LIST(F)
  #undef F
  #undef LIST
  void load(std::string&ref)
  {
    int size=0;
    load(size);
    if(size<0){Crash();return;}
    if(!size){ref.clear();return;}
    if(!TryLoad(size)){Crash();return;}
    ref.resize(size);
    LoadPOD(&ref[0],size);
  }
  void save(std::string&ref)
  {
    int size=ref.size();
    save(size);
    if(!size)return;
    SavePOD(&ref[0],size);
  }
  template<class TYPE>
  void load(std::vector<TYPE>&ref)
  {
    int size=0;
    load(size);
    if(size<0){Crash();return;}
    ref.resize(size);
    for(int i=0;i<size;i++){
      load(ref[i]);
    }
  }
  template<class TYPE>
  void load_as_pod(std::vector<TYPE>&ref)
  {
    int size=0;
    load(size);
    if(size<0){Crash();return;}
    ref.resize(size);
    for(int i=0;i<size;i++){
      LoadPOD(&ref[i],sizeof(TYPE));
    }
  }
  template<class TYPE>
  void save(std::vector<TYPE>&ref)
  {
    int size=ref.size();
    save(size);
    if(!size)return;
    for(int i=0;i<size;i++){
      save(ref[i]);
    }
  }
  template<class TYPE>
  void save_as_pod(std::vector<TYPE>&ref)
  {
    int size=ref.size();
    save(size);
    if(!size)return;
    for(int i=0;i<size;i++){
      SavePOD(&ref[i],sizeof(TYPE));
    }
  }
  void write_raw_string(string&s){if(s.empty())return;SavePOD((void*)&s[0],s.size());}
};
//-------------------------------------------//
class TDataIO:public QapIO{
public:
  CrutchIO IO;
  bool crashed;
  TDataIO():crashed(false),QapIO(){}
  //TDataIO(const TDataIO&)=delete;
  //TDataIO(TDataIO&)=delete;
  //TDataIO(TDataIO&&)=delete;
  //void operator=(const TDataIO&)=delete;
  //void operator=(TDataIO&)=delete;
  //void operator=(TDataIO&&)=delete;
public:
  void SavePOD(void*p,int count)
  {
    this->IO.write((char*)p,count);
  }
  void LoadPOD(void*p,int count)
  {
    int max_count=int(this->IO.mem.size())-int(this->IO.pos);
    if(count>max_count)
    {
      QapAssert(count<=max_count);
      return;
    }
    this->IO.read((char*)p,count);
  }
  bool TryLoad(int count)
  {
    auto max_size=int(IO.mem.size())-int(IO.pos);
    return (count>=0)&&(max_size>=count);
  }
  void Crash()
  {
    IO.pos=IO.mem.size();
    crashed=true;
  }
  bool IsCrashed()
  {
    return crashed;
  }
  bool IsSizeIO()
  {
    return false;
  }
  int GetSize()
  {
    return IO.mem.size();
  }
  void SaveTo(QapIO&Stream)
  {
    int size=IO.mem.size();
    Stream.SavePOD(&size,sizeof(size));
    if(!size)return;
    Stream.SavePOD(&IO.mem.front(),size);
  }
  void LoadFrom(QapIO&Stream)
  {
    int size;
    Stream.LoadPOD(&size,sizeof(size));
    if(!size)return;
    IO.mem.resize(size);
    Stream.LoadPOD(&IO.mem.front(),size);
  }
  void WriteTo(QapIO&ref)
  {
    ref.write_raw_string(IO.mem);
  }
};
//-------------------------------------------//
class TSizeIO:public QapIO{
public:
  int size;
  bool crashed;
public:
  TSizeIO():size(0),crashed(false),QapIO(){}
  void SavePOD(void*p,int count){size+=count;}
  void LoadPOD(void*p,int count){QapNoWay();Crash();}
  bool TryLoad(int count){QapNoWay();Crash();return false;}
  void Crash(){crashed=true;}
  bool IsCrashed(){return crashed;}
  bool IsSizeIO(){return true;}
  int GetSize()
  {
    return size;
  }
  void WriteTo(QapIO&ref)
  {
    if(!ref.IsSizeIO()){QapNoWay();Crash();return;}
    ref.SavePOD(nullptr,size);
  }
};

enum TMouseButton
{
  mbLeft=257,
  mbRight=258,
  mbMiddle=259,
};
template<class TYPE>struct Sys$$;

class QapKeyboard
{
public:
  struct TKeyState
  {
    static const int MAX_KEY=263;
    bool data[MAX_KEY];
    TKeyState()
    {
      SetToDef();
    }
    void SetToDef()
    {
      for (int i=0;i<MAX_KEY;i++)data[i]=false;
    }
    bool&operator[](int index)
    {
      if(!InDip<int>(0,index,MAX_KEY-1))
      {
        QapDebugMsg("bad index");
        static bool tmp;
        return tmp;
      }
      return data[index];
    }
    bool&operator()(int index)
    {
      if(!InDip<int>(0,index,MAX_KEY-1))
      {
        QapDebugMsg("bad index");
        static bool tmp;
        return tmp;
      }
      return data[index];
    }
    const bool&operator()(int index)const
    {
      if(!InDip<int>(0,index,MAX_KEY-1))
      {
        QapDebugMsg("bad index");
        static bool tmp;
        return tmp;
      }
      return data[index];
    }
    const bool&operator[](int index)const
    {
      if(!InDip<int>(0,index,MAX_KEY-1))
      {
        QapDebugMsg("bad index");
        static bool tmp;
        return tmp;
      }
      return data[index];
    }
  };
public:
public:
  typedef QapKeyboard SelfClass;
public:
  #define DEF_PRO_TEMPLATE_DATAIO()
  #define DEF_PRO_CLASSNAME()QapKeyboard
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(char,event_type,'?')\
  ADD(vec2i,mpos,$)\
  ADD(int,zDelta,0)\
  ADD(int,LastKey,0)\
  ADD(char,LastChar,0)\
  ADD(bool,News,false)\
  ADD(bool,upd_called,false)\
  ADD(TKeyState,Down,$)\
  ADD(TKeyState,Changed,$)\
  //===
  #include "defprovar.inl"
  //===
public:
  struct t_raw{
    char event_type='?';
    vec2i mpos;
    int zDelta=0;
    int LastKey=0;
    char LastChar=0;
    bool News=false;
    bool upd_called=false;
    TKeyState Down;
    TKeyState Changed;
    static void static_assert_holder(){
      static_assert(sizeof(SelfClass)==sizeof(t_raw),"sizeof(SelfClass)==sizeof(t_raw)?");
    }
  };
  void KeyUpdate(int Key,bool Value)
  {
    event_type='K';
    upd_called=true;
    if(Value)LastKey=Key;
    Down[Key]=Value;
    Changed[Key]=true;
  }
  void CharUpdate(char c)
  {
    event_type='C';
    LastChar=c;
    News=true;
    upd_called=false;
  }
  void Sync()
  {
    zDelta=0;
    this->News=false;
    Changed.SetToDef();
  }
  bool OnDown(int index)const
  {
    return Changed[index]&&Down[index];
  }
  bool OnUp(int index)const
  {
    return Changed[index]&&!Down[index];
  }
  vec2d get_dir_from_wasd_and_arrows()const
  {
    vec2d dp=vec2d_zero;
    auto dir_x=vec2d(1,0);
    auto dir_y=vec2d(0,1);
    #define F(dir,key_a,key_b)if(Down[key_a]||Down[key_b]){dp+=dir;}
    F(-dir_x,VK_LEFT,'A');
    F(+dir_x,VK_RIGHT,'D');
    F(+dir_y,VK_UP,'W');
    F(-dir_y,VK_DOWN,'S');
    #undef F
    return dp;
  }
  void update(const vector<QapKeyboard::t_raw>&arr)
  {
    auto&kb=*this;
    // Сбрасываем накопленные изменения перед применением пачки событий,
    // но сохраняем текущее состояние Down как базу.
    kb.Changed.SetToDef();
    /*kb.LastKey = 0;
    kb.LastChar = 0;
    kb.News = false;
    kb.upd_called = false;*/

    for (auto& ex : arr)
    {
      auto& ckb = (QapKeyboard&)ex;

      // --- 1. Применяем Down: последнее состояние для каждой клавиши ---
      // (если события идут в хронологическом порядке, последнее перезапишет предыдущее)
      for (int i = 0; i < QapKeyboard::TKeyState::MAX_KEY; ++i)
      {
        /*
        t=0
        A0:d=0 c=0
        B0:d=0 c=0
        A1:d=0 c=0
        t=1
        A1:d=0 c=0
        B1:d=1 c=1
        A2:d=1 c=1
        t=2
        A2:d=1 c=1
        B2:d=0 c=1
        A3a:d=1 c=1 // пропускаем отжатие - плохо, вот так делаем.
        A3b:d=0 c=1 // пропускаем нажатие v1 - плохо, или так?
        A3c:d=0 c=0 // пропускаем всё - плохо
        A3d:d=1 c=0 // пропускаем нажатие v2 - плохо
        t=3
        A3b:d=1 c=1
        B3 :d=0 c=0
        A4 :d=1 c=1
        t=4
        A5:d=1 c=1
        B3:d=0 c=0
        A6:d=1 c=1
        sync
        A6 :d=1 c=0
        */
        if (ckb.Changed[i]){
          if(ckb.Down[i]){
            kb.Down[i]=true;
          }else{
            if(kb.Down[i]&&kb.Changed[i]&&!ckb.Down[i])kb.Down[i]=false;
          }
          kb.Changed[i]=true;
        }else{
          //kb.Down[i]    = ckb.Down[i];
          //kb.Changed[i]    = ckb.Down[i];
        }
      }

      // --- 2. Метa-поля: берём последние непустые/актуальные ---
      if (ckb.LastKey)  kb.LastKey  = ckb.LastKey;
      if (ckb.LastChar) kb.LastChar = ckb.LastChar;
      if (ckb.News)     kb.News     = true;
      if (ckb.upd_called) kb.upd_called = true;

      // mpos / zDelta — обычно последнее значение, но zDelta стоит суммировать
      kb.mpos   = ckb.mpos;
      kb.zDelta += ckb.zDelta;
      kb.event_type = ckb.event_type;
    }
    //arr.clear();
  }
  void apply_log(const std::vector<QapKeyboard::t_raw>& log)
  {
    QapKeyboard&acc=*this;
    /*
    bool oldf5=acc.Down.data[mbRight];
    bool acdf5=oldf5;
    for (auto& raw : log) {
      auto& ckb = (QapKeyboard&)raw;
      bool ckbf5=ckb.Down[mbRight];
      acdf5=ckbf5;
    }
    if(acdf5!=oldf5){
      int gg=1;
    }*/
    // Запоминаем состояние до применения пачки
    bool oldDown[TKeyState::MAX_KEY];
    memcpy(oldDown, acc.Down.data, sizeof(oldDown));

    // Применяем ВСЕ снимки: Down — последним значением
    for (auto& raw : log) {
      auto& ckb = (QapKeyboard&)raw;
      for (int i = 0; i < TKeyState::MAX_KEY; ++i)
        acc.Down[i] = ckb.Down[i];
    }

    // Changed = изменилось ли состояние с прошлого раза, как VM читала
    acc.Changed.SetToDef();
    for (int i = 0; i < TKeyState::MAX_KEY; ++i)
      if (acc.Down[i] != oldDown[i]){
        acc.Changed[i] = true;
      }
    if(acc.OnDown(mbRight)){
      int gg=1;
    }
    
    if(log.empty())return;
    // LastKey / LastChar / mpos / zDelta — из последнего снимка
    auto& last = (QapKeyboard&)log.back();
    acc.LastKey  = last.LastKey;
    acc.LastChar = last.LastChar;
    acc.mpos     = last.mpos;
    acc.zDelta  += last.zDelta;  // zDelta суммируем
    acc.News     = last.News;
    acc.event_type = last.event_type;
  }
};

#include "qap_sys.inl"

class QapD3DPresentParameters
{
public:
public:
  typedef QapD3DPresentParameters SelfClass;
public:
  D3DPRESENT_PARAMETERS pp;
public:
  void DoReset()
  {
    {
    }
    (this->pp)=(Zero(pp));
  }
public:
  QapD3DPresentParameters(const QapD3DPresentParameters&)
  {
    QapDebugMsg("QapD3DPresentParameters"" is noncopyable");
    DoReset();
  };
  QapD3DPresentParameters()
  {
    DoReset();
  };
public:
public:
  template<class TYPE>
  static TYPE&Zero(TYPE&inout)
  {
    ZeroMemory(&inout,sizeof(inout));
    return inout;
  }
  D3DPRESENT_PARAMETERS&SetToDef(HWND hWnd,bool VSync=true)
  {
    Zero(pp);
    TScreenMode SM=GetScreenMode();
    pp.BackBufferWidth=SM.W;
    pp.BackBufferHeight=SM.H;
    pp.BackBufferFormat=D3DFMT_X8R8G8B8;
    pp.BackBufferCount=1;
    pp.EnableAutoDepthStencil=1;
    pp.AutoDepthStencilFormat=D3DFMT_D24X8;
    pp.SwapEffect=D3DSWAPEFFECT_COPY;
    pp.PresentationInterval=VSync?D3DPRESENT_INTERVAL_ONE:D3DPRESENT_INTERVAL_IMMEDIATE;
    pp.hDeviceWindow=hWnd;
    pp.Windowed=true;
    pp.FullScreen_RefreshRateInHz=pp.Windowed?0:SM.Freq;
    return pp;
  }
};
class QapD3D9
{
public:
public:
  typedef QapD3D9 SelfClass;
public:
  IDirect3D9* pD3D;
public:
  void DoReset()
  {
    {
    }
    (this->pD3D)=(nullptr);
  }
public:
  QapD3D9(const QapD3D9&)
  {
    QapDebugMsg("QapD3D9"" is noncopyable");
    DoReset();
  };
  QapD3D9()
  {
    DoReset();
  };
public:
public:
  QapD3D9(QapD3D9&&Ref)
  {
    DoReset();
    oper_set(std::move(Ref));
  }
  ~QapD3D9()
  {
    Free();
  }
public:
  void oper_set(QapD3D9&&Ref)
  {
    Free();
    this->pD3D=Ref.pD3D;
    Ref.pD3D=nullptr;
  }
public:
  void operator=(QapD3D9&&Ref)
  {
    oper_set(std::move(Ref));
  }
public:
  void Init()
  {
    Free();
    pD3D=Direct3DCreate9(D3D_SDK_VERSION);
    if(!pD3D)
    {
      QapDebugMsg("Cannot create Direct3D9");
      return;
    }
  }
  void Free()
  {
    if(pD3D)pD3D->Release();
  }
};
class QapD3D9Resource
{
public:
  virtual void OnLost()=0;
  virtual void OnReset()=0;
};
class QapD3D9ResourceList
{
public:
public:
  typedef QapD3D9ResourceList SelfClass;
public:
  vector<QapD3D9Resource*> Arr;
  bool Lost;
public:
  void DoReset()
  {
    {
    }
    (this->Arr)=(vector<QapD3D9Resource*>());
    (this->Lost)=(false);
  }
public:
  QapD3D9ResourceList(const QapD3D9ResourceList&)
  {
    QapDebugMsg("QapD3D9ResourceList"" is noncopyable");
    DoReset();
  };
  QapD3D9ResourceList()
  {
    DoReset();
  };
public:
public:
  QapD3D9ResourceList(QapD3D9ResourceList&&Ref)
  {
    DoReset();
    oper_set(std::move(Ref));
  }
  ~QapD3D9ResourceList()
  {
    Free();
  }
public:
  void oper_set(QapD3D9ResourceList&&Ref)
  {
    Free();
    {
      this->Arr=std::move(Ref.Arr);
    }
    {
      this->Lost=std::move(Ref.Lost);
    }
  }
public:
  void operator=(QapD3D9ResourceList&&Ref)
  {
    oper_set(std::move(Ref));
  }
public:
  void Free()
  {
    Lost=false;
    QapAssert(Arr.empty());
  }
public:
  void OnLost()
  {
    Lost=true;
    for (int i=0;i<Arr.size();i++)
    {
      auto&ex=Arr[i];
      ex->OnLost();
    }
  }
  void OnReset()
  {
    Lost=false;
    for (int i=0;i<Arr.size();i++)
    {
      auto&ex=Arr[i];
      ex->OnReset();
    }
  }
public:
  bool HasRes(QapD3D9Resource*pRes,int*pIndex=nullptr)
  {
    for (int i=0;i<Arr.size();i++)
    {
      auto&ex=Arr[i];
      if(ex!=pRes)continue;
      if(pIndex)*pIndex=i;
      return true;
    }
    if(pIndex)*pIndex=-1;
    return false;
  }
  void Reg(QapD3D9Resource*pRes)
  {
    QapAssert(bool(pRes));
    QapAssert(!HasRes(pRes));
    Arr.push_back(pRes);
  }
  void UnReg(QapD3D9Resource*pRes)
  {
    int i=-1;
    bool flag=HasRes(pRes,&i);
    if(!flag)
    {
      QapAssert(flag);
      return;
    }
    std::swap(Arr[i],Arr.back());
    Arr.pop_back();
  }
};
class QapD3DDev9
{
public:
public:
  typedef QapD3DDev9 SelfClass;
public:
  QapD3DPresentParameters PresParams;
  IDirect3DDevice9* pDev;
  QapD3D9ResourceList Resources;
  bool DrawPass;
public:
  void DoReset()
  {
    {
    }
    (this->PresParams)=(QapD3DPresentParameters());
    (this->pDev)=(nullptr);
    (this->Resources)=(QapD3D9ResourceList());
    (this->DrawPass)=(false);
  }
public:
  QapD3DDev9(const QapD3DDev9&)
  {
    QapDebugMsg("QapD3DDev9"" is noncopyable");
    DoReset();
  };
  QapD3DDev9()
  {
    DoReset();
  };
public:
public:
  QapD3DDev9(QapD3DDev9&&Ref)
  {
    DoReset();
    oper_set(std::move(Ref));
  }
  ~QapD3DDev9()
  {
    Free();
  }
public:
  void oper_set(QapD3DDev9&&Ref)
  {
    Free();
    {
      this->PresParams=std::move(Ref.PresParams);
    }
    {
      this->pDev=std::move(Ref.pDev);
      Ref.pDev=nullptr;
    }
    {
      this->Resources=std::move(Ref.Resources);
    }
  }
public:
  void operator=(QapD3DDev9&&Ref)
  {
    oper_set(std::move(Ref));
  }
public:
  void Init(HWND hWnd,QapD3D9&D3D)
  {
    QapAssert(D3D.pD3D);
    Free();
    D3D.pD3D->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,hWnd,D3DCREATE_SOFTWARE_VERTEXPROCESSING,&PresParams.pp,&pDev);
    if(!pDev)
    {
      QapDebugMsg("Cannot create Direct3DDevice9");
      return;
    }
  }
  void Free()
  {
    if(pDev)pDev->Release();
  }
public:
  void ResetStates()
  {
    pDev->SetRenderState(D3DRS_LIGHTING,false);
    pDev->SetRenderState(D3DRS_ZENABLE,false);
    pDev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    pDev->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);//D3DTEXF_LINEAR
    pDev->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);//D3DTEXF_LINEAR
    pDev->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP);
    pDev->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_WRAP);
    pDev->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_LINEAR);//D3DTEXF_LINEAR
  }
public:
  bool BeginScene()
  {
    if(Resources.Lost)
    {
      EndScene();
      return false;
    };
    pDev->BeginScene();
    DrawPass=true;
    ResetStates();
    return true;
  }
  bool EndScene()
  {
    DrawPass=false;
    if(Resources.Lost)
    {
      HRESULT hr=pDev->TestCooperativeLevel();
      if(hr!=D3DERR_DEVICENOTRESET)return false;
      pDev->Reset(&PresParams.pp);
      Resources.OnReset();
      return false;
    };
    pDev->EndScene();
    return !Resources.Lost;
  }
  bool Present(const RECT*pSource=nullptr,const RECT*pDest=nullptr)
  {
    if(!Resources.Lost)
    {
      Resources.Lost=D3DERR_DEVICELOST==pDev->Present(pSource,pDest,NULL,NULL);
      if(Resources.Lost)Resources.OnLost();
    }
    return !Resources.Lost;
  }
public:
  enum BlendType
  {
    BT_NONE,
    BT_SUB,
    BT_ADD,
  };
  enum AlphaType
  {
    AM_NONE,
    AM_GEQUAL_ONE,
    AM_NEQUAL_MAX,
  };
public:
  void Blend(BlendType Mode)
  {
    pDev->SetRenderState(D3DRS_ALPHABLENDENABLE,Mode!=BT_NONE);
    if(Mode==BT_NONE)return;
    if(Mode==BT_SUB)
    {
      pDev->SetTextureStageState( 0, D3DTSS_TEXCOORDINDEX, 0 );
      pDev->SetTextureStageState(0, D3DTSS_COLOROP,  D3DTOP_MODULATE);
      pDev->SetTextureStageState(0, D3DTSS_COLORARG1,D3DTA_TEXTURE);
      pDev->SetTextureStageState(0, D3DTSS_COLORARG2,D3DTA_DIFFUSE);
      pDev->SetTextureStageState(0, D3DTSS_ALPHAOP,  D3DTOP_MODULATE);
      pDev->SetTextureStageState(0, D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
      pDev->SetTextureStageState(0, D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
      pDev->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);
      pDev->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
      pDev->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
      return;
    }
    if(Mode==BT_ADD)
    {
      pDev->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
      pDev->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
      return;
    }
  }
  void Alpha(AlphaType Mode)
  {
    pDev->SetRenderState(D3DRS_ALPHATESTENABLE,Mode!=AM_NONE);
    if(Mode==AM_NONE)return;
    if(Mode==AM_GEQUAL_ONE)
    {
      pDev->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_GREATEREQUAL);
      pDev->SetRenderState(D3DRS_ALPHAREF,1);
      return;
    }
    if(Mode==AM_NEQUAL_MAX)
    {
      pDev->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_NOTEQUAL);
      pDev->SetRenderState(D3DRS_ALPHAREF,255);
      return;
    }
  }
public:
  static void OrthoLH(D3DMATRIX&out,float w,float h,float zn,float zf)
  {
    QapMat4 mat=QapMat4(
          2.0/w,0,0,0,
          0,2.0/h,0,0,
          0,0,1/(zf-zn),0,
          0,0,-zn/(zf-zn),1
        );
    out=mat*Identity4();
  }
  void Set2D(vec2d CamPos=vec2d(0.0,0.0),real zoom=1.0,real ang=0.0,vec2i*pSize=nullptr)
  {
    auto&pp=PresParams.pp;
    vec2i v=pSize?*pSize:vec2i(pp.BackBufferWidth,pp.BackBufferHeight);
    QapMat4 matProj(Identity4());
    QapMat4 matView(Identity4());
    if((v.x%2)||(v.y%2))
    {
      if(v.x%2)CamPos.x+=0.5f;
      if(v.y%2)CamPos.y+=0.5f;
    }
    QapMat4 matWorld(Translate(-CamPos.x,-CamPos.y,0)*Scale(zoom,zoom,1.0)*RotateZ(ang));
    OrthoLH(matProj,float(v.x),float(v.y),-1.0,1.0);
    pDev->SetTransform(D3DTS_PROJECTION,&matProj);
    pDev->SetTransform(D3DTS_VIEW,&matView);
    pDev->SetTransform(D3DTS_WORLD,&matWorld);
  }
  void Clear2D(const QapColor&Color)
  {
    pDev->Clear(0,NULL,D3DCLEAR_TARGET,Color,1.0f,0);
  }
  void Clear3D(const QapColor&Color)
  {
    pDev->Clear(0,NULL,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,Color,std::numeric_limits<float>::max(),0);//std::numeric_limits<float>::max(),0);
  }
};

#pragma once
#pragma warning(disable:4482)
class QapDev
{
public:
  class TDynamicResource:public QapD3D9Resource
  {
  public:
    typedef QapDev OwnerClass;
    void operator=(OwnerClass*pOwner)
    {
      this->pOwner=pOwner;
    }
  public:
    TDynamicResource():pOwner(nullptr),flag(false),pDev(nullptr)
    {
      if(pDev)pDev->Resources.Reg(this);
    };
    ~TDynamicResource()
    {
      if(pDev)pDev->Resources.UnReg(this);
    };
  public:
    void Mount(OwnerClass*pOwner,QapD3DDev9*pDev)
    {
      QapAssert(pOwner);
      QapAssert(pDev);
      this->pOwner=pOwner;
      this->pDev=pDev;
      if(pDev)pDev->Resources.Reg(this);
    }
    void operator=(TDynamicResource&&ref){
      this->pDev=ref.pDev;ref.pDev=0;
      this->pOwner=ref.pOwner;ref.pOwner=0;
      this->flag=ref.flag;ref.flag=false;
    }
  public:
    QapD3DDev9*pDev;
    OwnerClass*pOwner;
    bool flag;
    void OnLost()
    {
      if(pOwner)
      {
        flag=bool(pOwner->VB);
        pOwner->Free();
      }
      else
      {
        QapDebugMsg("fail");
        flag=false;
      }
    }
    void OnReset()
    {
      if(pOwner&&flag)pOwner->ReInit();
    }
  };
public:
  struct Ver
  {
    float x,y,z;
    QapColor color;
    float tu,tv;
    Ver():x(0),y(0),z(0),tu(0),tv(0) {}
    Ver(float x,float y,const QapColor&color,float u=0.0,float v=0.0):x(x),y(y),z(0),color(color),tu(u),tv(v) {}
    Ver(const vec2f&pos,const QapColor&color,float u=0.0,float v=0.0):x(pos.x),y(pos.y),z(0),color(color),tu(u),tv(v) {}
    Ver(const vec2f&pos,const QapColor&color,const vec2f&texcoord):x(pos.x),y(pos.y),z(0),color(color),tu(texcoord.x),tv(texcoord.y) {}
    vec2f&get_pos()
    {
      return *(vec2f*)&x;
    }
    vec2f&get_pos()const
    {
      return *(vec2f*)&x;
    }
    vec2f&get_tpos()
    {
      return *(vec2f*)&tu;
    }
    vec2f&get_tpos()const
    {
      return *(vec2f*)&tu;
    }
  };
  struct BatchScope
  {
    QapDev&RD;
    bool flag;
    BatchScope(QapDev&RD):RD(RD)
    {
      flag=!RD.Batching;
      if(flag)RD.BeginBatch();
    }
    ~BatchScope()
    {
      if(flag)RD.EndBatch();
    }
  };
  struct BatchScopeEx
  {
    QapDev&RD;
    bool flag;
    bool drawpass;
    BatchScopeEx(QapDev&RD,bool drawpass):RD(RD)
    {
      if(!drawpass)return;
      flag=!RD.Batching;
      if(flag)RD.BeginBatch();
    }
    ~BatchScopeEx()
    {
      if(!drawpass)return;
      if(flag)RD.EndBatch();
    }
  };
  struct ViewportScope
  {
    QapDev&RD;
    const t_quad&viewport;
    bool auto_clamp;
    int vpos;
    ViewportScope(QapDev&RD,const t_quad&viewport):RD(RD),viewport(viewport),vpos(0)
    {
      vpos=0;
      auto_clamp=RD.auto_clamp;
      if(auto_clamp)vpos=RD.VPos;
      RD.push_viewport(viewport);
    }
    ~ViewportScope()
    {
      if(auto_clamp)
      {
        for(int i=vpos;i<RD.VPos;i++)
        {
          auto&p=RD.VBA[i].get_pos();
          p=RD.viewport.clamp(p);
        }
      }
      RD.pop_viewport();
    }
  };
public:
  typedef QapD3DDev9::BlendType BlendType;
  typedef QapD3DDev9::AlphaType AlphaType;
public:
public:
  typedef QapDev SelfClass;
public:
  TDynamicResource DynRes;
  IDirect3DDevice9* pDev;
  IDirect3DVertexBuffer9* VB;
  IDirect3DIndexBuffer9* IB;
  Ver* VBA;
  int* IBA;
  QapColor color;
  int VPos;
  int IPos;
  int MaxVPos;
  int MaxIPos;
  int DIPs;
  int Verts;
  int Tris;
  BlendType BlendMode;
  AlphaType AlphaMode;
  bool Batching;
  bool Textured;
  transform2f xf;
  transform2f txf;
  vector<t_quad> stack;
  t_quad viewport;
  bool use_viewport;
  bool use_xf;
  bool auto_clamp;
public:
  void DoReset()
  {
    {
    }
    (this->DynRes)=(this);
    (this->pDev)=(nullptr);
    (this->VB)=(nullptr);
    (this->IB)=(nullptr);
    (this->VBA)=(nullptr);
    (this->IBA)=(nullptr);
    (this->color)=(0xFFFFFFFF);
    (this->VPos)=(0);
    (this->IPos)=(0);
    (this->MaxVPos)=(0);
    (this->MaxIPos)=(0);
    (this->DIPs)=(0);
    (this->Verts)=(0);
    (this->Tris)=(0);
    (this->BlendMode)=(BlendType::BT_SUB);
    (this->AlphaMode)=(AlphaType::AM_NONE);
    (this->Batching)=(false);
    (this->Textured)=(false);
    detail::FieldTryDoReset(this->xf);
    detail::FieldTryDoReset(this->txf);
    //... added ...
    (this->use_viewport=false);
    (this->use_xf=false);
    (this->auto_clamp=false);
  }
public:
  QapDev(const QapDev&)
  {
    QapDebugMsg("QapDev"" is noncopyable");
    DoReset();
  };
  QapDev()
  {
    DoReset();
  };
public:
protected:
  static const DWORD FVF=D3DFVF_XYZ|D3DFVF_DIFFUSE|D3DFVF_TEX1;
public:
  ~QapDev()
  {
    Free();
  }
public:
  void ReInit()
  {
    Init(MaxVPos,MaxIPos);
  }
  void MountDev(QapD3DDev9&Dev)
  {
    this->pDev=Dev.pDev;
    this->DynRes.Mount(this,&Dev);
  }
  void Init(int VCount,int ICount)
  {
    if(!VB)
    {
      MaxVPos=VCount;
      MaxIPos=ICount;
      pDev->CreateVertexBuffer(VCount*sizeof(Ver),D3DUSAGE_DYNAMIC,FVF,D3DPOOL_DEFAULT,&VB,NULL);
      pDev->CreateIndexBuffer(ICount*sizeof(int),D3DUSAGE_DYNAMIC,D3DFMT_INDEX32,D3DPOOL_DEFAULT,&IB,NULL);
      VBA=0;
      IBA=0;
      VPos=0;
      IPos=0;
      DIPs=0;
      Verts=0;
      Tris=0;
      xf.set_ident();
      txf.set_ident();
    };
  }
  void Free()
  {
    if(VB)
    {
      VB->Release();
      VB=nullptr;
      VBA=nullptr;
    }
    if(IB)
    {
      IB->Release();
      IB=nullptr;
      IBA=nullptr;
    }
    VPos=0;
    IPos=0;
    Batching=false;
    BlendMode=BlendType::BT_SUB;
    AlphaMode=AlphaType::AM_NONE;
  };
public:
  void ResetStates()
  {
    pDev->SetRenderState(D3DRS_LIGHTING,false);
    pDev->SetRenderState(D3DRS_ZENABLE,true);
    pDev->SetRenderState(D3DRS_CULLMODE,D3DCULL_CW);
    pDev->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
    pDev->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
    pDev->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP);
    pDev->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_WRAP);
    pDev->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_LINEAR);
  }
public:
  bool DrawPass(){return this->DynRes.pDev->DrawPass;}
  void BeginBatch()
  {
    QapAssert(DrawPass());
    Batching=true;
    VBA=0;
    IBA=0;
    VPos=0;
    IPos=0;
    if(!IB||!VB)return;
    IB->Lock(0,sizeof(int)*MaxIPos,(void **)&IBA,0);
    VB->Lock(0,sizeof(Ver)*MaxVPos,(void **)&VBA,0);
  };
  void EndBatch()
  {
    Batching=false;
    if(!IB||!VB)return;
    IB->Unlock();
    VB->Unlock();
    if(VPos&&IPos)
    {
      DIP();
    }
    VBA=0;
    IBA=0;
  }
  void DIP()
  {
    pDev->SetFVF(FVF);
    pDev->SetStreamSource(0,VB,0,sizeof(Ver));
    pDev->SetIndices(IB);
    pDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,VPos,0,IPos/3);
    DIPs++;
    Verts+=VPos;
    Tris+=IPos/3;
  }
  bool IsBatching()
  {
    return Batching;
  }
  int GetIPos()
  {
    return IPos;
  }
  int GetVPos()
  {
    return VPos;
  }
  int GetDIPs()
  {
    return DIPs;
  }
  int GetVerts()
  {
    return Verts;
  }
  int GetTris()
  {
    return Tris;
  }
  const QapColor&GetColor()
  {
    return color;
  }
  void push_viewport(const t_quad&quad)
  {
    stack.push_back(viewport);
    viewport=quad;
  }
  void pop_viewport()
  {
    QapAssert(!stack.empty());
    viewport=stack.back();
    stack.pop_back();
  }
  void NextFrame()
  {
    QapAssert(stack.empty());
    DIPs=0;
    Verts=0;
    Tris=0;
    use_xf=false;
    use_viewport=false;
    SetBlendMode(BlendMode);
    SetAlphaMode(AlphaMode);
  }
public:
  void HackMode(bool Textured)
  {
    this->Textured=Textured;
  }
  template<class QAP_TEX>
  void BindTex(int Stage,QAP_TEX*pTex);
  void BindTex(int Stage,const nullptr_t)
  {
    pDev->SetTexture(Stage,nullptr);
    Textured=false;
  }
public:
  inline Ver&AddVertexRaw()
  {
    return VBA[VPos++];
  }
  inline int AddVertex(const Ver&Source)
  {
    QapAssert(VPos<MaxVPos);
    Ver&Dest=VBA[VPos];
    Dest=Source;
    if(use_xf)
    {
      vec2f&v=Dest.get_pos();
      v=xf*v;
    }
    if(use_viewport)
    {
      vec2f&v=Dest.get_pos();
      v+=viewport.pos;
    }
    if(Textured)
    {
      vec2f&v=Dest.get_tpos();
      v=txf*v;
    }
    return VPos++;
  }
  inline int AddVertex(float x,float y,const QapColor&c,float u,float v)
  {
    QapDev::Ver tmp;
    tmp.x=x;
    tmp.y=y;
    tmp.z=0;
    tmp.color=c;
    tmp.tu=u;
    tmp.tv=v;
    auto id=AddVertex(tmp);
    return id;
  }
  inline int AddVertex0(float x,float y,const QapColor&c)
  {
    QapDev::Ver tmp;
    tmp.x=x;
    tmp.y=y;
    tmp.z=0;
    tmp.color=c;
    tmp.tu=0.03125f;
    tmp.tv=0.96875f;
    auto id=AddVertex(tmp);
    return id;
  }
  inline int AddVertex0(const vec2f&pos,const QapColor&c)
  {
    QapDev::Ver tmp;
    tmp.get_pos()=pos;
    tmp.z=0;
    tmp.color=c;
    tmp.tu=0.03125f;
    tmp.tv=0.96875f;
    auto id=AddVertex(tmp);
    return id;
  }
  inline int AddVertex(const vec2f&pos,const QapColor&c,float u,float v)
  {
    QapDev::Ver tmp;
    tmp.get_pos()=pos;
    tmp.z=0;
    tmp.color=c;
    tmp.tu=u;
    tmp.tv=v;
    auto id=AddVertex(tmp);
    return id;
  }
  inline int AddVertex(const vec2f&pos,const QapColor&c,const vec2f&tpos)
  {
    QapDev::Ver tmp;
    tmp.get_pos()=pos;
    tmp.z=0;
    tmp.color=c;
    tmp.get_tpos()=tpos;
    auto id=AddVertex(tmp);
    return id;
  }
  inline void AddTris(int A,int B,int C)
  {
    QapAssert(IPos+2<MaxIPos);
    QapAssert(A>=0&&A<MaxVPos);
    QapAssert(B>=0&&B<MaxVPos);
    QapAssert(C>=0&&C<MaxVPos);
    IBA[IPos++]=A;
    IBA[IPos++]=B;
    IBA[IPos++]=C;
  };
public:
  inline void SetColor(const QapColor&C)
  {
    color=C;
  }
  inline void SetTransform(transform2f const&val)
  {
    xf=val;
  }
  inline transform2f GetTransform()
  {
    return xf;
  }
  inline void SetTextureTransform(transform2f const&val)
  {
    txf=val;
  }
  inline transform2f GetTextureTransform()
  {
    return txf;
  }
public:
  BlendType GetBlendMode()
  {
    return BlendMode;
  }
  AlphaType GetAlphaMode()
  {
    return AlphaMode;
  }
  void SetBlendMode(BlendType Mode)
  {
    DynRes.pDev->Blend(BlendMode=Mode);
  }
  void SetAlphaMode(AlphaType Mode)
  {
    DynRes.pDev->Alpha(AlphaMode=Mode);
  }
public:
  void DrawRect(const vec2d&a,const vec2d&b,int line_size)
  {
    BatchScope Scope(*this);
    {
      real x=(a.x+b.x)*0.5;
      real w=fabs(a.x-b.x);
      DrawQuad(x,a.y,line_size+w,line_size);
      DrawQuad(x,b.y,line_size+w,line_size);
      real y=(a.y+b.y)*0.5;
      real h=fabs(a.y-b.y);
      DrawQuad(a.x,y,line_size,-line_size+h);
      DrawQuad(b.x,y,line_size,-line_size+h);
    }
    int gg=1;
  }
  void DrawRectAsQuad(const vec2d&pos,const vec2d&size,int line_size)
  {
    auto hs=size*0.5;
    DrawRect(pos-hs,pos+hs,line_size);
  }
  void DrawQuadWithHalfPixelOffset(int x,int y,int w,int h)
  {
    DrawQuad(float(x)+0.5,float(y)-0.5,float(w),float(h));
  }
  void DrawQuadWithHalfPixelOffset(const vec2i&p,int w,int h)
  {
    DrawQuadWithHalfPixelOffset(p.x,p.y,w,h);
  }
  void DrawQuad0(vec2f p,float w,float h)
  {  
    DrawQuad0(p.x,p.y,w,h);
  }
  void DrawQuad0(float x,float y,float w,float h)
  {  
    BatchScope Scope(*this);
    {
      #define F(X,Y){AddVertex0(x+(X)*w,y+(Y)*h,color);}
      vec2d O(x,y);
      int n=VPos;
      F(-0.5f,-0.5f);
      F(+0.5f,-0.5f);
      F(+0.5f,+0.5f);
      F(-0.5f,+0.5f); 
      AddTris(n+1,n+0,n+3);
      AddTris(n+3,n+2,n+1);
      #undef F
    }
  }
  void DrawQuad(float x,float y,float w,float h)
  {  
    BatchScope Scope(*this);
    {
      #define F(X,Y,U,V){AddVertex(x+(X)*w,y+(Y)*h,color,U,V);}
      vec2d O(x,y);
      int n=VPos;
      F(-0.5f,-0.5f,0.0f,1.0f);
      F(+0.5f,-0.5f,1.0f,1.0f);
      F(+0.5f,+0.5f,1.0f,0.0f);
      F(-0.5f,+0.5f,0.0f,0.0f); 
      AddTris(n+1,n+0,n+3);
      AddTris(n+3,n+2,n+1);
      #undef F
    }
  }
  void DrawQuad(float x,float y,float w,float h,float a)
  {
    BatchScope Scope(*this);
    {
      vec2d OZ=Vec2dEx(a,1.0);
      vec2d O(x,y);
      int n=VPos;
      {
        AddVertex(vec2f(O+vec2d(-0.5f*w,-0.5f*h).UnRot(OZ)),color,0.0f,1.0f);
      };
      {
        AddVertex(vec2f(O+vec2d(+0.5f*w,-0.5f*h).UnRot(OZ)),color,1.0f,1.0f);
      };
      {
        AddVertex(vec2f(O+vec2d(+0.5f*w,+0.5f*h).UnRot(OZ)),color,1.0f,0.0f);
      };
      {
        AddVertex(vec2f(O+vec2d(-0.5f*w,+0.5f*h).UnRot(OZ)),color,0.0f,0.0f);
      };
      AddTris(n+1,n+0,n+3);
      AddTris(n+3,n+2,n+1);
    }
  }
  void DrawQuad(float x,float y,const vec2d&size,float ang)
  {
    DrawQuad(x,y,size.x,size.y,ang);
  }
  void DrawQuad(const vec2d&pos,const vec2d&size,float ang)
  {
    DrawQuad(pos.x,pos.y,size.x,size.y,ang);
  }
  void DrawQuad(const vec2d&pos,const vec2d&size)
  {
    DrawQuad(pos.x,pos.y,size.x,size.y);
  }
  void DrawQuad(const vec2d&pos,float w,float h,float ang)
  {
    DrawQuad(pos.x,pos.y,w,h,ang);
  }
  void DrawQuad(const vec2d&pos,float w,float h)
  {
    DrawQuad(pos.x,pos.y,w,h);
  }
  void DrawTrigon(const vec2d&A,const vec2d&B,const vec2d&C)
  {
    BatchScope Scope(*this);
    {
      AddTris(
        AddVertex(Ver(A,color)),
        AddVertex(Ver(B,color)),
        AddVertex(Ver(C,color))
      );
    }
  }
  void DrawConvex(const vector<vec2d>&Points)
  {
    BatchScope Scope(*this);
    {
      if(Points.empty())return;
      int c=Points.size();
      int n=VPos;
      for (int i=0;i<c;i++)AddVertex(Points[i],color,0.5,0.5);
      for (int i=2;i<c;i++)AddTris(n,n+i-1,n+i-0);
    }
  }
public:
  void DrawDashLine(const vec2d&a,const vec2d&b,real dash_size,real line_size)
  {
    if(a.dist_to(b)<dash_size){DrawLine(a,b,line_size);return;}
    auto o=(a+b)*0.5;
    auto ob=b-o;
    auto ob05=o+ob.SetMag(dash_size*0.5);
    auto ob15=o+ob.SetMag(dash_size*1.5);
    DrawDashLineFromA(ob05,a,dash_size,line_size);
    if(dash_size*1.5<ob.Mag())DrawDashLineFromA(ob15,b,dash_size,line_size);
  }
  void DrawDashLineFromA(const vec2d&a,const vec2d&b,real dash_size,real line_size)
  {
    real k=dash_size;real inv_k=1.0/k;
    vector<vec2d> arr;int c=int(a.dist_to(b)*inv_k);
    for(int i=0;i<=c;i++)qap_add_back(arr)=a+(b-a).SetMag(i*k);
    if(c%2==0)qap_add_back(arr)=b;
    DrawLineList(arr,line_size);
  }
  void DrawLine(const vec2d&a,const vec2d&b,real line_size){DrawQuad((b+a)*0.5,(b-a).Mag(),line_size,(b-a).GetAng());}
  void DrawSolidCircle(const vec2d&pos,real r,int seg,real ang){DrawCircleEx(pos,r,0,seg,ang);}
  template<typename TYPE>
  void DrawPolyLine(const vector<TYPE>&PA,const real&LineSize,const bool&Loop)
  {
    if(PA.empty())return;
    BatchScope Scope(*this);
    {
      int Count=PA.size();
      int c=Loop?Count:Count-1;
      for (int i=0;i<c;i++)
      {
        TYPE const&a=PA[(i+0)%Count];
        TYPE const&b=PA[(i+1)%Count];
        vec2d n=vec2d(b-a).Ort().SetMag(LineSize*0.5);
        int A[4]=
        {
          AddVertex(a+n,color,0.5f,0.5f),
          AddVertex(b-n,color,0.5f,0.5f),
          AddVertex(a-n,color,0.5f,0.5f),
          AddVertex(b+n,color,0.5f,0.5f),
        };
        AddTris(A[0],A[1],A[2]);
        AddTris(A[0],A[1],A[3]);
      }
    }
  }
  template<typename TYPE>
  void DrawLineList(const vector<TYPE>&PA,const real&LineSize)
  {
    if(PA.empty())return;
    BatchScope Scope(*this);
    {
      int Count=PA.size();
      for (int i=0;i+1<Count;i+=2)
      {
        TYPE const&a=PA[i+0];
        TYPE const&b=PA[i+1];
        TYPE n=vec2d(b-a).Ort().SetMag(LineSize*0.5);
        int A[4]=
        {
          AddVertex(a+n,color,0.5,0.5),
          AddVertex(b-n,color,0.5,0.5),
          AddVertex(a-n,color,0.5,0.5),
          AddVertex(b+n,color,0.5,0.5),
        };
        AddTris(A[0],A[1],A[2]);
        AddTris(A[0],A[1],A[3]);
      }
    }
  }
  template<typename TYPE>
  void DrawMesh(const vector<TYPE>&VA,const vector<int>&IA)
  {
    //QapDebugMsg("[2014.05.22]: way used?");
    if(VA.empty())return;
    BatchScope Scope(*this);
    {
      int base=GetVPos();
      static IntArray VID;
      VID.resize(VA.size());
      for (int i=0;i<VA.size();i++){auto&p=VA[i];VID[i]=AddVertex(p,color,p.x,p.y);}
      for (int i=0;i<IA.size();i+=3)AddTris(VID[IA[i+0]],VID[IA[i+1]],VID[IA[i+2]]);
    }
  }
  void DrawCircleOld(const vec2d&pos,real r,real ang,real ls,int seg)
  {
    static PointArray PA;
    PA.resize(seg);
    for (int i=0;i<seg;i++)
    {
      vec2d v=Vec2dEx((real)i/(real)seg*2.0*Pi,r);
      PA[i]=pos+v;
    };
    DrawPolyLine(PA,ls,true);
  }
  void DrawCircle(const vec2d&pos,real r,real ang,real ls,int seg)
  {
    DrawCircleEx(pos,r-ls*0.5,r+ls*0.5,seg,ang);
  }
  void DrawCircleEx(const vec2d&pos,real r0,real r1,int seg,real ang)
  {
    int n=seg;
    if(n<=0)return;
    BatchScope Scope(*this);
    static vector<int> VID;
    VID.resize(n*2);
    for (int i=0;i<n;i++)
    {
      vec2d v=Vec2dEx(ang+Pi2*(real(i)/real(n)),1);
      VID[0+i]=AddVertex(pos+v*r0,color,0,0);
      VID[n+i]=AddVertex(pos+v*r1,color,0,0);
    }
    for (int i=0;i<n;i++)
    {
      int a=VID[0+(i+0)%n];
      int b=VID[0+(i+1)%n];
      int c=VID[n+(i+0)%n];
      int d=VID[n+(i+1)%n];
      AddTris(a,b,d);
      AddTris(d,c,a);
    }
  }
public:
  #include "t_geom.inl"
};
template<class TYPE>
class QapArray
{
public:
  TMemory Mem;
  QapArray() {}
  ~QapArray()
  {
    Free();
  }
  QapArray(const QapArray<TYPE>&Ref)
  {
    oper_set(Ref);
  }
  void operator=(const QapArray<TYPE>&Ref)
  {
    oper_set(Ref);
  }
  void oper_set(const QapArray<TYPE>&Ref)
  {
    Free();
    if(!Ref)return;
    Init(Ref.Mem.size);
    QapAssert(Ref.Mem.size==this->Mem.size);
    memcpy_s(this->Mem.ptr,this->Mem.size*sizeof(TYPE),Ref.Mem.ptr,Ref.Mem.size*sizeof(TYPE));
  }
  QapArray(QapArray<TYPE>&&Ref)
  {
    oper_set(std::move(Ref));
  }
  void operator=(QapArray<TYPE>&&Ref)
  {
    oper_set(std::move(Ref));
  }
  void oper_set(QapArray<TYPE>&&Ref)
  {
    Free();
    this->Mem=std::move(Ref.Mem);
  }
  operator bool()const
  {
    return Mem.ptr;
  }
  TYPE&operator[](size_t index)
  {
    return (TYPE&)Mem.ptr[index*sizeof(TYPE)];
  }
  const TYPE&operator[](size_t index)const
  {
    return (const TYPE&)Mem.ptr[index*sizeof(TYPE)];
  }
  void Init(int size)
  {
    if(*this)Free();
    QapAssert(size>0);
    QapAssert(size<(1<<26));
    Mem.ptr=(TMemory::ptr_t*)(void*)new TYPE[size];
    Mem.size=size;
  }
  void Free()
  {
    if(!Mem.ptr)return;
    TYPE*p=(TYPE*)(void*)(TMemory::ptr_t*)Mem.ptr;
    delete[] p;
    Mem.ptr=nullptr;
    Mem.size=0;
  }
  TYPE*get()
  {
    return (TYPE*)(void*)(TMemory::ptr_t*)Mem.ptr;
  }
  const TYPE*get()const
  {
    return (TYPE*)(void*)(TMemory::ptr_t*)Mem.ptr;
  }
};
class QapTexMem
{
public:
public:
  typedef QapTexMem SelfClass;
public:
  QapArray<QapColor> Arr;
  int W;
  int H;
public:
  void DoReset()
  {
    {
    }
    detail::FieldTryDoReset(this->Arr);
    (this->W)=(0);
    (this->H)=(0);
  }
public:
public:
  QapTexMem()
  {
    DoReset();
  }
  QapTexMem(const QapTexMem&Ref)
  {
    oper_set(Ref);
  }
  void operator=(const QapTexMem&Ref)
  {
    oper_set(Ref);
  }
  void oper_set(const QapTexMem&Ref)
  {
    this->Arr=Ref.Arr;
    this->W=Ref.W;
    this->H=Ref.H;
  }
  QapTexMem(QapTexMem&&Ref)
  {
    oper_set(std::move(Ref));
  }
  void operator=(QapTexMem&&Ref)
  {
    oper_set(std::move(Ref));
  }
  void oper_set(QapTexMem&&Ref)
  {
    this->Arr=std::move(Ref.Arr);
    this->W=std::move(Ref.W);
    this->H=std::move(Ref.H);
  }
  QapTexMem Clone()const
  {
    QapTexMem tmp;
    tmp=*this;
    return std::move(tmp);
  }
  void CopyDataFrom(const QapTexMem&Ref)
  {
    QapTexMem tmp;
    this->Arr=Ref.Arr;
    this->W=Ref.W;
    this->H=Ref.H;
  }
  void MoveDataFrom(QapTexMem&Ref)
  {
    QapTexMem tmp;
    this->Arr=std::move(Ref.Arr);
    this->W=std::move(Ref.W);
    Ref.W=0;
    this->H=std::move(Ref.H);
    Ref.H=0;
  }
  void Init(int W,int H)
  {
    this->W=W;
    this->H=H;
    Arr.Init(W*H);
  }
  void Free()
  {
    Arr.Free();
  }
  QapColor*get()
  {
    return Arr.get();
  }
  const QapColor*get()const
  {
    return Arr.get();
  }
  operator bool()const
  {
    return Arr;
  }
public:
  void InvertY()
  {
    QapColor*pBits=Arr.get();
    for (int i=0;i<H/2;i++)
    {
      int a=W*(i);
      int b=W*(H-i-1);
      for (int j=0;j<W;j++)
      {
        std::swap(pBits[a+j],pBits[b+j]);
      }
    }
  }
  void InvertX()
  {
    QapColor*pBits=Arr.get();
    for (int i=0;i<H;i++)
    {
      QapColor*pLine=&pBits[i*W];
      for (int j=0;j<W/2;j++)
      {
        int a=j;
        int b=W-j-1;
        std::swap(pLine[a],pLine[b]);
      }
    }
  }
public:
  void GenRect(int TexSize)
  {
    Init(TexSize,TexSize);
    auto*pT=get();
    for (int i=0;i<TexSize;i++)
    {
      for (int j=0;j<TexSize;j++)
      {
        *pT=0x80000000;
        pT++;
      }
    }
    RectLine(0,0,TexSize,TexSize,0xffffffff);
  }
  void GenBall(int TexSize)
  {
    Init(TexSize,TexSize);
    auto*pT=get();
    for (int i=0;i<TexSize;i++)
    {
      for (int j=0;j<TexSize;j++)
      {
        float x=i-TexSize/2;
        float y=j-TexSize/2;
        float r=(float)TexSize/2;
        float m=((x*x)+(y*y))/(r*r);
        if(m>1.0f)
        {
          *pT=0x00000000;
          pT++;
          continue;
        }
        m=std::max(0.0f,1.0f-(m*m*m));
        m=std::min(1.0f,m);
        float a=(m<0.5)?m*2:1;
        a=std::min(1.0f,a);
        a=std::max(0.0f,a);
        byte bm=m*255;
        pT->a=byte(a*255);
        pT->r=bm;
        pT->g=bm;
        pT->b=bm;
        pT++;
      }
    }
  }
  void GenQuad(int TexSize)
  {
    Init(TexSize,TexSize);
    auto*pT=get();
    for (int i=0;i<TexSize;i++)
    {
      for (int j=0;j<TexSize;j++)
      {
        float x=i-TexSize/2+0.5f,y=j-TexSize/2+0.5f;
        float r=(float)TexSize/2;
        float m=((x*x*x*x)+(y*y*y*y))/(r*r*r*r);
        if(m>1.0f)
        {
          *pT=0x00000000;
          pT++;
          continue;
        }
        m=std::max(0.0f,1.0f-(m*m*m));
        m=std::min(1.0f,m);
        float a=(m<0.5)?m*2:1;
        a=std::min(1.0f,a);
        a=std::max(0.0f,a);
        byte bm=m*255;
        pT->a=byte(a*255);
        pT->r=bm;
        pT->g=bm;
        pT->b=bm;
        pT++;
      }
    }
  }
  void FillBorder(int x,int y,const QapTexMem&Source,int n=4)
  {
    auto&Target=*this;
    if(!Source)
    {
      QapAssert(false);
      return;
    }
    int sW=Source.W;
    int sH=Source.H;
    int mX=min(W,x+sW);
    int mY=min(H,y+sH);
    auto*pS=Source.get();
    auto*pT=Target.get();
    if(1)
    {
      {
        auto src=pS[(00-0)+(00-0)*sW];
        for (int i=0;i<n;i++)for (int j=0;j<n;j++)if((y+(j+(00-n)))>=0)if((y+(j+(00-n)))<H)if((x+(i+(00-n)))<W)if((x+(i+(00-n)))>=0)pT[(x+(i+(00-n)))+(y+(j+(00-n)))*W]=(src);
      };
      {
        auto src=pS[(sW-1)+(00-0)*sW];
        for (int i=0;i<n;i++)for (int j=0;j<n;j++)if((y+(j+(00-n)))>=0)if((y+(j+(00-n)))<H)if((x+(i+(sW-0)))<W)if((x+(i+(sW-0)))>=0)pT[(x+(i+(sW-0)))+(y+(j+(00-n)))*W]=(src);
      };
      {
        auto src=pS[(sW-1)+(sH-1)*sW];
        for (int i=0;i<n;i++)for (int j=0;j<n;j++)if((y+(j+(sH-0)))>=0)if((y+(j+(sH-0)))<H)if((x+(i+(sW-0)))<W)if((x+(i+(sW-0)))>=0)pT[(x+(i+(sW-0)))+(y+(j+(sH-0)))*W]=(src);
      };
      {
        auto src=pS[(00-0)+(sH-1)*sW];
        for (int i=0;i<n;i++)for (int j=0;j<n;j++)if((y+(j+(sH-0)))>=0)if((y+(j+(sH-0)))<H)if((x+(i+(00-n)))<W)if((x+(i+(00-n)))>=0)pT[(x+(i+(00-n)))+(y+(j+(sH-0)))*W]=(src);
      };
    }
    if(1)
    {
      for (int k=1;k<=n;k++)
      {
        {
          int j=00+y;
          if(InDip(0,j-k,H-1))for (int i=max(0,x);i<mX;i++)
            {
              pT[i+(j-k)*W]=pS[(i-x)+(j-y)*sW];
            }
        }
        {
          int j=mY-1;
          if(InDip(0,j+k,H-1))for (int i=max(0,x);i<mX;i++)
            {
              pT[i+(j+k)*W]=pS[(i-x)+(j-y)*sW];
            }
        }
        {
          int i=00+x;
          if(InDip(0,i-k,W-1))for (int j=max(0,y);j<mY;j++)
            {
              pT[(i-k)+j*W]=pS[(i-x)+(j-y)*sW];
            }
        }
        {
          int i=mX-1;
          if(InDip(0,i+k,W-1))for (int j=max(0,y);j<mY;j++)
            {
              pT[(i+k)+j*W]=pS[(i-x)+(j-y)*sW];
            }
        }
      }
    }
    return;
  }
  void FillMem(int x,int y,const QapTexMem&Source)
  {
    auto&Target=*this;
    if(!Source)
    {
      QapAssert(false);
      return;
    }
    int sW=Source.W;
    int sH=Source.H;
    int mX=min(W,x+sW);
    int mY=min(H,y+sH);
    auto*pS=Source.get();
    auto*pT=Target.get();
    for (int j=max(0,y);j<mY;j++)
    {
      for (int i=max(0,x);i<mX;i++)
      {
        pT[i+j*W]=pS[(i-x)+(j-y)*sW];
      }
    }
    return;
  }
  void DrawInHalfScale(const QapTexMem&Source,int count)
  {
    if(count<0)return;
    if(!count)
    {
      CopyDataFrom(Source);
      return;
    }
    QapTexMem Src=Source;
    for (int i=0;i<count;i++)
    {
      QapTexMem Target;
      int sW=Src.W;
      int sH=Src.H;
      QapAssert(!(sW%2));
      QapAssert(!(sH%2));
      Target.Init(Src.W/2,Src.H/2);
      auto tW=Target.W;
      auto tH=Target.H;
      auto*pS=Src.get();
      auto*pT=Target.get();
      for (int y=0;y<tH;y++)for (int x=0;x<tW;x++)
        {
          auto&out=pT[x+y*tW];
          auto a=pS[(x*2+(0))+(y*2+(0))*sW];
          auto b=pS[(x*2+(1))+(y*2+(0))*sW];
          auto c=pS[(x*2+(0))+(y*2+(1))*sW];
          auto d=pS[(x*2+(1))+(y*2+(1))*sW];
          auto e=QapColor::HalfMix(a,b);
          auto f=QapColor::HalfMix(c,d);
          out=QapColor::HalfMix(e,f);
        }
      Src.MoveDataFrom(Target);
    }
    MoveDataFrom(Src);
  }
  void DrawMemWithBlend(int x,int y,const QapTexMem&Source,const QapColor&color)
  {
    auto&Target=*this;
    if(!Source)
    {
      QapAssert(false);
      return;
    }
    int sW=Source.W;
    int sH=Source.H;
    int mX=min(W,x+sW);
    int mY=min(H,y+sH);
    auto*pS=Source.get();
    auto*pT=Target.get();
    for (int j=max(0,y);j<mY;j++)
    {
      for (int i=max(0,x);i<mX;i++)
      {
        auto inp=pS[(i-x)+(j-y)*sW]*color;
        auto&out=pT[i+j*W];
        auto a=inp.a;
        auto b=255-a;
        out.a=inp.a;
        out.r=(out.r*b+inp.r*a)/255;
        out.g=(out.g*b+inp.g*a)/255;
        out.b=(out.b*b+inp.b*a)/255;
      }
    }
    return;
  }
  void Clear(const QapColor&color=0xFF000000)
  {
    auto*pBits=get();
    for (int i=0;i<W*H;i++)pBits[i]=color;
  }
  void FillLine(const int Y,const QapColor&Color)
  {
    auto*pBits=get();
    for (int i=0;i<W;i++)
    {
      QapColor&pix=pBits[Y*W+i];
      pix=Color;
    }
  }
  void FillColumn(const int X,const QapColor&Color)
  {
    auto*pBits=get();
    for (int i=0;i<H;i++)
    {
      QapColor&pix=pBits[i*W+X];
      pix=Color;
    }
  }
  void RectLine(int X,int Y,int W,int H,const QapColor&Color)
  {
    FillLineEx(Y+0-0,X+0,X+W,Color);
    FillLineEx(Y+H-1,X+0,X+W,Color);
    FillColomnEx(X+0-0,Y+0,Y+H,Color);
    FillColomnEx(X+W-1,Y+0,Y+H,Color);
  }
  void FillLineEx(const int Y,const int X0,const int X1,const QapColor&Color)
  {
    auto*pBits=get();
    int x0=Clamp<int>(X0,0,W);
    int x1=Clamp<int>(X1,0,W);
    if(x0>x1)std::swap(x0,x1);
    for (int i=x0;i<x1;i++)
    {
      QapColor&pix=pBits[Y*W+i];
      pix=Color;
    }
  }
  void FillColomnEx(const int X,const int Y0,const int Y1,const QapColor&Color)
  {
    auto*pBits=get();
    int y0=Clamp<int>(Y0,0,H);
    int y1=Clamp<int>(Y1,0,H);
    if(y0>y1)std::swap(y0,y1);
    for (int i=y0;i<y1;i++)
    {
      QapColor&pix=pBits[i*W+X];
      pix=Color;
    }
  }
public:
  void CopyAlpha(QapTexMem&Alpha)
  {
    auto*pBits=get();
    auto*pAlphaBits=get();
    if(Alpha.W!=W||Alpha.H!=H)return;
    for (int i=0;i<W*H;i++)pBits[i].a=pAlphaBits[i].a;
  }
  void CalcAlpha()
  {
    auto*pBits=get();
    for (int i=0;i<W*H;i++)pBits[i].a=pBits[i].GetLuminance();
  }
  void CalcAlpha(const QapColor&Color,int threshold=0)
  {
    auto*pBits=get();
    for (int i=0;i<W*H;i++)pBits[i].a=pBits[i]==Color?0:255;
    const QapColor&c=Color;
    int t=threshold;
    int t3=t*3;
    for (int i=0;i<W*H;i++)
    {
      QapColor&p=pBits[i];
      int fr=abs(int(p.r)-int(c.r));
      int fg=abs(int(p.g)-int(c.g));
      int fb=abs(int(p.b)-int(c.b));
      int sum=fr+fg+fb;
      p.a=sum>t3?255:t3?255*sum/t3:0;
    }
  }
  void FillChannel(const QapColor&Source,DWORD BitMask)
  {
    auto*pBits=get();
    for (int i=0;i<W*H;i++)
    {
      QapColor&C=pBits[i];
      C=(~BitMask&C)|(BitMask&Source);
    };
  }
  void BlurTexture(int PassCount)
  {
    auto*pBits=get();
    struct QapARGB
    {
      BYTE B,G,R,A;
    };
    static QapARGB VoidMem[2048*2048*4];
    memcpy_s(VoidMem,sizeof(VoidMem),pBits,W*H*sizeof(QapARGB));
    static int BBM[9]=
    {
      1,2,1,
      2,4,2,
      1,2,1
    };
    static int MartixSum;
    {
      static bool _STATIC_SYS_FLAG=true;
      if(_STATIC_SYS_FLAG)
      {
        for (int i=0;i<9;i++)MartixSum+=BBM[i];
        _STATIC_SYS_FLAG=false;
      }
      ;
    };
    int PosRange[9]=
    {
      -W-1,-W,-W+1,
      -1,0,+1,
      +W-1,+W,+W+1
    };
    for (int PassId=0;PassId<PassCount;PassId++)
    {
      QapARGB *PC=0;
      QapARGB *VM=0;
      for (int j=1;j<H-1;j++)
        for (int i=1;i<W-1;i++)
        {
          PC=(QapARGB*)pBits+j*W+i;
          VM=(QapARGB*)VoidMem+j*W+i;
          float AF[4]={0,0,0,0};
          for (int t=0;t<9;t++)
          {
            QapARGB T=*(VM+PosRange[t]);
            AF[0]+=T.R*BBM[t];
            AF[1]+=T.G*BBM[t];
            AF[2]+=T.B*BBM[t];
            AF[3]+=T.A*BBM[t];
          };
          for (int i=0;i<4;i++)AF[i]/=MartixSum*255.0;
          QapColor PCC=D3DCOLOR_COLORVALUE(AF[0],AF[1],AF[2],AF[3]);
          *PC=*((QapARGB*)&PCC);
        }
      memcpy_s(VoidMem,sizeof(VoidMem),pBits,W*H*sizeof(QapARGB));
    }
    return;
  }
};
class QapTexFile
{
public:
public:
  typedef QapTexFile SelfClass;
public:
  string FN;
  QapTexMem Mem;
public:
  void DoReset()
  {
    {
    }
    detail::FieldTryDoReset(this->FN);
    detail::FieldTryDoReset(this->Mem);
  }
public:
  QapTexFile(const QapTexFile&)
  {
    QapDebugMsg("QapTexFile"" is noncopyable");
    DoReset();
  };
  QapTexFile()
  {
    DoReset();
  };
public:
  QapTexFile(QapTexFile&&_Right)
  {
    operator=(std::move(_Right));
  }
  void operator=(QapTexFile&&_Right)
  {
    if(&_Right==this)return;
    {
    }
    this->FN=std::move(_Right.FN);
    this->Mem=std::move(_Right.Mem);
  }
public:
public:
  void Load()
  {
  }
  void Save()
  {
  }
};
class QapTex
{
public:
  class TDynamicResource:public QapD3D9Resource
  {
  public:
    typedef QapTex OwnerClass;
    void operator=(OwnerClass*pOwner)
    {
      this->pOwner=pOwner;
    }
    void operator=(TDynamicResource&&ref)
    {
      /*
      если наш девайс есть, то мы должны от него отключится.
      а потом подключится к новому.
      так же мы должны отключить ref
      */
      if(pDev)pDev->Resources.UnReg(this);
      if(ref.pDev)ref.pDev->Resources.UnReg(&ref);
      this->pDev=ref.pDev;ref.pDev=nullptr;
      if(pDev)pDev->Resources.Reg(this);
      this->pOwner=ref.pOwner;ref.pOwner=nullptr;
      this->flag=ref.flag;ref.flag=false;
    }
  public:
    TDynamicResource():pOwner(nullptr),flag(false),pDev(nullptr)
    {
      if(pDev)pDev->Resources.Reg(this);
    };
    ~TDynamicResource()
    {
      if(pDev)pDev->Resources.UnReg(this);
    };
  public:
    QapD3DDev9*pDev;
    void Mount(OwnerClass*pOwner,QapD3DDev9*pDev)
    {
      QapAssert(pOwner);
      QapAssert(pDev);
      this->pOwner=pOwner;
      this->pDev=pDev;
      if(pDev)pDev->Resources.Reg(this);
    }
  public:
    OwnerClass*pOwner;
    bool flag;
    void OnLost()
    {
      if(pOwner)
      {
        flag=bool(pOwner->Tex);
        pOwner->Free();
      }
      else
      {
        QapDebugMsg("fail");
        flag=false;
      }
    }
    void OnReset()
    {
      if(pOwner&&flag)pOwner->ReInit();
    }
  };
public:
public:
  typedef QapTex SelfClass;
public:
  int W;
  int H;
  TDynamicResource DynRes;
  IDirect3DTexture9* Tex;
public:
  void DoReset()
  {
    {
    }
    (this->W)=(0);
    (this->H)=(0);
    (this->DynRes)=(this);
    (this->Tex)=(nullptr);
  }
public:
  QapTex(QapTex&&ref)
  {
    (this->W)=(ref.W);ref.W=0;
    (this->H)=(ref.H);ref.H=0;
    (this->DynRes)=std::move(ref.DynRes);
    (this->Tex)=ref.Tex;ref.Tex=nullptr;
  };
  void operator=(QapTex&&ref)
  {
    Free();
    (this->W)=(ref.W);ref.W=0;
    (this->H)=(ref.H);ref.H=0;
    (this->DynRes)=std::move(ref.DynRes);
    (this->Tex)=ref.Tex;ref.Tex=nullptr;
  };
  QapTex(const QapTex&)
  {
    QapDebugMsg("QapTex"" is noncopyable");
    DoReset();
  };
  QapTex()
  {
    DoReset();
  };
public:
public:
  ~QapTex()
  {
    Free();
  }
public:
  void ReInit() {}
  void MountDev(QapD3DDev9&Dev)
  {
    this->DynRes.Mount(this,&Dev);
  }
  void Init(int W,int H,int Levels)
  {
    Free();
    auto*Sys=DynRes.pDev;
    Sys->pDev->CreateTexture(W,H,Levels,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&Tex,NULL);
  }
  void Free()
  {
    if(!Tex)return;
    Tex->Release();
    Tex=nullptr;
  };
  operator bool()const
  {
    return Tex;
  }
  void Bind(int lvl=0)
  {
    auto*Sys=DynRes.pDev;
    if(!Sys)return;
    Sys->pDev->SetTexture(lvl,Tex);
  };
public:
  void operator=(const QapTex&)
  {
    QapDebugMsg("fail");
  }
};

template<class QAP_TEX>
void QapDev::BindTex(int Stage,QAP_TEX*pTex)
{
  QapTex*Tex=pTex;
  pDev->SetTexture(Stage,Tex?Tex->Tex:nullptr);
  txf.set_ident();
  Textured=Tex!=nullptr;
}

#pragma once
class GlobalEnv
{
public:
  HINSTANCE hInstance;
  HINSTANCE hPrevInstance;
  LPSTR lpCmdLine;
  int nCmdShow;
public:
  GlobalEnv(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
  ):
      hInstance(hInstance),
      hPrevInstance(hPrevInstance),
      lpCmdLine(lpCmdLine),
      nCmdShow(nCmdShow)
  {
    GlobalEnv::Get(this);
  }
public:
  static const GlobalEnv&Get(GlobalEnv*ptr=nullptr)
  {
    static GlobalEnv*pGE=nullptr;
    if(!pGE)std::swap(pGE,ptr);
    QapAssert(pGE&&!ptr);
    return *pGE;
  }
private:
  GlobalEnv(const GlobalEnv&);
  void operator=(const GlobalEnv&);
};
static bool IsKeyDown(int vKey)
{
  int i=GetAsyncKeyState(vKey);
  return i<0;
}
class TQuad
{
public:
public:
  typedef TQuad SelfClass;
public:
  int x;
  int y;
  int w;
  int h;
public:
  void DoReset()
  {
    {
    }
    (this->x)=(320);
    (this->y)=(240);
    (this->w)=(320);
    (this->h)=(240);
  }
public:
  TQuad(const TQuad&)
  {
    QapDebugMsg("TQuad"" is noncopyable");
    DoReset();
  };
  TQuad()
  {
    DoReset();
  };
public:
  TQuad(TQuad&&_Right)
  {
    operator=(std::move(_Right));
  }
  void operator=(TQuad&&_Right)
  {
    if(&_Right==this)return;
    {
    }
    this->x=std::move(_Right.x);
    this->y=std::move(_Right.y);
    this->w=std::move(_Right.w);
    this->h=std::move(_Right.h);
  }
public:
public:
  void Set(int x,int y,int w,int h)
  {
    this->x=x;
    this->y=y;
    this->w=w;
    this->h=h;
  }
  vec2i&GetPos()
  {
    return *(vec2i*)(void*)(&this->x);
  }
  vec2i&GetSize()
  {
    return *(vec2i*)(void*)(&this->w);
  }
  void SetAs(const vec2i&pos,const vec2i&size)
  {
    GetPos()=pos;
    GetSize()=size;
  }
  RECT GetWinRect()
  {
    RECT tmp={x,y,x+w,y+h};
    return tmp;
  }
  void SetWinRect(const RECT&rect)
  {
    TQuad&r=*(TQuad*)(void*)(&rect);
    Set(r.x,r.y,r.w-r.x,r.h-r.y);
  }
  void SetSize(const SIZE&size)
  {
    w=size.cx;
    h=size.cy;
  }
  static TQuad getFullScreen()
  {
    TQuad tmp;
    auto mode=GetScreenMode();
    tmp.Set(0,0,mode.W,mode.H);
    return std::move(tmp);
  }
  void setAtCenter(const TQuad&quad)
  {
    QapAssert(quad.w>=w);
    QapAssert(quad.h>=h);
    x=(quad.w-w)/2;
    y=(quad.h-h)/2;
  }
  void subpos(const TQuad&q)
  {
    x-=q.x;
    y-=q.y;
  }
  void setAtCenterScreen()
  {
    setAtCenter(getFullScreen());
  }
};
// --- интерфейс: кладём рядом с WndProc, реализации не требует ---
struct IGameVM{
  virtual void DoPreMove(const vec2d&mpos,int zDelta,QapKeyboard&kb)=0;
};
struct IMouseVMInput{
  virtual void MountToWindow(HWND hwnd)=0;
  // for windows looop:
  virtual void OnInput(WPARAM wParam,LPARAM lParam)=0; // вызывать из case WM_INPUT
  virtual void OnMouseWheel(WPARAM wParam)=0; // опционально: колесо в raw-путь
  virtual void OnActivate()=0; // по аналогии с твоим Keyboard reset при WM_ACTIVATE
  //virtual void DoPreMove(const vec2d&mpos,int zDelta,QapKeyboard&kb)=0; // раз в кадр, после цикла сообщений
  virtual ~IMouseVMInput(){}
  // User(for VM) API:
  virtual void Recenter(const vec2i&newpos,int W,int H)=0;
  virtual void Setup()=0;
  virtual void Shutdown()=0;
  virtual void DoPreMove(IGameVM&vm,int zDelta,QapKeyboard&gvm_kb)=0;
  virtual void UpdateRawInputMode(bool rawinputmode)=0;
  HWND main_hwnd=0;
  vec2i acc_mpos;
  bool raw_input_mode=false;
};
// глобальный указатель, по умолчанию пуст
IMouseVMInput*gpMouseVM=nullptr;

struct TD3DGameBox{
public:
  class TForm
  {
  public:
    class WndClassPair
    {
    public:
      WNDPROC Proc;
      HWND hWnd;
      int ID;
      bool Used;
    public:
      WndClassPair():Proc(nullptr),hWnd(nullptr),ID(0),Used(false) {}
      WndClassPair(WNDPROC Proc,HWND hWnd,int ID,bool Used):Proc(Proc),hWnd(hWnd),ID(ID),Used(Used) {}
    public:
      void Init(TForm*Owner)
      {
        WndProcHeap::Get().Load(*this);
        QapAssert(!Used);
        QapAssert(!hWnd);
        Used=true;
        Proc((HWND)Owner,WMU_INIT,0,0);
      }
      void Free(TForm*Owner)
      {
        QapAssert(!hWnd);
        QapAssert(Used);
        Used=false;
        Proc((HWND)Owner,WMU_FREE,0,0);
        WndProcHeap::Get().Save(*this);
      }
    };
    class WndProcHeap
    {
    public:
      vector<WndClassPair> Arr;
      void Load(WndClassPair&WinPair)
      {
        QapAssert(!Arr.empty());
        WndClassPair&WCP=Arr.back();
        WinPair=std::move(WCP);
        Arr.pop_back();
      }
      void Save(WndClassPair&WinPair)
      {
        Arr.push_back(std::move(WinPair));
      }
      static WndProcHeap&Get()
      {
        static WndProcHeap Heap;
        static bool flag=false;
        if(!flag)
        {
          vector<WndClassPair>&Arr=Heap.Arr;
          {
            WndClassPair tmp(WndProc<0>,nullptr,0,false);
            Arr.push_back(tmp);
          };
          {
            WndClassPair tmp(WndProc<1>,nullptr,1,false);
            Arr.push_back(tmp);
          };
          flag=true;
        }
        return Heap;
      }
    };
  public:
  public:
    typedef TD3DGameBox OwnerClass;
  public:
    typedef TForm SelfClass;
  public:
    TD3DGameBox* Owner;
    ATOM ClassAtom;
    string ClassName;
    WndClassPair WinPair;
  public:
    void DoReset()
    {
      {
      }
      (this->Owner)=(nullptr);
      (this->ClassAtom)=(0);
      (this->ClassName)=("");
      (this->WinPair)=(WndClassPair());
    }
  public:
    TForm(const TForm&)
    {
      QapDebugMsg("TForm"" is noncopyable");
      DoReset();
    };
    TForm()
    {
      DoReset();
    };
  public:
  public:
    ~TForm()
    {
      if(WinPair.hWnd)Free();
    }
    void operator=(TD3DGameBox*Owner)
    {
      this->Owner=Owner;
    }
  public:
    void Init()
    {
      WinPair.hWnd=nullptr;
      auto tmp=CreateWindowA(
            (LPCSTR)ClassAtom,
            "Unnamed",
            WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
            0, 0, 320, 240, NULL, NULL, GlobalEnv::Get().hInstance, NULL
          );
      WinPair.hWnd=tmp;
      QapAssert(tmp);
    }
    void Free()
    {
      QapAssert(DestroyWindow(WinPair.hWnd));
      WinPair.hWnd=nullptr;
    }
  public:
    void Reg()
    {
      WinPair.Init(this);
      ClassName="TD3DGameBox_"+IToS(WinPair.ID);
      WNDCLASSEX wcx;
      ZeroMemory(&wcx,sizeof(wcx));
      wcx.cbSize        = sizeof(wcx);
      wcx.hInstance     = GlobalEnv::Get().hInstance;
      wcx.hIcon         = LoadIcon(0,IDI_ASTERISK);
      wcx.hIconSm       = wcx.hIcon;
      wcx.hCursor       = LoadCursor(0,IDC_ARROW);
      wcx.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
      wcx.style         = 0;
      wcx.lpfnWndProc   = WinPair.Proc;
      wcx.lpszClassName = ClassName.c_str();
      ClassAtom=RegisterClassExA(&wcx);
    }
    bool UnReg()
    {
      WinPair.Free(this);
      bool flag=UnregisterClassA((LPCSTR)ClassAtom,GlobalEnv::Get().hInstance);
      ClassAtom=0;
      ClassName.clear();
      return flag;
    }
  public:
    static const UINT WMU_INIT=WM_USER+1234;
    static const UINT WMU_FREE=WM_USER+4321;
  public:
    template<int Index>
    static LRESULT CALLBACK WndProc(HWND hWnd,UINT msg,WPARAM wParam,LPARAM lParam)
    {
      if(msg==WM_INPUTLANGCHANGEREQUEST)
      {
        int gg=1;
        return DefWindowProcA(hWnd,msg,wParam,lParam);
      }
      if(msg==WM_INPUTLANGCHANGE)
      {
        int gg=1;
        return DefWindowProcA(hWnd,msg,wParam,lParam);
      }
      if(msg==WM_WINDOWPOSCHANGING)
      {
        static bool flag=true;
        if(flag)return 0;
      }
      static TForm*pForm=nullptr;
      if(!pForm)
      {
        QapAssert(WMU_INIT==msg);
        pForm=(TForm*)hWnd;
        return 0;
      }
      if(WMU_FREE==msg)
      {
        QapAssert(pForm);
        QapAssert(pForm->Owner);
        QapAssert(hWnd==((HWND)pForm));
        pForm=nullptr;
        return 0;
      }
      QapAssert(pForm);
      QapAssert(pForm->Owner);
      auto UD=GetWindowLongPtr(hWnd,GWLP_USERDATA);
      if(!UD)
      {
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pForm);
      }
      else
      {
        auto pF=(LONG_PTR)pForm;
        QapAssert(pF==UD);
      }
      if(msg==WM_WINDOWPOSCHANGING)
      {
        QapAssert("WTF?");
        return 0;
      }
      auto result=pForm->Owner->WndProc(hWnd,msg,wParam,lParam);
      return result;
    }
  };
public:
public:
  typedef TD3DGameBox SelfClass;
public:
  string Caption;
  bool NeedClose;
  bool Runned;
  bool Visible;
  bool FullScreen;
  TQuad Quad;
  TForm Form;
  QapKeyboard Keyboard;
  int&zDelta=Keyboard.zDelta;
  vec2i&mpos=Keyboard.mpos;
public:
  void DoReset()
  {
    {
    }
    (this->Caption)=("TD3DGameBox");
    (this->NeedClose)=(false);
    (this->Runned)=(false);
    (this->Visible)=(true);
    (this->FullScreen)=(true);
    detail::FieldTryDoReset(this->Quad);
    (this->Form)=(this);
    detail::FieldTryDoReset(this->Keyboard);
    //(this->zDelta)=(0);
    //detail::FieldTryDoReset(this->mpos);
  }
public:
  TD3DGameBox(const TD3DGameBox&)
  {
    QapDebugMsg("TD3DGameBox"" is noncopyable");
    DoReset();
  };
  TD3DGameBox()
  {
    DoReset();
  };
public:
  TD3DGameBox(TD3DGameBox&&_Right)
  {
    operator=(std::move(_Right));
  }
  void operator=(TD3DGameBox&&_Right)
  {
    if(&_Right==this)return;
    {
    }
    this->Caption=std::move(_Right.Caption);
    this->NeedClose=std::move(_Right.NeedClose);
    this->Runned=std::move(_Right.Runned);
    this->Visible=std::move(_Right.Visible);
    this->FullScreen=std::move(_Right.FullScreen);
    this->Quad=std::move(_Right.Quad);
    this->Form=std::move(_Right.Form);
    this->Keyboard=std::move(_Right.Keyboard);
    this->zDelta=std::move(_Right.zDelta);
    this->mpos=std::move(_Right.mpos);
  }
public:
public:
  bool IsWindow()
  {
    return Form.WinPair.hWnd;
  }
  void Init()
  {
    if(IsWindow())return;
    Form.Reg();
    Form.Init();
    UpdateWnd();
    Runned=true;
  }
  void UpdateWnd()
  {
    HWND&hWnd=Form.WinPair.hWnd;
    SetWindowTextA(hWnd,Caption.c_str());
  }
  void WindowMode()
  {
    HWND&hWnd=Form.WinPair.hWnd;
    TScreenMode SM=GetScreenMode();
    DWORD Style=true?WS_OVERLAPPED:WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN;
    SetWindowLong(hWnd,GWL_STYLE,Style);
    RECT Rect=Quad.GetWinRect();
    AdjustWindowRect(&Rect,Style,false);
    SetWindowPos(hWnd,0,Quad.x,Quad.y,Quad.w,Quad.h,SWP_FRAMECHANGED|SWP_NOOWNERZORDER);
    ShowWindow(hWnd,SW_MAXIMIZE);
    ShowWindow(hWnd,Visible?SW_SHOW:SW_HIDE);
  }
  ~TD3DGameBox()
  {
    Free();
  }
  void Free()
  {
    if(!IsWindow())return;
    Runned=false;
    Form.Free();
    Form.UnReg();
    NeedClose=false;
  }
  struct PROCESSOR_POWER_INFORMATION{
    ULONG Number=0;
    ULONG MaxMhz=0;
    ULONG CurrentMhz=0;
    ULONG MhzLimit=0;
    ULONG MaxIdleState=0;
    ULONG CurrentIdleState=0;
  };
  struct t_tsc{
    int64_t tscv=0;
    uint32_t tsca=0;
    void main(){tscv=__rdtscp(&tsca);}
    string toStr()const{
      return std::to_string(tscv)+" "+std::to_string(tsca);
    }
    static t_tsc get(){
      t_tsc out;
      MemoryBarrier();
      out.main();
      return out;
    }
  };
  struct qpc_stamp{
    int64_t f,c,tscv;uint32_t tsca;
    //PROCESSOR_POWER_INFORMATION ppi;
    void load(){
      QueryPerformanceFrequency((LARGE_INTEGER*)&f);
      QueryPerformanceCounter((LARGE_INTEGER*)&c);
      MemoryBarrier();
      tscv=__rdtscp(&tsca);
      //ppi=PROCESSOR_POWER_INFORMATION();
      //static std::array<char,1024*4> buff;
      //auto rv=CallNtPowerInformation(ProcessorInformation,NULL,0,&buff,sizeof(buff));
      //QapAssert(rv!=STATUS_BUFFER_TOO_SMALL);
      //QapAssert(rv!=STATUS_ACCESS_DENIED);
      //QapAssert(rv==STATUS_SUCCESS);
      //ppi=(PROCESSOR_POWER_INFORMATION&)buff;
    }
    static string FToS1(const real&val){char c[64];sprintf_s(c,"%.1f",val);return string(c);}
    static string get(){
      qpc_stamp q;q.load();return q.to_str();
    }
    string to_str()const{
      auto&q=*this;
      static auto base_qc=q.c-60*10000000ll;
      static auto base_tscv=q.tscv-60*2400000000ll;
      //                              GMMMKKK111__
      #define F std::to_string
      return (
        "("+
        //F(q.f)+","+F(q.c)+","+
        FToS1(double(q.c-base_qc)*(1e6)/q.f)+"us"
        ","+F(q.tscv-base_tscv)+
        ","+F(q.tsca)+
        //","+FToS1(q.ppi.CurrentMhz/1e3)+"GHz"
        ")"
      );
      #undef F
    }
  };
  struct t_cool_msg{
    string t;
    string name;
    int x,y;
    MSG msg;
    //static string id2str(int id){
    //  static vector<string> arr;
    //  if(arr.empty())arr.resize(9000);
    //  if(!qap_check_id(arr,id))return id2str_impl(id);
    //  auto&s=arr[id];
    //  if(s.empty())s=id2str_impl(id);
    //  return s;
    //}
    static string id2str(int id){
      auto*p=id2str_impl_v2(id);
      return p?p:"unk("+std::to_string(id)+")";
    }
    static const char*id2str_impl_v2(int id){
      #define F(A,B)case A:return #B;
      switch(id)
      {
        F(0,WM_NULL)
        F(1,WM_CREATE)
        F(2,WM_DESTROY)
        F(3,WM_MOVE)
        F(5,WM_SIZE)
        F(6,WM_ACTIVATE)
        F(7,WM_SETFOCUS)
        F(8,WM_KILLFOCUS)
        F(10,WM_ENABLE)
        F(11,WM_SETREDRAW)
        F(12,WM_SETTEXT)
        F(13,WM_GETTEXT)
        F(14,WM_GETTEXTLENGTH)
        F(15,WM_PAINT)
        F(16,WM_CLOSE)
        F(17,WM_QUERYENDSESSION)
        F(18,WM_QUIT)
        F(19,WM_QUERYOPEN)
        F(20,WM_ERASEBKGND)
        F(21,WM_SYSCOLORCHANGE)
        F(22,WM_ENDSESSION)
        F(24,WM_SHOWWINDOW)
        F(25,WM_CTLCOLOR)
        F(26,WM_WININICHANGE)
        F(27,WM_DEVMODECHANGE)
        F(28,WM_ACTIVATEAPP)
        F(29,WM_FONTCHANGE)
        F(30,WM_TIMECHANGE)
        F(31,WM_CANCELMODE)
        F(32,WM_SETCURSOR)
        F(33,WM_MOUSEACTIVATE)
        F(34,WM_CHILDACTIVATE)
        F(35,WM_QUEUESYNC)
        F(36,WM_GETMINMAXINFO)
        F(38,WM_PAINTICON)
        F(39,WM_ICONERASEBKGND)
        F(40,WM_NEXTDLGCTL)
        F(42,WM_SPOOLERSTATUS)
        F(43,WM_DRAWITEM)
        F(44,WM_MEASUREITEM)
        F(45,WM_DELETEITEM)
        F(46,WM_VKEYTOITEM)
        F(47,WM_CHARTOITEM)
        F(48,WM_SETFONT)
        F(49,WM_GETFONT)
        F(50,WM_SETHOTKEY)
        F(51,WM_GETHOTKEY)
        F(55,WM_QUERYDRAGICON)
        F(57,WM_COMPAREITEM)
        F(61,WM_GETOBJECT)
        F(65,WM_COMPACTING)
        F(68,WM_COMMNOTIFY)
        F(70,WM_WINDOWPOSCHANGING)
        F(71,WM_WINDOWPOSCHANGED)
        F(72,WM_POWER)
        F(73,WM_COPYGLOBALDATA)
        F(74,WM_COPYDATA)
        F(75,WM_CANCELJOURNAL)
        F(78,WM_NOTIFY)
        F(80,WM_INPUTLANGCHANGEREQUEST)
        F(81,WM_INPUTLANGCHANGE)
        F(82,WM_TCARD)
        F(83,WM_HELP)
        F(84,WM_USERCHANGED)
        F(85,WM_NOTIFYFORMAT)
        F(123,WM_CONTEXTMENU)
        F(124,WM_STYLECHANGING)
        F(125,WM_STYLECHANGED)
        F(126,WM_DISPLAYCHANGE)
        F(127,WM_GETICON)
        F(128,WM_SETICON)
        F(129,WM_NCCREATE)
        F(130,WM_NCDESTROY)
        F(131,WM_NCCALCSIZE)
        F(132,WM_NCHITTEST)
        F(133,WM_NCPAINT)
        F(134,WM_NCACTIVATE)
        F(135,WM_GETDLGCODE)
        F(136,WM_SYNCPAINT)
        F(160,WM_NCMOUSEMOVE)
        F(161,WM_NCLBUTTONDOWN)
        F(162,WM_NCLBUTTONUP)
        F(163,WM_NCLBUTTONDBLCLK)
        F(164,WM_NCRBUTTONDOWN)
        F(165,WM_NCRBUTTONUP)
        F(166,WM_NCRBUTTONDBLCLK)
        F(167,WM_NCMBUTTONDOWN)
        F(168,WM_NCMBUTTONUP)
        F(169,WM_NCMBUTTONDBLCLK)
        F(171,WM_NCXBUTTONDOWN)
        F(172,WM_NCXBUTTONUP)
        F(173,WM_NCXBUTTONDBLCLK)
        F(176,EM_GETSEL)
        F(177,EM_SETSEL)
        F(178,EM_GETRECT)
        F(179,EM_SETRECT)
        F(180,EM_SETRECTNP)
        F(181,EM_SCROLL)
        F(182,EM_LINESCROLL)
        F(183,EM_SCROLLCARET)
        F(185,EM_GETMODIFY)
        F(187,EM_SETMODIFY)
        F(188,EM_GETLINECOUNT)
        F(189,EM_LINEINDEX)
        F(190,EM_SETHANDLE)
        F(191,EM_GETHANDLE)
        F(192,EM_GETTHUMB)
        F(193,EM_LINELENGTH)
        F(194,EM_REPLACESEL)
        F(195,EM_SETFONT)
        F(196,EM_GETLINE)
        F(197,(EM_LIMITTEXT,EM_SETLIMITTEXT))
        F(198,EM_CANUNDO)
        F(199,EM_UNDO)
        F(200,EM_FMTLINES)
        F(201,EM_LINEFROMCHAR)
        F(202,EM_SETWORDBREAK)
        F(203,EM_SETTABSTOPS)
        F(204,EM_SETPASSWORDCHAR)
        F(205,EM_EMPTYUNDOBUFFER)
        F(206,EM_GETFIRSTVISIBLELINE)
        F(207,EM_SETREADONLY)
        F(209,(EM_SETWORDBREAKPROC,EM_GETWORDBREAKPROC))
        F(210,EM_GETPASSWORDCHAR)
        F(211,EM_SETMARGINS)
        F(212,EM_GETMARGINS)
        F(213,EM_GETLIMITTEXT)
        F(214,EM_POSFROMCHAR)
        F(215,EM_CHARFROMPOS)
        F(216,EM_SETIMESTATUS)
        F(217,EM_GETIMESTATUS)
        F(224,SBM_SETPOS)
        F(225,SBM_GETPOS)
        F(226,SBM_SETRANGE)
        F(227,SBM_GETRANGE)
        F(228,SBM_ENABLE_ARROWS)
        F(230,SBM_SETRANGEREDRAW)
        F(233,SBM_SETSCROLLINFO)
        F(234,SBM_GETSCROLLINFO)
        F(235,SBM_GETSCROLLBARINFO)
        F(240,BM_GETCHECK)
        F(241,BM_SETCHECK)
        F(242,BM_GETSTATE)
        F(243,BM_SETSTATE)
        F(244,BM_SETSTYLE)
        F(245,BM_CLICK)
        F(246,BM_GETIMAGE)
        F(247,BM_SETIMAGE)
        F(248,BM_SETDONTCLICK)
        F(255,WM_INPUT)
        F(256,WM_KEYDOWN)
        F(257,WM_KEYUP)
        F(258,WM_CHAR)
        F(259,WM_DEADCHAR)
        F(260,WM_SYSKEYDOWN)
        F(261,WM_SYSKEYUP)
        F(262,WM_SYSCHAR)
        F(263,WM_SYSDEADCHAR)
        F(265,(WM_UNICHAR,WM_WNT_CONVERTREQUESTEX))
        F(266,WM_CONVERTREQUEST)
        F(267,WM_CONVERTRESULT)
        F(268,WM_INTERIM)
        F(269,WM_IME_STARTCOMPOSITION)
        F(270,WM_IME_ENDCOMPOSITION)
        F(271,WM_IME_COMPOSITION)
        F(272,WM_INITDIALOG)
        F(273,WM_COMMAND)
        F(274,WM_SYSCOMMAND)
        F(275,WM_TIMER)
        F(276,WM_HSCROLL)
        F(277,WM_VSCROLL)
        F(278,WM_INITMENU)
        F(279,WM_INITMENUPOPUP)
        F(280,WM_SYSTIMER)
        F(287,WM_MENUSELECT)
        F(288,WM_MENUCHAR)
        F(289,WM_ENTERIDLE)
        F(290,WM_MENURBUTTONUP)
        F(291,WM_MENUDRAG)
        F(292,WM_MENUGETOBJECT)
        F(293,WM_UNINITMENUPOPUP)
        F(294,WM_MENUCOMMAND)
        F(295,WM_CHANGEUISTATE)
        F(296,WM_UPDATEUISTATE)
        F(297,WM_QUERYUISTATE)
        F(306,WM_CTLCOLORMSGBOX)
        F(307,WM_CTLCOLOREDIT)
        F(308,WM_CTLCOLORLISTBOX)
        F(309,WM_CTLCOLORBTN)
        F(310,WM_CTLCOLORDLG)
        F(311,WM_CTLCOLORSCROLLBAR)
        F(312,WM_CTLCOLORSTATIC)
        F(512,WM_MOUSEMOVE)
        F(513,WM_LBUTTONDOWN)
        F(514,WM_LBUTTONUP)
        F(515,WM_LBUTTONDBLCLK)
        F(516,WM_RBUTTONDOWN)
        F(517,WM_RBUTTONUP)
        F(518,WM_RBUTTONDBLCLK)
        F(519,WM_MBUTTONDOWN)
        F(520,WM_MBUTTONUP)
        F(521,WM_MBUTTONDBLCLK)
        F(522,WM_MOUSEWHEEL)
        F(523,WM_XBUTTONDOWN)
        F(524,WM_XBUTTONUP)
        F(525,WM_XBUTTONDBLCLK)
        F(526,WM_MOUSEHWHEEL)
        F(528,WM_PARENTNOTIFY)
        F(529,WM_ENTERMENULOOP)
        F(530,WM_EXITMENULOOP)
        F(531,WM_NEXTMENU)
        F(532,WM_SIZING)
        F(533,WM_CAPTURECHANGED)
        F(534,WM_MOVING)
        F(536,WM_POWERBROADCAST)
        F(537,WM_DEVICECHANGE)
        F(544,WM_MDICREATE)
        F(545,WM_MDIDESTROY)
        F(546,WM_MDIACTIVATE)
        F(547,WM_MDIRESTORE)
        F(548,WM_MDINEXT)
        F(549,WM_MDIMAXIMIZE)
        F(550,WM_MDITILE)
        F(551,WM_MDICASCADE)
        F(552,WM_MDIICONARRANGE)
        F(553,WM_MDIGETACTIVE)
        F(560,WM_MDISETMENU)
        F(561,WM_ENTERSIZEMOVE)
        F(562,WM_EXITSIZEMOVE)
        F(563,WM_DROPFILES)
        F(564,WM_MDIREFRESHMENU)
        F(640,WM_IME_REPORT)
        F(641,WM_IME_SETCONTEXT)
        F(642,WM_IME_NOTIFY)
        F(643,WM_IME_CONTROL)
        F(644,WM_IME_COMPOSITIONFULL)
        F(645,WM_IME_SELECT)
        F(646,WM_IME_CHAR)
        F(648,WM_IME_REQUEST)
        F(656,(WM_IMEKEYDOWN,WM_IME_KEYDOWN))
        F(657,(WM_IMEKEYUP,WM_IME_KEYUP))
        F(672,WM_NCMOUSEHOVER)
        F(673,WM_MOUSEHOVER)
        F(674,WM_NCMOUSELEAVE)
        F(675,WM_MOUSELEAVE)
        F(768,WM_CUT)
        F(769,WM_COPY)
        F(770,WM_PASTE)
        F(771,WM_CLEAR)
        F(772,WM_UNDO)
        F(773,WM_RENDERFORMAT)
        F(774,WM_RENDERALLFORMATS)
        F(775,WM_DESTROYCLIPBOARD)
        F(776,WM_DRAWCLIPBOARD)
        F(777,WM_PAINTCLIPBOARD)
        F(778,WM_VSCROLLCLIPBOARD)
        F(779,WM_SIZECLIPBOARD)
        F(780,WM_ASKCBFORMATNAME)
        F(781,WM_CHANGECBCHAIN)
        F(782,WM_HSCROLLCLIPBOARD)
        F(783,WM_QUERYNEWPALETTE)
        F(784,WM_PALETTEISCHANGING)
        F(785,WM_PALETTECHANGED)
        F(786,WM_HOTKEY)
        F(791,WM_PRINT)
        F(792,WM_PRINTCLIENT)
        F(793,WM_APPCOMMAND)
        F(856,WM_HANDHELDFIRST)
        F(863,WM_HANDHELDLAST)
        F(864,WM_AFXFIRST)
        F(895,WM_AFXLAST)
        F(896,WM_PENWINFIRST)
        F(897,WM_RCRESULT)
        F(898,WM_HOOKRCRESULT)
        F(899,(WM_GLOBALRCCHANGE,WM_PENMISCINFO))
        F(900,WM_SKB)
        F(901,(WM_HEDITCTL,WM_PENCTL))
        F(902,WM_PENMISC)
        F(903,WM_CTLINIT)
        F(904,WM_PENEVENT)
        F(911,WM_PENWINLAST)
        F(1024,(DDM_SETFMT,DM_GETDEFID,NIN_SELECT,TBM_GETPOS,WM_PSD_PAGESETUPDLG,WM_USER))
        F(1025,(CBEM_INSERTITEMA,DDM_DRAW,DM_SETDEFID,HKM_SETHOTKEY,PBM_SETRANGE,RB_INSERTBANDA,SB_SETTEXTA,TB_ENABLEBUTTON,TBM_GETRANGEMIN,TTM_ACTIVATE,WM_CHOOSEFONT_GETLOGFONT,WM_PSD_FULLPAGERECT))
        F(1026,(CBEM_SETIMAGELIST,DDM_CLOSE,DM_REPOSITION,HKM_GETHOTKEY,PBM_SETPOS,RB_DELETEBAND,SB_GETTEXTA,TB_CHECKBUTTON,TBM_GETRANGEMAX,WM_PSD_MINMARGINRECT))
        F(1027,(CBEM_GETIMAGELIST,DDM_BEGIN,HKM_SETRULES,PBM_DELTAPOS,RB_GETBARINFO,SB_GETTEXTLENGTHA,TBM_GETTIC,TB_PRESSBUTTON,TTM_SETDELAYTIME,WM_PSD_MARGINRECT))
        F(1028,(CBEM_GETITEMA,DDM_END,PBM_SETSTEP,RB_SETBARINFO,SB_SETPARTS,TB_HIDEBUTTON,TBM_SETTIC,TTM_ADDTOOLA,WM_PSD_GREEKTEXTRECT))
        F(1029,(CBEM_SETITEMA,PBM_STEPIT,TB_INDETERMINATE,TBM_SETPOS,TTM_DELTOOLA,WM_PSD_ENVSTAMPRECT))
        F(1030,(CBEM_GETCOMBOCONTROL,PBM_SETRANGE32,RB_SETBANDINFOA,SB_GETPARTS,TB_MARKBUTTON,TBM_SETRANGE,TTM_NEWTOOLRECTA,WM_PSD_YAFULLPAGERECT))
        F(1031,(CBEM_GETEDITCONTROL,PBM_GETRANGE,RB_SETPARENT,SB_GETBORDERS,TBM_SETRANGEMIN,TTM_RELAYEVENT))
        F(1032,(CBEM_SETEXSTYLE,PBM_GETPOS,RB_HITTEST,SB_SETMINHEIGHT,TBM_SETRANGEMAX,TTM_GETTOOLINFOA))
        F(1033,(CBEM_GETEXSTYLE,CBEM_GETEXTENDEDSTYLE,PBM_SETBARCOLOR,RB_GETRECT,SB_SIMPLE,TB_ISBUTTONENABLED,TBM_CLEARTICS,TTM_SETTOOLINFOA))
        F(1034,(CBEM_HASEDITCHANGED,RB_INSERTBANDW,SB_GETRECT,TB_ISBUTTONCHECKED,TBM_SETSEL,TTM_HITTESTA,WIZ_QUERYNUMPAGES))
        F(1035,(CBEM_INSERTITEMW,RB_SETBANDINFOW,SB_SETTEXTW,TB_ISBUTTONPRESSED,TBM_SETSELSTART,TTM_GETTEXTA,WIZ_NEXT))
        F(1036,(CBEM_SETITEMW,RB_GETBANDCOUNT,SB_GETTEXTLENGTHW,TB_ISBUTTONHIDDEN,TBM_SETSELEND,TTM_UPDATETIPTEXTA,WIZ_PREV))
        F(1037,(CBEM_GETITEMW,RB_GETROWCOUNT,SB_GETTEXTW,TB_ISBUTTONINDETERMINATE,TTM_GETTOOLCOUNT))
        F(1038,(CBEM_SETEXTENDEDSTYLE,RB_GETROWHEIGHT,SB_ISSIMPLE,TB_ISBUTTONHIGHLIGHTED,TBM_GETPTICS,TTM_ENUMTOOLSA))
        F(1039,(SB_SETICON,TBM_GETTICPOS,TTM_GETCURRENTTOOLA))
        F(1040,(RB_IDTOINDEX,SB_SETTIPTEXTA,TBM_GETNUMTICS,TTM_WINDOWFROMPOINT))
        F(1041,(RB_GETTOOLTIPS,SB_SETTIPTEXTW,TBM_GETSELSTART,TB_SETSTATE,TTM_TRACKACTIVATE))
        F(1042,(RB_SETTOOLTIPS,SB_GETTIPTEXTA,TB_GETSTATE,TBM_GETSELEND,TTM_TRACKPOSITION))
        F(1043,(RB_SETBKCOLOR,SB_GETTIPTEXTW,TB_ADDBITMAP,TBM_CLEARSEL,TTM_SETTIPBKCOLOR))
        F(1044,(RB_GETBKCOLOR,SB_GETICON,TB_ADDBUTTONSA,TBM_SETTICFREQ,TTM_SETTIPTEXTCOLOR))
        F(1045,(RB_SETTEXTCOLOR,TB_INSERTBUTTONA,TBM_SETPAGESIZE,TTM_GETDELAYTIME))
        F(1046,(RB_GETTEXTCOLOR,TB_DELETEBUTTON,TBM_GETPAGESIZE,TTM_GETTIPBKCOLOR))
        F(1047,(RB_SIZETORECT,TB_GETBUTTON,TBM_SETLINESIZE,TTM_GETTIPTEXTCOLOR))
        F(1048,(RB_BEGINDRAG,TB_BUTTONCOUNT,TBM_GETLINESIZE,TTM_SETMAXTIPWIDTH))
        F(1049,(RB_ENDDRAG,TB_COMMANDTOINDEX,TBM_GETTHUMBRECT,TTM_GETMAXTIPWIDTH))
        F(1050,(RB_DRAGMOVE,TBM_GETCHANNELRECT,TB_SAVERESTOREA,TTM_SETMARGIN))
        F(1051,(RB_GETBARHEIGHT,TB_CUSTOMIZE,TBM_SETTHUMBLENGTH,TTM_GETMARGIN))
        F(1052,(RB_GETBANDINFOW,TB_ADDSTRINGA,TBM_GETTHUMBLENGTH,TTM_POP))
        F(1053,(RB_GETBANDINFOA,TB_GETITEMRECT,TBM_SETTOOLTIPS,TTM_UPDATE))
        F(1054,(RB_MINIMIZEBAND,TB_BUTTONSTRUCTSIZE,TBM_GETTOOLTIPS,TTM_GETBUBBLESIZE))
        F(1055,(RB_MAXIMIZEBAND,TBM_SETTIPSIDE,TB_SETBUTTONSIZE,TTM_ADJUSTRECT))
        F(1056,(TBM_SETBUDDY,TB_SETBITMAPSIZE,TTM_SETTITLEA))
        F(1057,(MSG_FTS_JUMP_VA,TB_AUTOSIZE,TBM_GETBUDDY,TTM_SETTITLEW))
        F(1058,RB_GETBANDBORDERS)
        F(1059,(MSG_FTS_JUMP_QWORD,RB_SHOWBAND,TB_GETTOOLTIPS))
        F(1060,(MSG_REINDEX_REQUEST,TB_SETTOOLTIPS))
        F(1061,(MSG_FTS_WHERE_IS_IT,RB_SETPALETTE,TB_SETPARENT))
        F(1062,RB_GETPALETTE)
        F(1063,(RB_MOVEBAND,TB_SETROWS))
        F(1064,TB_GETROWS)
        F(1065,TB_GETBITMAPFLAGS)
        F(1066,TB_SETCMDID)
        F(1067,(RB_PUSHCHEVRON,TB_CHANGEBITMAP))
        F(1068,TB_GETBITMAP)
        F(1069,(MSG_GET_DEFFONT,TB_GETBUTTONTEXTA))
        F(1070,TB_REPLACEBITMAP)
        F(1071,TB_SETINDENT)
        F(1072,TB_SETIMAGELIST)
        F(1073,TB_GETIMAGELIST)
        F(1074,(TB_LOADIMAGES,EM_CANPASTE,TTM_ADDTOOLW))
        F(1075,(EM_DISPLAYBAND,TB_GETRECT,TTM_DELTOOLW))
        F(1076,(EM_EXGETSEL,TB_SETHOTIMAGELIST,TTM_NEWTOOLRECTW))
        F(1077,(EM_EXLIMITTEXT,TB_GETHOTIMAGELIST,TTM_GETTOOLINFOW))
        F(1078,(EM_EXLINEFROMCHAR,TB_SETDISABLEDIMAGELIST,TTM_SETTOOLINFOW))
        F(1079,(EM_EXSETSEL,TB_GETDISABLEDIMAGELIST,TTM_HITTESTW))
        F(1080,(EM_FINDTEXT,TB_SETSTYLE,TTM_GETTEXTW))
        F(1081,(EM_FORMATRANGE,TB_GETSTYLE,TTM_UPDATETIPTEXTW))
        F(1082,(EM_GETCHARFORMAT,TB_GETBUTTONSIZE,TTM_ENUMTOOLSW))
        F(1083,(EM_GETEVENTMASK,TB_SETBUTTONWIDTH,TTM_GETCURRENTTOOLW))
        F(1084,(EM_GETOLEINTERFACE,TB_SETMAXTEXTROWS))
        F(1085,(EM_GETPARAFORMAT,TB_GETTEXTROWS))
        F(1086,(EM_GETSELTEXT,TB_GETOBJECT))
        F(1087,(EM_HIDESELECTION,TB_GETBUTTONINFOW))
        F(1088,(EM_PASTESPECIAL,TB_SETBUTTONINFOW))
        F(1089,(EM_REQUESTRESIZE,TB_GETBUTTONINFOA))
        F(1090,(EM_SELECTIONTYPE,TB_SETBUTTONINFOA))
        F(1091,(EM_SETBKGNDCOLOR,TB_INSERTBUTTONW))
        F(1092,(EM_SETCHARFORMAT,TB_ADDBUTTONSW))
        F(1093,(EM_SETEVENTMASK,TB_HITTEST))
        F(1094,(EM_SETOLECALLBACK,TB_SETDRAWTEXTFLAGS))
        F(1095,(EM_SETPARAFORMAT,TB_GETHOTITEM))
        F(1096,(EM_SETTARGETDEVICE,TB_SETHOTITEM))
        F(1097,(EM_STREAMIN,TB_SETANCHORHIGHLIGHT))
        F(1098,(EM_STREAMOUT,TB_GETANCHORHIGHLIGHT))
        F(1099,(EM_GETTEXTRANGE,TB_GETBUTTONTEXTW))
        F(1100,(EM_FINDWORDBREAK,TB_SAVERESTOREW))
        F(1101,(EM_SETOPTIONS,TB_ADDSTRINGW))
        F(1102,(EM_GETOPTIONS,TB_MAPACCELERATORA))
        F(1103,(EM_FINDTEXTEX,TB_GETINSERTMARK))
        F(1104,(EM_GETWORDBREAKPROCEX,TB_SETINSERTMARK))
        F(1105,(EM_SETWORDBREAKPROCEX,TB_INSERTMARKHITTEST))
        F(1106,(EM_SETUNDOLIMIT,TB_MOVEBUTTON))
        F(1107,TB_GETMAXSIZE)
        F(1108,(EM_REDO,TB_SETEXTENDEDSTYLE))
        F(1109,(EM_CANREDO,TB_GETEXTENDEDSTYLE))
        F(1110,(EM_GETUNDONAME,TB_GETPADDING))
        F(1111,(EM_GETREDONAME,TB_SETPADDING))
        F(1112,(EM_STOPGROUPTYPING,TB_SETINSERTMARKCOLOR))
        F(1113,(EM_SETTEXTMODE,TB_GETINSERTMARKCOLOR))
        F(1114,(EM_GETTEXTMODE,TB_MAPACCELERATORW))
        F(1115,(EM_AUTOURLDETECT,TB_GETSTRINGW))
        F(1116,(EM_GETAUTOURLDETECT,TB_GETSTRINGA))
        F(1117,EM_SETPALETTE)
        F(1118,EM_GETTEXTEX)
        F(1119,EM_GETTEXTLENGTHEX)
        F(1120,EM_SHOWSCROLLBAR)
        F(1121,EM_SETTEXTEX)
        F(1123,TAPI_REPLY)
        F(1124,(ACM_OPENA,BFFM_SETSTATUSTEXTA,CDM_GETSPEC,EM_SETPUNCTUATION,IPM_CLEARADDRESS,WM_CAP_UNICODE_START))
        F(1125,(ACM_PLAY,BFFM_ENABLEOK,CDM_GETFILEPATH,EM_GETPUNCTUATION,IPM_SETADDRESS,PSM_SETCURSEL,UDM_SETRANGE,WM_CHOOSEFONT_SETLOGFONT))
        F(1126,(ACM_STOP,BFFM_SETSELECTIONA,CDM_GETFOLDERPATH,EM_SETWORDWRAPMODE,IPM_GETADDRESS,PSM_REMOVEPAGE,UDM_GETRANGE,WM_CAP_SET_CALLBACK_ERRORW,WM_CHOOSEFONT_SETFLAGS))
        F(1127,(ACM_OPENW,BFFM_SETSELECTIONW,CDM_GETFOLDERIDLIST,EM_GETWORDWRAPMODE,IPM_SETRANGE,PSM_ADDPAGE,UDM_SETPOS,WM_CAP_SET_CALLBACK_STATUSW))
        F(1128,(BFFM_SETSTATUSTEXTW,CDM_SETCONTROLTEXT,EM_SETIMECOLOR,IPM_SETFOCUS,PSM_CHANGED,UDM_GETPOS))
        F(1129,(CDM_HIDECONTROL,EM_GETIMECOLOR,IPM_ISBLANK,PSM_RESTARTWINDOWS,UDM_SETBUDDY))
        F(1130,(CDM_SETDEFEXT,EM_SETIMEOPTIONS,PSM_REBOOTSYSTEM,UDM_GETBUDDY))
        F(1131,(EM_GETIMEOPTIONS,PSM_CANCELTOCLOSE,UDM_SETACCEL))
        F(1132,(EM_CONVPOSITION,EM_CONVPOSITION,PSM_QUERYSIBLINGS,UDM_GETACCEL))
        F(1133,(MCIWNDM_GETZOOM,PSM_UNCHANGED,UDM_SETBASE))
        F(1134,(PSM_APPLY,UDM_GETBASE))
        F(1135,(PSM_SETTITLEA,UDM_SETRANGE32))
        F(1136,(PSM_SETWIZBUTTONS,UDM_GETRANGE32,WM_CAP_DRIVER_GET_NAMEW))
        F(1137,(PSM_PRESSBUTTON,UDM_SETPOS32,WM_CAP_DRIVER_GET_VERSIONW))
        F(1138,(PSM_SETCURSELID,UDM_GETPOS32))
        F(1139,PSM_SETFINISHTEXTA)
        F(1140,PSM_GETTABCONTROL)
        F(1141,PSM_ISDIALOGMESSAGE)
        F(1142,(MCIWNDM_REALIZE,PSM_GETCURRENTPAGEHWND))
        F(1143,(MCIWNDM_SETTIMEFORMATA,PSM_INSERTPAGE))
        F(1144,(EM_SETLANGOPTIONS,MCIWNDM_GETTIMEFORMATA,PSM_SETTITLEW,WM_CAP_FILE_SET_CAPTURE_FILEW))
        F(1145,(EM_GETLANGOPTIONS,MCIWNDM_VALIDATEMEDIA,PSM_SETFINISHTEXTW,WM_CAP_FILE_GET_CAPTURE_FILEW))
        F(1146,EM_GETIMECOMPMODE)
        F(1147,(EM_FINDTEXTW,MCIWNDM_PLAYTO,WM_CAP_FILE_SAVEASW))
        F(1148,(EM_FINDTEXTEXW,MCIWNDM_GETFILENAMEA))
        F(1149,(EM_RECONVERSION,MCIWNDM_GETDEVICEA,PSM_SETHEADERTITLEA,WM_CAP_FILE_SAVEDIBW))
        F(1150,(EM_SETIMEMODEBIAS,MCIWNDM_GETPALETTE,PSM_SETHEADERTITLEW))
        F(1151,(EM_GETIMEMODEBIAS,MCIWNDM_SETPALETTE,PSM_SETHEADERSUBTITLEA))
        F(1152,(MCIWNDM_GETERRORA,PSM_SETHEADERSUBTITLEW))
        F(1153,PSM_HWNDTOINDEX)
        F(1154,PSM_INDEXTOHWND)
        F(1155,(MCIWNDM_SETINACTIVETIMER,PSM_PAGETOINDEX))
        F(1156,PSM_INDEXTOPAGE)
        F(1157,(DL_BEGINDRAG,MCIWNDM_GETINACTIVETIMER,PSM_IDTOINDEX))
        F(1158,(DL_DRAGGING,PSM_INDEXTOID))
        F(1159,(DL_DROPPED,PSM_GETRESULT))
        F(1160,(DL_CANCELDRAG,PSM_RECALCPAGESIZES))
        F(1164,MCIWNDM_GET_SOURCE)
        F(1165,MCIWNDM_PUT_SOURCE)
        F(1166,MCIWNDM_GET_DEST)
        F(1167,MCIWNDM_PUT_DEST)
        F(1168,MCIWNDM_CAN_PLAY)
        F(1169,MCIWNDM_CAN_WINDOW)
        F(1170,MCIWNDM_CAN_RECORD)
        F(1171,MCIWNDM_CAN_SAVE)
        F(1172,MCIWNDM_CAN_EJECT)
        F(1173,MCIWNDM_CAN_CONFIG)
        F(1174,(IE_GETINK,MCIWNDM_PALETTEKICK))
        F(1175,IE_SETINK)
        F(1176,IE_GETPENTIP)
        F(1177,IE_SETPENTIP)
        F(1178,IE_GETERASERTIP)
        F(1179,IE_SETERASERTIP)
        F(1180,IE_GETBKGND)
        F(1181,IE_SETBKGND)
        F(1182,IE_GETGRIDORIGIN)
        F(1183,IE_SETGRIDORIGIN)
        F(1184,IE_GETGRIDPEN)
        F(1185,IE_SETGRIDPEN)
        F(1186,IE_GETGRIDSIZE)
        F(1187,IE_SETGRIDSIZE)
        F(1188,IE_GETMODE)
        F(1189,IE_SETMODE)
        F(1190,(IE_GETINKRECT,WM_CAP_SET_MCI_DEVICEW))
        F(1191,WM_CAP_GET_MCI_DEVICEW)
        F(1204,WM_CAP_PAL_OPENW)
        F(1205,WM_CAP_PAL_SAVEW)
        F(1208,IE_GETAPPDATA)
        F(1209,IE_SETAPPDATA)
        F(1210,IE_GETDRAWOPTS)
        F(1211,IE_SETDRAWOPTS)
        F(1212,IE_GETFORMAT)
        F(1213,IE_SETFORMAT)
        F(1214,IE_GETINKINPUT)
        F(1215,IE_SETINKINPUT)
        F(1216,IE_GETNOTIFY)
        F(1217,IE_SETNOTIFY)
        F(1218,IE_GETRECOG)
        F(1219,IE_SETRECOG)
        F(1220,IE_GETSECURITY)
        F(1221,IE_SETSECURITY)
        F(1222,IE_GETSEL)
        F(1223,IE_SETSEL)
        F(1224,(EM_SETBIDIOPTIONS,IE_DOCOMMAND,MCIWNDM_NOTIFYMODE))
        F(1225,(EM_GETBIDIOPTIONS,IE_GETCOMMAND))
        F(1226,(EM_SETTYPOGRAPHYOPTIONS,IE_GETCOUNT))
        F(1227,(EM_GETTYPOGRAPHYOPTIONS,IE_GETGESTURE,MCIWNDM_NOTIFYMEDIA))
        F(1228,(EM_SETEDITSTYLE,IE_GETMENU))
        F(1229,(EM_GETEDITSTYLE,IE_GETPAINTDC,MCIWNDM_NOTIFYERROR))
        F(1230,IE_GETPDEVENT)
        F(1231,IE_GETSELCOUNT)
        F(1232,IE_GETSELITEMS)
        F(1233,IE_GETSTYLE)
        F(1243,MCIWNDM_SETTIMEFORMATW)
        F(1244,(EM_OUTLINE,MCIWNDM_GETTIMEFORMATW))
        F(1245,EM_GETSCROLLPOS)
        F(1246,(EM_SETSCROLLPOS,EM_SETSCROLLPOS))
        F(1247,EM_SETFONTSIZE)
        F(1248,(EM_GETZOOM,MCIWNDM_GETFILENAMEW))
        F(1249,(EM_SETZOOM,MCIWNDM_GETDEVICEW))
        F(1250,EM_GETVIEWKIND)
        F(1251,EM_SETVIEWKIND)
        F(1252,(EM_GETPAGE,MCIWNDM_GETERRORW))
        F(1253,EM_SETPAGE)
        F(1254,EM_GETHYPHENATEINFO)
        F(1255,EM_SETHYPHENATEINFO)
        F(1259,EM_GETPAGEROTATE)
        F(1260,EM_SETPAGEROTATE)
        F(1261,EM_GETCTFMODEBIAS)
        F(1262,EM_SETCTFMODEBIAS)
        F(1264,EM_GETCTFOPENSTATUS)
        F(1265,EM_SETCTFOPENSTATUS)
        F(1266,EM_GETIMECOMPTEXT)
        F(1267,EM_ISIME)
        F(1268,EM_GETIMEPROPERTY)
        F(1293,EM_GETQUERYRTFOBJ)
        F(1294,EM_SETQUERYRTFOBJ)
        F(1536,FM_GETFOCUS)
        F(1537,FM_GETDRIVEINFOA)
        F(1538,FM_GETSELCOUNT)
        F(1539,FM_GETSELCOUNTLFN)
        F(1540,FM_GETFILESELA)
        F(1541,FM_GETFILESELLFNA)
        F(1542,FM_REFRESH_WINDOWS)
        F(1543,FM_RELOAD_EXTENSIONS)
        F(1553,FM_GETDRIVEINFOW)
        F(1556,FM_GETFILESELW)
        F(1557,FM_GETFILESELLFNW)
        F(1625,WLX_WM_SAS)
        F(2024,(SM_GETSELCOUNT,UM_GETSELCOUNT,WM_CPL_LAUNCH))
        F(2025,(SM_GETSERVERSELA,UM_GETUSERSELA,WM_CPL_LAUNCHED))
        F(2026,(SM_GETSERVERSELW,UM_GETUSERSELW))
        F(2027,(SM_GETCURFOCUSA,UM_GETGROUPSELA))
        F(2028,(SM_GETCURFOCUSW,UM_GETGROUPSELW))
        F(2029,(SM_GETOPTIONS,UM_GETCURFOCUSA))
        F(2030,UM_GETCURFOCUSW)
        F(2031,UM_GETOPTIONS)
        F(2032,UM_GETOPTIONS2)
        F(4096,LVM_GETBKCOLOR)
        F(4097,LVM_SETBKCOLOR)
        F(4098,LVM_GETIMAGELIST)
        F(4099,LVM_SETIMAGELIST)
        F(4100,LVM_GETITEMCOUNT)
        F(4101,LVM_GETITEMA)
        F(4102,LVM_SETITEMA)
        F(4103,LVM_INSERTITEMA)
        F(4104,LVM_DELETEITEM)
        F(4105,LVM_DELETEALLITEMS)
        F(4106,LVM_GETCALLBACKMASK)
        F(4107,LVM_SETCALLBACKMASK)
        F(4108,LVM_GETNEXTITEM)
        F(4109,LVM_FINDITEMA)
        F(4110,LVM_GETITEMRECT)
        F(4111,LVM_SETITEMPOSITION)
        F(4112,LVM_GETITEMPOSITION)
        F(4113,LVM_GETSTRINGWIDTHA)
        F(4114,LVM_HITTEST)
        F(4115,LVM_ENSUREVISIBLE)
        F(4116,LVM_SCROLL)
        F(4117,LVM_REDRAWITEMS)
        F(4118,LVM_ARRANGE)
        F(4119,LVM_EDITLABELA)
        F(4120,LVM_GETEDITCONTROL)
        F(4121,LVM_GETCOLUMNA)
        F(4122,LVM_SETCOLUMNA)
        F(4123,LVM_INSERTCOLUMNA)
        F(4124,LVM_DELETECOLUMN)
        F(4125,LVM_GETCOLUMNWIDTH)
        F(4126,LVM_SETCOLUMNWIDTH)
        F(4127,LVM_GETHEADER)
        F(4129,LVM_CREATEDRAGIMAGE)
        F(4130,LVM_GETVIEWRECT)
        F(4131,LVM_GETTEXTCOLOR)
        F(4132,LVM_SETTEXTCOLOR)
        F(4133,LVM_GETTEXTBKCOLOR)
        F(4134,LVM_SETTEXTBKCOLOR)
        F(4135,LVM_GETTOPINDEX)
        F(4136,LVM_GETCOUNTPERPAGE)
        F(4137,LVM_GETORIGIN)
        F(4138,LVM_UPDATE)
        F(4139,LVM_SETITEMSTATE)
        F(4140,LVM_GETITEMSTATE)
        F(4141,LVM_GETITEMTEXTA)
        F(4142,LVM_SETITEMTEXTA)
        F(4143,LVM_SETITEMCOUNT)
        F(4144,LVM_SORTITEMS)
        F(4145,LVM_SETITEMPOSITION32)
        F(4146,LVM_GETSELECTEDCOUNT)
        F(4147,LVM_GETITEMSPACING)
        F(4148,LVM_GETISEARCHSTRINGA)
        F(4149,LVM_SETICONSPACING)
        F(4150,LVM_SETEXTENDEDLISTVIEWSTYLE)
        F(4151,LVM_GETEXTENDEDLISTVIEWSTYLE)
        F(4152,LVM_GETSUBITEMRECT)
        F(4153,LVM_SUBITEMHITTEST)
        F(4154,LVM_SETCOLUMNORDERARRAY)
        F(4155,LVM_GETCOLUMNORDERARRAY)
        F(4156,LVM_SETHOTITEM)
        F(4157,LVM_GETHOTITEM)
        F(4158,LVM_SETHOTCURSOR)
        F(4159,LVM_GETHOTCURSOR)
        F(4160,LVM_APPROXIMATEVIEWRECT)
        F(4161,LVM_SETWORKAREAS)
        F(4162,LVM_GETSELECTIONMARK)
        F(4163,LVM_SETSELECTIONMARK)
        F(4164,LVM_SETBKIMAGEA)
        F(4165,LVM_GETBKIMAGEA)
        F(4166,LVM_GETWORKAREAS)
        F(4167,LVM_SETHOVERTIME)
        F(4168,LVM_GETHOVERTIME)
        F(4169,LVM_GETNUMBEROFWORKAREAS)
        F(4170,LVM_SETTOOLTIPS)
        F(4171,LVM_GETITEMW)
        F(4172,LVM_SETITEMW)
        F(4173,LVM_INSERTITEMW)
        F(4174,LVM_GETTOOLTIPS)
        F(4179,LVM_FINDITEMW)
        F(4183,LVM_GETSTRINGWIDTHW)
        F(4191,LVM_GETCOLUMNW)
        F(4192,LVM_SETCOLUMNW)
        F(4193,LVM_INSERTCOLUMNW)
        F(4211,LVM_GETITEMTEXTW)
        F(4212,LVM_SETITEMTEXTW)
        F(4213,LVM_GETISEARCHSTRINGW)
        F(4214,LVM_EDITLABELW)
        F(4235,LVM_GETBKIMAGEW)
        F(4236,LVM_SETSELECTEDCOLUMN)
        F(4237,LVM_SETTILEWIDTH)
        F(4238,LVM_SETVIEW)
        F(4239,LVM_GETVIEW)
        F(4241,LVM_INSERTGROUP)
        F(4243,LVM_SETGROUPINFO)
        F(4245,LVM_GETGROUPINFO)
        F(4246,LVM_REMOVEGROUP)
        F(4247,LVM_MOVEGROUP)
        F(4250,LVM_MOVEITEMTOGROUP)
        F(4251,LVM_SETGROUPMETRICS)
        F(4252,LVM_GETGROUPMETRICS)
        F(4253,LVM_ENABLEGROUPVIEW)
        F(4254,LVM_SORTGROUPS)
        F(4255,LVM_INSERTGROUPSORTED)
        F(4256,LVM_REMOVEALLGROUPS)
        F(4257,LVM_HASGROUP)
        F(4258,LVM_SETTILEVIEWINFO)
        F(4259,LVM_GETTILEVIEWINFO)
        F(4260,LVM_SETTILEINFO)
        F(4261,LVM_GETTILEINFO)
        F(4262,LVM_SETINSERTMARK)
        F(4263,LVM_GETINSERTMARK)
        F(4264,LVM_INSERTMARKHITTEST)
        F(4265,LVM_GETINSERTMARKRECT)
        F(4266,LVM_SETINSERTMARKCOLOR)
        F(4267,LVM_GETINSERTMARKCOLOR)
        F(4269,LVM_SETINFOTIP)
        F(4270,LVM_GETSELECTEDCOLUMN)
        F(4271,LVM_ISGROUPVIEWENABLED)
        F(4272,LVM_GETOUTLINECOLOR)
        F(4273,LVM_SETOUTLINECOLOR)
        F(4275,LVM_CANCELEDITLABEL)
        F(4276,LVM_MAPINDEXTOID)
        F(4277,LVM_MAPIDTOINDEX)
        F(4278,LVM_ISITEMVISIBLE)
        F(8192,OCM__BASE)
        F(8197,LVM_SETUNICODEFORMAT)
        F(8198,LVM_GETUNICODEFORMAT)
        F(8217,OCM_CTLCOLOR)
        F(8235,OCM_DRAWITEM)
        F(8236,OCM_MEASUREITEM)
        F(8237,OCM_DELETEITEM)
        F(8238,OCM_VKEYTOITEM)
        F(8239,OCM_CHARTOITEM)
        F(8249,OCM_COMPAREITEM)
        F(8270,OCM_NOTIFY)
        F(8465,OCM_COMMAND)
        F(8468,OCM_HSCROLL)
        F(8469,OCM_VSCROLL)
        F(8498,OCM_CTLCOLORMSGBOX)
        F(8499,OCM_CTLCOLOREDIT)
        F(8500,OCM_CTLCOLORLISTBOX)
        F(8501,OCM_CTLCOLORBTN)
        F(8502,OCM_CTLCOLORDLG)
        F(8503,OCM_CTLCOLORSCROLLBAR)
        F(8504,OCM_CTLCOLORSTATIC)
        F(8720,OCM_PARENTNOTIFY)
        F(32768,WM_APP)
        F(52429,WM_RASDIALEVENT)
      }
      #undef F
      return 0;
    }
    void timestamp(){
      string local_cur_date_str_v4();
      t=local_cur_date_str_v4();
    }
    void load(MSG src){msg=src;name=id2str(msg.message);}
    //string to_str(){
    //  vector<string> out;
    //  qap_add_back(out)=t;
    //  qap_add_back(out)=std::to_string(msg.time);
    //  qap_add_back(out)=qpc_stamp::get();
    //  qap_add_back(out)=name;
    //  qap_add_back(out)="{x:"+IToS(msg.pt.x)+",y:"+IToS(msg.pt.y)+"}";
    //  vector<string> A;{
    //    #define F(FIELD)A.push_back((#FIELD":")+std::to_string((size_t)msg.FIELD));
    //    F(hwnd);F(wParam);F(lParam);
    //    #undef F
    //  }
    //  qap_add_back(out)="{"+join(A,",")+"}";
    //  return join(out," ");
    //}
    //string to_str(){
    //  #define G(A)A+" "+
    //  return (
    //    G(t)
    //    G(std::to_string(msg.time))
    //    G(qpc_stamp::get())
    //    G(name)
    //    G("{x:"+IToS(msg.pt.x)+",y:"+IToS(msg.pt.y)+"}")
    //    #define F(FIELD)((#FIELD":")+std::to_string((size_t)msg.FIELD))
    //    G(F(hwnd)+","+F(wParam)+","+F(lParam))
    //    #undef F
    //    ""
    //  );
    //  #undef G
    //}
  };
  struct t_fast_msg{
    MSG msg;
    qpc_stamp q;
    real qms;
    FILETIME ft;
    real fms;
    int qid;
    string to_str(){
      #define G(A)A+" "+
      return (
        G(filetime_to_localstr(ft))
        G(std::to_string(msg.time))
        G(q.to_str())
        G(t_cool_msg::id2str(msg.message))
        G("{x:"+IToS(msg.pt.x)+",y:"+IToS(msg.pt.y)+"}")
        #define F(FIELD)((#FIELD":")+std::to_string((size_t)msg.FIELD))
        G(F(hwnd)+","+F(wParam)+","+F(lParam))
        #undef F
        std::to_string(qms)+"qms "+
        std::to_string(fms)+"fms "+
        std::to_string(qid)+"qid"
      );
      #undef G
    }
    void load(MSG m,int qid){
      {
        auto t0=now();
        q.load();
        qms=dmsc(now()-t0);
      }
      {
        auto t0=now();
        ft=get_systime_percise_as_filetime();
        fms=dmsc(now()-t0);
      }
      msg=m;
      this->qid=qid;
    }
  };
  vector<t_fast_msg> msglog;
  vector<string> get_msgarr(){
    vector<string> out;out.reserve(msglog.size());
    for(auto&ex:msglog)out.push_back(ex.to_str());
    return out;
  }
  vector<MSG> msg_buff;
  void Update_UG()
  {
    HWND&hWnd=Form.WinPair.hWnd;
    zDelta=0;
    Keyboard.Sync();
    if(GetForegroundWindow()==hWnd)if(GetActiveWindow()==hWnd)mpos=unsafe_GetMousePos();
    //t_fast_msg a,b,c;MSG def={0};
    //a.load(def);Sleep(0);b.load(def);Sleep(16);c.load(def);
    //string wtf;
    //wtf+=a.to_str()+",\n"+b.to_str()+",\n"+c.to_str()+",\n";
    //Sleep(500);
    //wtf+=a.to_str()+",\n"+b.to_str()+",\n"+c.to_str()+",\n";
    if(msglog.empty())msglog.reserve(1000*32);
    for(int g_iter=0;;g_iter++)
    {
      for(int i=0;i<1000;i++)
      {
        MSG msg;
        if(!PeekMessageA(&msg,0,0,0,PM_REMOVE))break;
        qap_add_back(msglog).load(msg,i);
        qap_add_back(msg_buff)=msg;
      }
      //if(IsKeyDown('D')){
      //  string s=join(get_msgarr(),"\n");
      //  int gg=1;
      //  Close();
      //}
      int i=0;
      for(auto&ex:msg_buff){
        TranslateMessage(&ex);
        DispatchMessageA(&ex);
        i++;
      }
      if(msg_buff.empty())break;
      msg_buff.clear();
    }
  }
  void update_Keyboard()
  {
    //if(sys_kb_cur!=Keyboard){
    //  QapDebugMsg("oh, look like somewhere Keyboard is modified, but now it will be rewrite with new state and all changes will be lost.");
    //}
    //sys_kb_cur=sys_kb_new;
    //Keyboard=sys_kb_cur;
  }
  void Update()
  {
    HWND&hWnd=Form.WinPair.hWnd;
    //zDelta=0;
    //Keyboard.Sync();
    //if(GetForegroundWindow()==hWnd)if(GetActiveWindow()==hWnd)mpos=unsafe_GetMousePos();
    for(;;)
    {
      MSG msg;
      if(!PeekMessageA(&msg,NULL,0,0,PM_REMOVE))break;
      TranslateMessage(&msg);
      {
        DispatchMessageA(&msg);
      }
    }
    //update_Keyboard();
  }
  //bool close_flag=false;
  void Close()
  {
    NeedClose=true;
    /*if(!close_flag){
      close_flag=true;
      SendMessage(Form.WinPair.hWnd,WM_USER,0,0);
    }*/
    return;
    //vector<SYSTEMTIME> prepare;
    //for(auto&ex:msglog)qap_add_back(prepare)=filetime_to_localtime(ex.ft);
    //auto q=msglog.size();
    //vector<string> outbuff;outbuff.resize(q*2*1000);int id=1000000000;
    //for(auto&ex:outbuff)ex=std::to_string(id++);
    //id=0;
    //auto t1=now();
    //for(int i=0;i<1000;i++){
    //  for(auto&ex:prepare)outbuff[id++]=std::move(systime_to_str_v1(ex));
    //}
    //auto v1ms=dmsc(now()-t1);
    //auto t2=now();
    //for(int i=0;i<1000;i++){
    //  for(auto&ex:prepare)outbuff[id++]=std::move(systime_to_str_v2(ex));
    //}
    //auto v2ms=dmsc(now()-t2);bool fail=false;int gid=0;
    //if(bool check_it=true){
    //  for(auto&ex:prepare){if(systime_to_str_v1(ex)!=systime_to_str_v2(ex)){
    //    fail=true;QapNoWay();break;
    //  }gid++;}
    //}
    vector<t_tsc> buff;buff.resize(100);
    for(auto&ex:buff){
      ex.main();
    }
    string head;
    for(auto&ex:buff)head+=ex.toStr()+"\n";
    string s=head+join(get_msgarr(),"\n");
    //s+="\n  v1ms="+std::to_string(v1ms/q)+"\n  v2ms="+std::to_string(v2ms/q)+(fail?"\n FAIL at :"+std::to_string(gid):string(""));
    void file_put_contents(const string&fn,const string&data);
    file_put_contents("msglog7.txt",s);
  }
  void ScanWinPlacement()
  {
    WINDOWPLACEMENT PL;
    GetWindowPlacement(Form.WinPair.hWnd,&PL);
    Quad.SetWinRect(PL.rcNormalPosition);
    QapAssert(Quad.x>-1000);
  }
  static bool Equal(RECT&a,RECT&b)
  {
    if(a.left!=b.left)return false;
    if(a.top!=b.top)return false;
    if(a.right!=b.right)return false;
    if(a.bottom!=b.bottom)return false;
    return true;
  }
  void new_kb_state(){
    kb_log.push_back((QapKeyboard::t_raw&)Keyboard);
    Keyboard.Sync();
  }
  static void KeyboardUpdate(QapKeyboard&Keyboard,const HWND hWnd,const UINT msg,const WPARAM wParam,const LPARAM lParam,TD3DGameBox&box)
  {
    bool any_key_up=(msg==WM_KEYUP)||(msg==WM_SYSKEYUP);
    bool any_key_down=(msg==WM_KEYDOWN)||(msg==WM_SYSKEYDOWN);
    if(msg==WM_ACTIVATE){
      Keyboard=std::move(QapKeyboard());
      box.new_kb_state();
    }
    if(any_key_up||any_key_down)
    {
      bool value=any_key_down;
      auto&KB=Keyboard;
      auto&Down=Keyboard.Down;
      auto KeyUpdate=[&KB,&Down](int key,const bool value)->void
      {
        if(Down[key]==value)return;
        if(value!=IsKeyDown(key))return;
        KB.KeyUpdate(key,value);
      };
      struct TSysKey
      {
        int Key,LKey,RKey;
      } key_array[]=
      {
        {VK_SHIFT,VK_LSHIFT,VK_RSHIFT},
        {VK_CONTROL,VK_LCONTROL,VK_RCONTROL},
        {VK_MENU,VK_LMENU,VK_RMENU}
      };
      for (int i=0;i<lenof(key_array);i++)
      {
        auto&ex=key_array[i];
        if(wParam==ex.Key)
        {
          KeyUpdate(ex.LKey,value);
          KeyUpdate(ex.RKey,value);
        }
      }
    }
    if((msg==WM_KEYUP)&&(wParam==VK_SNAPSHOT))
    {
      if(wParam==VK_SNAPSHOT)
      {
        Keyboard.KeyUpdate(VK_SNAPSHOT,true);
      };
      if(wParam==VK_SNAPSHOT)
      {
        Keyboard.KeyUpdate(VK_SNAPSHOT,false);
      };
    }
    if(any_key_up)
    {
      Keyboard.KeyUpdate(wParam,false);
    }
    if(any_key_down)
    {
      Keyboard.KeyUpdate(wParam,true);
    }
    bool upd_mpos=false;
    #define UPD_MPOS()upd_mpos=true;
    if(msg==WM_LBUTTONUP)
    {
      Keyboard.KeyUpdate(mbLeft,false);UPD_MPOS();
    }
    if(msg==WM_RBUTTONUP)
    {
      Keyboard.KeyUpdate(mbRight,false);UPD_MPOS();
    }
    if(msg==WM_MBUTTONUP)
    {
      Keyboard.KeyUpdate(mbMiddle,false);UPD_MPOS();
    }
    if(msg==WM_LBUTTONDOWN)
    {
      Keyboard.KeyUpdate(mbLeft,true);UPD_MPOS();
    }
    if(msg==WM_RBUTTONDOWN)
    {
      Keyboard.KeyUpdate(mbRight,true);UPD_MPOS();
    }
    if(msg==WM_MBUTTONDOWN)
    {
      Keyboard.KeyUpdate(mbMiddle,true);UPD_MPOS();
    }
    if((msg==WM_CHAR)||(msg==WM_SYSCHAR))
    {
      Keyboard.CharUpdate(wParam);
    }
    if(Keyboard.News||Keyboard.upd_called){
      Keyboard.event_type='k';
      if(upd_mpos){
        Keyboard.event_type='m';
        Keyboard.mpos=box.lParam2mpos(lParam);
      }
      box.new_kb_state();
    }
  }
  vector<QapKeyboard::t_raw> kb_log;
  LRESULT WndProc(const HWND hWnd,const UINT msg,const WPARAM wParam,const LPARAM lParam)
  {
    KeyboardUpdate(Keyboard,hWnd,msg,wParam,lParam,*this);
    if(gpMouseVM){
      if(msg==WM_INPUT){ gpMouseVM->OnInput(wParam,lParam); return 0; }
      if(msg==WM_ACTIVATE){ gpMouseVM->OnActivate(); }
      if(msg==WM_MOUSEWHEEL){ gpMouseVM->OnMouseWheel(wParam); }
    }
    if(msg==WM_MOUSEWHEEL)
    {
      Keyboard.event_type='Z';
      Keyboard.zDelta=GET_WHEEL_DELTA_WPARAM(wParam);
      new_kb_state();
    };
    if(msg==WM_MOUSEMOVE)
    {
      Keyboard.upd_called=false;
      Keyboard.event_type='M';
      Keyboard.mpos=lParam2mpos(lParam);
      new_kb_state();
    }
    if(msg==WM_CHAR)
    {
      auto kbl=GetKeyboardLayout(0);
      auto ENGLISH = 0x409;
      auto RUSSIAN = 0x419;
      char c=wParam;
      int gg=1;
    }
    if(msg==WM_CLOSE)
    {
      Close();
      if(Runned)return 0;
    }
    if(msg==WM_SHOWWINDOW)
    {
      Visible=wParam;
    }
    if(msg==WM_ERASEBKGND)
    {
      DoPaint();
    }
    return DefWindowProcA(hWnd,msg,wParam,lParam);
  }
  void DoPaint()
  {
    HWND hWnd=Form.WinPair.hWnd;
    HDC DC=GetDC(hWnd);
    RECT Rect;
    GetClientRect(Form.WinPair.hWnd,&Rect);
    FillRect(DC,&Rect,(HBRUSH)(COLOR_BTNFACE));
    ReleaseDC(hWnd,DC);
  }
  vec2i GetClientSize()
  {
    RECT Rect;
    GetClientRect(Form.WinPair.hWnd,&Rect);
    return vec2i(Rect.right-Rect.left,Rect.bottom-Rect.top);
  }
  vec2i GetMousePos()
  {
    return mpos;
  }
  vec2i unsafe_GetMousePos()
  {
    POINT P;
    GetCursorPos(&P);
    return decode_mpos(P);
  }
  vec2i decode_mpos(POINT P){
    auto hWnd=Form.WinPair.hWnd;
    ScreenToClient(hWnd,&P);
    vec2i p(P.x,-P.y);
    vec2i z=GetClientSize();
    return p-vec2i(z.x/2,-z.y/2);
  }
  vec2i lParam2mpos(LPARAM lParam){
    return decode_mpos(POINT{short(lParam&0xffff),short(lParam>>16)});
  }
};
//---

struct QapFontInfo{
  typedef vec2i vec2i_256[256];
  vec2i_256 Coords;
  int TexSize;
  vec2i&operator[](int index){return Coords[index];}
  const vec2i&operator[](int index)const{return Coords[index];}
};

struct QapFont{
  QapTexMem Mem;
  QapFontInfo Info;
};

struct QapBitmapInfo{
  BITMAPINFO BI;
  BITMAPINFOHEADER&BH;
  QapBitmapInfo(int W,int H):BH(BI.bmiHeader){
    ZeroMemory(&BI,sizeof(BI));
    BH.biSize=sizeof(BI.bmiHeader);
    BH.biWidth=W;BH.biHeight=H;
    BH.biPlanes=1;BH.biBitCount=32;
    BH.biSizeImage=W*H*4;
  }
};

static void CreateFontMem(HWND hWnd,QapTexMem&Out,QapFontInfo&Info,const string&Name,int Size,bool Bold,int TexSize,bool fixed_pitch)
{
  Out.Free();
  Out.Init(TexSize,TexSize);Info.TexSize=TexSize;
  QapColor*pix=Out.get();
  {
    HDC DC=GetDC(hWnd);
    int W=Bold?FW_BOLD:FW_NORMAL;
    int H=-MulDiv(Size,GetDeviceCaps(DC,LOGPIXELSY),72);
    {
      HFONT FNT=CreateFontA(H,0,0,0,W,0,0,0,RUSSIAN_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,NONANTIALIASED_QUALITY,fixed_pitch?FIXED_PITCH:DEFAULT_PITCH,Name.c_str());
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
          for(int i=0;i<TexSize*TexSize;i++){auto&c=pix[i];c=QapColor(c.r,255,255,255);}
          for(int i=0;i<256;i++){SIZE cs;GetTextExtentPoint32A(MDC,(LPCSTR)&i,1,&cs);Info.Coords[i]=vec2i(cs.cx,cs.cy);}
          DeleteObject(BMP);
        }
        DeleteDC(MDC);
      }
      DeleteObject(FNT); 
    }
    ReleaseDC(hWnd,DC);
  }
  //Out.InvertY();
  {
    t_inv_y p{pix,TexSize,TexSize};
    const int cell=TexSize/16;
    for(int y=0;y<cell;y++)for(int x=0;x<cell;x++)p[y*TexSize+x]=0xffffffff;
    for(int y=0;y<16;y++)for(int x=0;x<16;x++){
      auto ch=x+(15-y)*16;
      if(ch==' '||160==ch)continue;
      for(int j=0;j<cell;j++)for(int i=0;i<cell;i++){
        auto&c=pix[x*cell+i+(y*cell+j)*TexSize];
        if(c.a)goto end;
      }
      {
        QapColor c=ch=='\t'?0xff00ff00:0xffff0000;
        for(int j=0;j<cell;j++)for(int i=0;i<cell;i++){
          pix[x*cell+i+(y*cell+j)*TexSize]=c;
        }
      }
      end:;
    }
  }
}
class QapClock
{
public:
  int64 freq,beg,tmp;
  bool run;
public:
  QapClock(){QueryPerformanceFrequency((LARGE_INTEGER*)&freq);run=false;tmp=0;Start();}
  void Start(){QueryPerformanceCounter((LARGE_INTEGER*)&beg);run=true;}
  void Stop(){QueryPerformanceCounter((LARGE_INTEGER*)&tmp);run=false;tmp-=beg;}
  double Time(){if(run)QueryPerformanceCounter((LARGE_INTEGER*)&tmp);return run?double(tmp-beg)/double(freq):double(tmp)/double(freq);}
  double MS()
  {
    double d1000=1000.0;
    if(run)QueryPerformanceCounter((LARGE_INTEGER*)&tmp);
    if(run)return (double(tmp-beg)*d1000)/double(freq);
    if(!run)return (double(tmp)*d1000)/double(freq);
    return 0;
  }
};
class TD3DGameBoxBuilder;
class TD3DGameBoxBuilder
{
public:
public:
  typedef TD3DGameBoxBuilder SelfClass;
public:
  TD3DGameBox win;
  QapD3D9 D9;
  QapD3DDev9 D9Dev;
  QapDev qDev;
  int SleepMs;
  QapColor DevClear2DColor=0xffc8c8c8;
public:
  void DoReset()
  {
    {
    }
    detail::FieldTryDoReset(this->win);
    detail::FieldTryDoReset(this->D9);
    detail::FieldTryDoReset(this->D9Dev);
    detail::FieldTryDoReset(this->qDev);
    (this->SleepMs)=(16);
  }
public:
  TD3DGameBoxBuilder(const TD3DGameBoxBuilder&)
  {
    QapDebugMsg("TD3DGameBoxBuilder"" is noncopyable");
    DoReset();
  };
  TD3DGameBoxBuilder()
  {
    DoReset();
  };
public:
  TD3DGameBoxBuilder(TD3DGameBoxBuilder&&_Right)
  {
    operator=(std::move(_Right));
  }
  void operator=(TD3DGameBoxBuilder&&_Right)
  {
    QapNoWay();
    /*if(&_Right==this)return;
    {
    }
    this->win=std::move(_Right.win);
    this->D9=std::move(_Right.D9);
    this->D9Dev=std::move(_Right.D9Dev);
    this->qDev=std::move(_Right.qDev);
    this->SleepMs=std::move(_Right.SleepMs);*/
  }
public:
public:
  void DoNice()
  {
    auto&builder=*this;
    string  ts=__TIME__; ts+=" "; ts+=__DATE__;
    builder.init("QapShell(2026.12.27 14:30:00.351) build at "+ts);
    builder.win.Init();
    builder.win.WindowMode();
    builder.init_d3d();
    if(gpMouseVM)gpMouseVM->MountToWindow(builder.win.Form.WinPair.hWnd);
    if(gpMouseVM)gpMouseVM->Setup();
    UpdateWindow(builder.win.Form.WinPair.hWnd);
    builder.loop();
    if(gpMouseVM)gpMouseVM->Shutdown();
  }
public:
  void SceneUpdate()
  {
    SceneUpdateEx();
    SceneRenderEx();
  }
public:
  void SceneUpdateEx()
  {
    SceneDoMove();
  }
  void SceneRenderEx()
  {
    auto&Dev=D9Dev;
    vec2i ClientSize=win.GetClientSize();
    if(!Dev.BeginScene())return;
    {
      D3DVIEWPORT9 ViewPort={0,0,(DWORD)ClientSize.x,(DWORD)ClientSize.y,-1.f,+1.f};
      Dev.pDev->SetViewport(&ViewPort);
      Dev.Set2D(vec2i(0,0),1.0,0,&ClientSize);
      Dev.Clear2D(DevClear2DColor);
      qDev.NextFrame();
      SceneDoDraw();
    }
    if(!Dev.EndScene())return;
    RECT Rect={0,0,ClientSize.x,ClientSize.y};
    Dev.Present(&Rect,&Rect);
  }
public:
  virtual void DoMove() {};
  virtual void DoDraw() {};
public:
  void SceneDoMove()
  {
    auto&Dev=D9Dev;
    if(!qDev.DynRes.pDev)
    {
      qDev.MountDev(Dev);
      qDev.Init(1024*1024*16,1024*1024*16*3);
    }
    DoMove();
  }
  void SceneDoDraw()
  {
    DoDraw();
  }
public:
  virtual void init_fonts(){}
  virtual void free_fonts(){}
  void init_d3d()
  {
    HWND hwnd=win.Form.WinPair.hWnd;
    D9.Init();
    D9Dev.PresParams.SetToDef(hwnd,true);
    D9Dev.Init(hwnd,D9);
  }
  void init(const string&caption)
  {
    win.Caption=caption;
    win.Init();
    win.Visible=false;
    win.WindowMode();
    init_d3d();
    win.Visible=true;
    win.WindowMode();
    UpdateWindow(win.Form.WinPair.hWnd);
  }
  void at_iter_begin(){
    HWND&hWnd=win.Form.WinPair.hWnd;
    win.zDelta=0;
    win.Keyboard.Sync();
    if(GetForegroundWindow()==hWnd){
      win.mpos=win.unsafe_GetMousePos();
    }
  }
  std::atomic<bool> finished=false;
  static void app_mainloop(TD3DGameBoxBuilder*pbox){
    auto&box=*pbox;auto&win=box.win;auto&finished=box.finished;
    for(;!finished;){
      box.SceneUpdate();
      box.at_iter_begin();
      //Sleep(15);
    }
    win.Runned=false;
    finished=true;
  }
  void loop()
  {
    for (int i=0;win.Runned;i++)
    {
      win.Update();
      SceneUpdate();
      //Sleep(SleepMs);
      if(win.NeedClose)win.Runned=false;
    }
    free_fonts();
  }
  void loop_th()
  {
    std::thread th(app_mainloop,this);
    auto&NeedClose=(std::atomic<bool>&)win.NeedClose;
    for(;!finished&&!NeedClose;)
    {
      MSG msg;msg.pt={0,0};
      auto bRet=GetMessageA(&msg,0,0,0);
      if(!bRet)break;
      if(bRet==-1){
        QapDebugMsg("handle the error and possibly exit");
        break;
      }
      qap_add_back(win.msglog).load(msg,0);
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    }
    finished=true;
    th.join();
    //for(int i=0;win.Runned;i++)
    //{
    //  win.Update();
    //  if(win.NeedClose)win.Runned=false;
    //}
  }
public:
  typedef QapDev::t_geom t_geom;
public:
  struct t_simbol{
    struct t_quad{
      vec2i p;
      vec2i s;
      void set(int x,int y,int w,int h){p.x=x;p.y=y;s.x=w;s.y=h;}
    };
    vector<t_quad> arr;
  };
  struct qap_text{
    struct t_simbol{
      struct t_quad{
        vec2i p;
        vec2i s;
        void set(int x,int y,int w,int h){p.x=x;p.y=y;s.x=w;s.y=h;}
      };
      t_geom geom;
      real ps;
      vector<t_quad> arr;
      void make_geom(real ps)
      {
        this->ps=ps;
        for(int j=0;j<arr.size();j++)
        {
          auto&ex=arr[j];
          auto p=vec2d(ex.p.x,-ex.p.y)*ps+(vec2d(ex.s)-vec2d(1,1))*ps*0.5;
          auto sx=ps*ex.s.x;
          auto sy=ps*ex.s.y;
          geom.add(QapDev::GenGeomQuad(p,sx,sy));
        }
      }
    };
    struct t_mem{
      QapTexMem out;
      QapFontInfo info;
      vector<t_simbol> arr;
      vector<unsigned char> x_chars;
      //int def_text_size;
      real ms;
      t_mem():ms(0){}
      void prepare(HWND hwnd){if(arr.empty())init(hwnd);}
      void init(HWND hwnd)
      {
        QapAssert(arr.empty());
        if(!out.W)CreateFontMem(hwnd,out,info,"Consolas",16,false,512,true);
        arr.resize(256);
        for(int i=0;i<256;i++)
        {
          unsigned char c=i;
          auto&cinfo=arr[c];
          cinfo.ps=-1;
          auto size=info.Coords[c];
          auto p=vec2i(c%16,c/16);
          int n=out.W/16;
          t_inv_y s{out.Arr.get(),out.W,out.H};
          //auto s=out.Arr.get();
          auto buffx=cinfo.arr;
          auto buffy=cinfo.arr;
          //if(use_x)
          {
            for(int y=0;y<n;y++)for(int x=0;x<size.x;x++)
            {
              auto addr=p.x*n+x+(p.y*n+y)*out.W;
              auto&ex=s[addr];
              if(!ex.a)continue;
              int sx=1;
              for(int cx=x+1;cx<size.x;cx++){
                if(!s[addr-x+cx].a)break;
                sx++;
              }
              qap_add_back(buffx).set(x,y,sx,1);
              if(sx>1)x+=sx-1;
            }
          }
          //if(!use_x)
          {
            for(int x=0;x<size.x;x++)for(int y=0;y<n;y++)
            {
              auto addr=p.x*n+x+(p.y*n+y)*out.W;
              auto&ex=s[addr];
              if(!ex.a)continue;
              int sy=1;
              for(int cy=y+1;cy<n;cy++){
                auto naddr=p.x*n+x+(p.y*n+cy)*out.W;
                if(!s[naddr].a)break;
                sy++;
              }
              qap_add_back(buffy).set(x,y-1,1,-sy);
              if(sy>1){
                y+=sy-1;
              }
            }
          }
          bool best_x=buffx.size()<buffy.size();
          if(best_x){
            qap_add_back(x_chars)=c;
          }
          cinfo.arr=best_x?buffx:buffy;
        }
      }
    };
    static t_mem&get_mem(HWND hwnd){static t_mem mem;mem.prepare(hwnd);return mem;}
    static vec2i get_size(QapDev&qDev,const string&text,int cell_size=32)
    {
      auto&mem=get_mem(qDev.DynRes.pDev->PresParams.pp.hDeviceWindow);
      QapFontInfo&info=mem.info;
      vector<t_simbol>&arr=mem.arr;
      auto ps=cell_size*0.125*0.5;
      auto offset=vec2i_zero;
      for(int i=0;i<text.size();i++)
      {
        unsigned char c=text[i];
        auto size=info.Coords[c];
        offset.x+=size.x*ps;
      }
      return vec2i(offset.x,info.Coords[' '].y);
    }
    static void draw(QapDev&qDev,int px,int py,const std::string_view&text,int cell_size=32){draw(qDev,vec2i(px,py),text,cell_size);}
    static void draw(QapDev&qDev,const vec2d&pos,const std::string_view&text,int cell_size=32){draw(qDev,vec2i(pos.x,pos.y),text,cell_size);}
    static vec2i draw(QapDev&qDev,const vec2i&pos,const std::string_view&text,int cell_size=32)
    {
      return draw_v2(qDev,pos,text,cell_size,[](const std::string_view&text,size_t&i,uchar c,vec2i&offset){return true;});
    }
    template<class FUNC>
    static vec2i draw_v2(QapDev&qDev,const vec2i&pos,const std::string_view&text,int cell_size,FUNC&&func)
    {
      auto&mem=get_mem(qDev.DynRes.pDev->PresParams.pp.hDeviceWindow);
      QapFontInfo&info=mem.info;
      vector<t_simbol>&arr=mem.arr;
      auto ps=cell_size*0.125*0.5;
      auto offset=pos;
      for(size_t i=0;i<text.size();i++)
      {
        unsigned char c=text[i];
        if(!func(text,i,c,offset))continue;
        auto size=info.Coords[c];
        auto&ex=arr[c];
        if(ex.ps<0)ex.make_geom(ps);
        if(ex.ps==ps)
        {
          qDev.DrawGeomWithOffset0(ex.geom,offset);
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
            qDev.DrawQuad0(offset+p,sx,sy);
          }
        }
        offset.x+=size.x*ps;
      }
      return offset;
    }
  };
public:
  vec2d get_dir_from_keyboard_wasd_and_arrows()
  {
    auto&kb=win.Keyboard;
    vec2d dp=vec2d_zero;
    auto dir_x=vec2d(1,0);
    auto dir_y=vec2d(0,1);
    #define F(dir,key_a,key_b)if(kb.Down[key_a]||kb.Down[key_b]){dp+=dir;}
    F(-dir_x,VK_LEFT,'A');
    F(+dir_x,VK_RIGHT,'D');
    F(+dir_y,VK_UP,'W');
    F(-dir_y,VK_DOWN,'S');
    #undef F
    return dp;
  }
};
template<class TYPE>
void QapPopFront(vector<TYPE>&arr)
{
  int last=0;
  for(int i=1;i<arr.size();i++)
  {
    auto&ex=arr[i];
    if(last!=i)
    {
      auto&ax=arr[last];
      ax=std::move(ex);
    }
    last++;
  }
  if(last==arr.size())return;
  arr.resize(last);
}
template<class TYPE,class FUNC>
static vector<int> qap_find(vector<TYPE>&arr,FUNC&func){
  vector<int> out;
  for(int i=0;i<arr.size();i++){auto&ex=arr[i];if(func(ex))out.push_back(i);}
  return out;
}
template<class TYPE>
static vector<int> qap_find_val(const vector<TYPE>&arr,const TYPE&val){
  vector<int> out;
  for(int i=0;i<arr.size();i++){if(val==arr[i])out.push_back(i);}
  return out;
}
static vector<int> qap_find_str(const vector<string>&arr,const string&value){
  vector<int> out;
  for(int i=0;i<arr.size();i++){auto&ex=arr[i];if(ex==value)out.push_back(i);}
  return out;
}
static bool qap_add_unique_str(vector<string>&arr,const string&value){
  auto a=qap_find_str(arr,value);
  QapAssert(a.size()<=1);
  if(!a.empty())return false;
  arr.push_back(value);
  return true;
}
inline string FToS(const real&val){char c[64];if(abs(val)>1e9){_snprintf_s(c,32,32,"%e",val);}else{sprintf_s(c,"%.2f",val);}return string(c);}
inline string CToS(const char&val){string tmp="";tmp.push_back(val);return tmp;};
inline string UpperStr(const string&s){string str=s;for(int i=0;i<int(str.size());i++)str[i]=toupper(str[i]);return std::move(str);}
inline string LowerStr(const string&s){string str=s;for(int i=0;i<str.size();i++)str[i]=tolower(str[i]);return std::move(str);}
template<class TYPE,class FUNC>
void QapCleanIf(vector<TYPE>&Arr,FUNC&&Pred)
{
  int last=0;
  for(int i=0;i<Arr.size();i++)
  {
    auto&ex=Arr[i];
    if(Pred(ex))continue;
    if(last!=i)
    {
      auto&ax=Arr[last];
      ax=std::move(ex);
    }
    last++;
  }
  if(last==Arr.size())return;
  Arr.resize(last);
}
template<class TYPE>static void qap_drop_by_id(vector<TYPE>&arr,int id){
  auto*ptr=qap_check_id(arr,id)?&arr[id]:nullptr;QapCleanIf(arr,[ptr](TYPE&ex){return &ex==ptr;});
}
template<class TYPE>
void qap_clean_if_deaded(vector<TYPE>&arr)
{
  int last=0;
  for(int i=0;i<arr.size();i++)
  {
    auto&ex=arr[i];
    if(ex.deaded)continue;
    if(last!=i)
    {
      auto&ax=arr[last];
      ax=std::move(ex);
    }
    last++;
  }
  if(last==arr.size())return;
  arr.resize(last);
}
//-------------------------------------------//
inline string file_get_contents(const string&fn){CrutchIO IO;IO.LoadFile(fn);return IO.mem;}
inline void file_put_contents(const string&fn,const string&data){CrutchIO IO;IO.mem=data;IO.SaveFile(fn);}
inline bool file_put_contents_v2(const string&fn,const string&data){
  if(file_get_contents(fn)==data)return true;
  file_put_contents(fn,data);
  return true;
}

//-------------------------------------------//
#undef SAY
//-------------------------------------------//
static string conv_tm_to_str(const std::tm&t)
{
  auto*ptm=&t;
  char buff[128];
  sprintf(&buff[0],"%04u.%02u.%02u %02u:%02u:%02u\0",
    1900+ptm->tm_year,
    ptm->tm_mon+1,
    ptm->tm_mday,
    ptm->tm_hour,ptm->tm_min,ptm->tm_sec
  );
  return buff;
}
static string cur_date_str()
{
  time_t rawtime;
  time(&rawtime);
  auto tm=*gmtime(&rawtime);
  return conv_tm_to_str(tm);
}
std::tm conv_systime_to_tm(const SYSTEMTIME&st)
{
	std::tm tm;
	tm.tm_sec=st.wSecond;
	tm.tm_min=st.wMinute;
	tm.tm_hour=st.wHour;
	tm.tm_mday=st.wDay;
	tm.tm_mon=st.wMonth-1;
	tm.tm_year=st.wYear-1900;
	tm.tm_isdst=-1;
	return tm;
}
SYSTEMTIME conv_filetime_to_systime(const FILETIME&ft)
{
  SYSTEMTIME st;
  QapAssert(FileTimeToSystemTime(&ft,&st));
  return st;
}
string conv_filetime_to_str(const FILETIME&ft)
{
  return conv_tm_to_str(conv_systime_to_tm(conv_filetime_to_systime(ft)));
}
string get_file_last_write_time(const string&fn)
{
  auto hFile=CreateFile(fn.c_str(),GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
  if(hFile==INVALID_HANDLE_VALUE){QapNoWay();return "XXXX.XX.XX XX:XX:XX";}
  FILETIME CreationTime;
  FILETIME LastAccessTime;
  FILETIME LastWriteTime;
  bool ok=GetFileTime(hFile,&CreationTime,&LastAccessTime,&LastWriteTime);
  if(!ok){QapNoWay();return "XXXX.XX.XX XX:XX:XX";}
  CloseHandle(hFile);
  return conv_filetime_to_str(LastWriteTime);
}
void DrawLine(QapDev&qDev,const vec2d&a,const vec2d&b,real line_size)
{
  qDev.DrawQuad((b+a)*0.5,(b-a).Mag(),line_size,(b-a).GetAng());
}
template<class TYPE>TYPE sqr(TYPE x){return x*x;}

class TQapGame:public TD3DGameBoxBuilder{public:QapKeyboard&kb;vec2i&mpos;TQapGame():kb(win.Keyboard),mpos(win.mpos){DoReset();}};

struct t_offcentric_scope{
  QapDev&qDev;
  const vec2d&unit_pos;
  const vec2d&unit_dir;
  const real scale;
  t_offcentric_scope(QapDev&qDev,const vec2d&unit_pos,const vec2d&unit_dir,real scale,bool unit_offcentric):
    qDev(qDev),unit_pos(unit_pos),unit_dir(unit_dir),scale(scale)
  {
    qDev.xf=make_xf(qDev.viewport,unit_pos,unit_dir,scale,unit_offcentric);
    QapAssert(!qDev.use_xf);
    qDev.use_xf=true;
  }
  static real get_koef(){return 0.25;}
  static transform2f make_xf(const t_quad&viewport,const vec2d&unit_pos,const vec2d&unit_dir,real scale,bool unit_offcentric)
  {
    static const real offcentric_koef=get_koef();
    vec2d offcentric=vec2d(0,viewport.size.y*offcentric_koef);
    auto base_offset=unit_pos;//+qDev.viewport.pos;
    transform2f xf;
    xf.r.set(unit_dir.GetAng());
    xf.r.mul(scale);
    xf.p.set_zero();
    xf.p=(xf*-base_offset)+vec2f(-(unit_offcentric?offcentric:vec2d_zero));
    return xf;
  }
  static vec2d screen_to_world(const t_quad&viewport,const vec2d&s2wpos,const vec2d&cam_pos,const vec2d&cam_dir,real scale,bool offcentric)
  {
    auto off_offset=offcentric?vec2d(0,viewport.size.y*t_offcentric_scope::get_koef()):vec2d(0,0);
    return cam_pos+(s2wpos+off_offset).Rot(cam_dir)*(1.0/scale);
  };
 ~t_offcentric_scope()
  {
    qDev.use_xf=false;
    qDev.xf.set_ident();
  }
};

template<class MONSTER,class UNIT>
static const UNIT*get_near_unit(const MONSTER&a,const vector<UNIT>&arr)
{
  auto p=a.pos;int id=-1;real d=-1;
  for(int i=0;i<arr.size();i++){
    auto&ex=arr[i];
    if(ex.deaded)continue;
    auto m=(ex.pos-p).SqrMag();
    if(id>=0&&m>=d)continue;
    d=m;id=i;
  }
  return id<0?nullptr:&arr[id];
}
inline int SToI(const string&S){int i;sscanf_s(S.c_str(),"%i",&i);return i;};
inline string IToH(const int&val){char d[255]; sprintf_s(d,sizeof(d),"0x%08X",val); return string(d);}
inline string IToH(const int&val,int n){char d[255]; n=n<0?8:n>8?8:n; string c=IToS(n); sprintf_s(d,sizeof(d),("0x%0"+c+"X").c_str(),val); return string(d);}
inline string IToH_raw(const int&val){char d[255]; sprintf_s(d,sizeof(d),"%08X",val); return string(d);}
inline string CToH_raw(const unsigned char&val){char d[3]; sprintf_s(d,sizeof(d),"%02X",val); return string(d);}
inline int HToI_raw(const string&str){int val;sscanf_s(str.c_str(),"%08X",&val); return val;}
static inline bool IsLegalChar(const uchar&c)
{
  #define F(A,B)bool(uchar(A)<=c&&uchar(B)>=c)
  return F('a','z')||F('A','Z')||F('0','9');
  #undef F
}
inline string StrReplace(const string&input,const string&sub,const string&now)
{
  return join(split(input,sub),now);
}
static string gen_dip(char from,char to){
  auto f=(uchar)from;
  auto t=(uchar)to;
  QapAssert(f<t);
  string out;
  out.reserve(t-f);
  bool flag=f!=t;
  for(auto c=f;flag;c++){
    flag=flag&&(c!=t);
    out.push_back((char)c);
  }
  return out;
}
static string gen_dips(const string&rule){
  QapAssert(!(rule.size()%2));
  string out;
  for(int i=0;i<rule.size();i+=2){
    out+=gen_dip(rule[i+0],rule[i+1]);
  }
  return out;
}
template<size_t size>
static string gen_dips(const char(&rule)[size]){
  string s;
  s.resize(size-1);int i=-1;
  for(auto&ex:rule){s[++i]=ex;}
  return gen_dips(s);
}
static string dip_inv(const string&dip){
  string out;
  char min=std::numeric_limits<char>::min();
  char max=std::numeric_limits<char>::max();
  bool flag=min!=max;
  for(auto c=min;flag;c++){
    flag=flag&&(c!=max);
    auto e=dip.find(CToS(c));
    if(e!=std::string::npos)continue;
    out.push_back(c);
  }
  return out;
}
template<size_t size>
static string dip_inv(const char(&rule)[size]){
  string s;
  s.resize(size-1);int i=-1;
  for(auto&ex:rule){s[++i]=ex;}
  return dip_inv(s);
}
template<class TYPE>void reverse(vector<TYPE>&loop){auto c=loop.size();for(int i=0;i<c/2;i++)std::swap(loop[c-1-i],loop[i]);}

static bool rewind(vector<vec2d>&arr,int point_id){
  if(!qap_check_id(arr,point_id))return false;
  vector<vec2d> out;for(int i=0;i<arr.size();i++)qap_add_back(out)=arr[(i+point_id)%arr.size()];arr=out;
  return true;
}

template<class TYPE>bool qap_includes(const vector<TYPE>&arr,const TYPE&value){for(int i=0;i<arr.size();i++){if(arr[i]==value)return true;}return false;}
//template<class TYPE>size_t qap_includes_v3(const vector<TYPE>&arr,const TYPE&value){for(size_t i=0;i<arr.size();i++){if(arr[i]==value)return i;}return size_t(-1);}
template<class TYPE>int64 qap_includes_v4(const vector<TYPE>&arr,const TYPE&value){for(size_t i=0;i<arr.size();i++){if(arr[i]==value)return int64(i);}return -1;}
struct t_qap_include_rv{bool ok=false;size_t id=-1;};
template<class TYPE>t_qap_include_rv qap_includes_v5(const vector<TYPE>&arr,const TYPE&value){for(size_t i=0;i<arr.size();i++){if(arr[i]==value)return {true,i};}return {false,size_t(-1)};}

template<class AAA,class V>bool includes(AAA&&arr,V&&v){for(auto&ex:arr)if(ex==v)return true;return false;};
bool str_includes(const string&arr,char v){for(auto&ex:arr)if(ex==v)return true;return false;};
bool str_includes(const std::string_view&arr,char v){for(auto&ex:arr)if(ex==v)return true;return false;};
bool str_includes(const std::string_view&arr,const std::string_view&sv){return arr.find(sv)!=string::npos;};
bool str_includes(const std::string&arr,const std::string_view&sv){return arr.find(sv)!=string::npos;};
bool str_includes(const std::string&arr,const std::string&s){return arr.find(s)!=string::npos;};
template<int N>bool str_includes2(const std::string&arr,const char(&sv)[N]){return arr.find(sv)!=string::npos;};
bool str_includes(std::string&arr,const std::string_view&sv){return arr.find(sv)!=string::npos;};
bool str_includes(std::string&arr,const std::string&s){return arr.find(s)!=string::npos;};

template<class TYPE>
void operator+=(vector<TYPE>&arr,vector<TYPE>&&ref)
{
  arr.reserve(arr.size()+ref.size());
  for(int i=0;i<ref.size();i++)
  {
    arr.push_back(std::move(ref[i]));
  }
  ref.clear();
}

typedef double real;
typedef long long int int64;
typedef unsigned long long uint64;
typedef unsigned int uint;
typedef unsigned char uchar;

class CharMask{
public:
  array<bool,256> mask;
  CharMask(CharMask&&ref){for(uint i=0;i<sizeof(mask);i++)mask[i]=ref.mask[i];}
  CharMask(){for(uint i=0;i<sizeof(mask);i++)mask[i]=false;}
public:
  static CharMask fromStr(const string&str,bool weak=false)
  {
    CharMask tmp;
    tmp.prepare(str,weak);
    return std::move(tmp);
  }
public:
  template<size_t COUNT>
  explicit CharMask(const char(&allowed)[COUNT]){
    string str;
    str.resize(COUNT-1);
    for(int i=0;i<str.size();i++)str[i]=*(char*)(void*)&allowed[i];
    prepare(str);
    if(false)
    {
      string unallowed;
      for(int i=1;i<256;i++)if(!mask[i])unallowed.push_back(i);
      QapDebugMsg(unallowed);
    }
  }
  CharMask(const std::string&allowed){prepare(allowed);}
  void prepare(const std::string&allowed,bool weak=false)
  {
    for(uint i=0;i<sizeof(mask);i++)mask[i]=false;
    for(uint i=0;i<uint(allowed.size());i++)
    {
      unsigned char uc=uchar(allowed[i]);
      bool&flag=mask[uc];
      if(!weak)QapAssert(!flag);
      flag=true;
    }
  };
  bool check(const std::string&str)const
  {
    auto n=str.size();
    if(!n)return true;
    const auto*p=&str[0];
    auto e=p+n;
    for(;p<e;p++)
    {
      if(!mask[uchar(*p)])return false;
    }
    return true;
  }
  bool operator[](uchar index)const{return mask[index];}
};
inline real RndReal(const real&min,const real&max){return min+(max-min)*(real)rand()/(real)RAND_MAX;};
inline string BToS(const bool&val){return val?"true":"false";};
inline bool SToB(const string&str,bool&val){val=str=="true";return true;}
inline bool SToB(const string&str){return str=="true";}
inline bool SToC(const string&str,char&val){if(str.size()!=1)return false;val=str[0];return true;}
inline string SToS(const string&s){return s;}
template<size_t COUNT> inline string SToS(const char(&lzstr)[COUNT]){static_assert(COUNT,"WTF?");return string(&lzstr[0],size_t(COUNT-1));}

template<class TYPE>
static void operator+=(vector<TYPE>&dest,const vector<TYPE>&arr){
  for(int i=0;i<arr.size();i++){
    dest.push_back(arr[i]);
  }
}

//template<class TYPE>int qap_includes(const vector<TYPE>&arr,const TYPE&value){for(int i=0;i<arr.size();i++){if(arr[i]==value)return true;}return false;}
template<class TYPE>int qap_includes_v2(const vector<TYPE>&arr,const TYPE&value){for(int i=0;i<arr.size();i++){if(arr[i]==value)return i;}return -1;}

#define QAP_MINVAL_ID_OF_VEC(arr,code)qap_minval_id_for_vec(arr,[&](decltype(arr[0])&ex,int i){return code;})

template<class TYPE,class FUNC>void qap_foreach(TYPE&&arr,FUNC func){auto n=arr.size();for(int i=0;i<n;i++)func(arr[i],i);}
template<class TYPE,class FUNC>void qap_foreach(const TYPE&arr,FUNC func){auto n=arr.size();for(int i=0;i<n;i++)func(arr[i],i);}
#define QAP_FOREACH(arr,code)qap_foreach(arr,[&](decltype(arr[0])&ex,int i){code;})

//-------------------------------------------//
template<class TYPE,class FUNC>
static vector<int> qap_find(vector<TYPE>&arr,FUNC&&func){
  vector<int> out;
  for(int i=0;i<arr.size();i++){auto&ex=arr[i];if(func(ex))out.push_back(i);}
  return out;
}
//-------------------------------------------//
template<class TYPE,class FUNC>
static void qap_foreach(vector<TYPE>&inp,FUNC&&func)
{
  auto&arr=inp;
  for(int i=0;i<arr.size();i++)
  {
    auto&ex=arr[i];
    func(ex);
  }
}
//-------------------------------------------//
template<class TYPE>
struct QapToolsVector
{
  vector<TYPE>&arr;
  void operator+=(vector<TYPE>&&ref)
  {
    arr.reserve(arr.size()+ref.size());
    for(int i=0;i<ref.size();i++)
    {
      arr.push_back(std::move(ref[i]));
    }
    ref.clear();
  }
};
//-------------------------------------------//
template<class TYPE>
QapToolsVector<TYPE> QapToolsVectorEx(vector<TYPE>&ref)
{
  QapToolsVector<TYPE> tmp={ref};return std::move(tmp);
}

template<class TYPE>bool qap_includes(const set<TYPE>&arr,const TYPE&value){return arr.count(value);}

template<class TYPE,class FUNC>
int qap_minval_id_for_vec(vector<TYPE>&arr,FUNC func){
  if(arr.empty())return -1;
  decltype(func(arr[0],0)) val;int id=-1;
  for(int i=0;i<arr.size();i++){
    auto&ex=arr[i];
    auto tmp=func(ex,i);
    if(!i||tmp<val){
      val=tmp;id=i;
    }
  }
  return id;
}
template<class TYPE,class FUNC>
int qap_minval_id_for_vec(const vector<TYPE>&arr,FUNC func){
  if(arr.empty())return -1;
  decltype(func(arr[0],0)) val;int id=-1;
  for(int i=0;i<arr.size();i++){
    auto&ex=arr[i];
    auto tmp=func(ex,i);
    if(!i||tmp<val){
      val=tmp;id=i;
    }
  }
  return id;
}

//-------------------------------------------//
//   {<|    2026.12.23 16:54:55.167    |>}   //
//-------------------------------------------//