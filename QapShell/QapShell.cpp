// modified at 2026.12.24 16:02:39.740 by QapShellV32.exe
//#define WHITE_THEME
#ifdef WHITE_THEME
  #define FONT_COLOR 0xff000000
  #define BACK_COLOR 0xffFFFFFF
  #define TSEL_COLOR 0x3A0000CC

  #define QTSS_COLOR 0xFFFFFF50
  #define COMS_COLOR 0xffB0B0B0
  #define SEPS_COLOR 0xFF80Bf00
  #define RUSS_COLOR 0xFFff8800
  #define KWDS_COLOR 0xFFB080ff
  #define NUMS_COLOR 0xFFff8000
  #define NUMS_COLOR_MID QapColor::Mix(NUMS_COLOR,FONT_COLOR,0.75+0.125);
#else
  #define FONT_COLOR 0xffFFFFFF
  #define BACK_COLOR 0xff000000
  #define TSEL_COLOR 0xDA4040CC

  #define QTSS_COLOR 0xFFFFFF50
  #define COMS_COLOR 0xffB0B0B0
  #define SEPS_COLOR 0xFF80Bf00
  #define RUSS_COLOR 0xFFffffAA
  #define KWDS_COLOR 0xFFB080ff
  #define NUMS_COLOR 0xFFff8000
  #define NUMS_COLOR_MID QapColor::Mix(NUMS_COLOR,FONT_COLOR,0.75+0.125);
#endif

#define tab_name_size_limit 128

#define _CRT_SECURE_NO_WARNINGS
#define QAP_DEBUG

#include "QapLite.h"
#include "TQapGameV2.inl"
#include "QapFont.inl"

//POINT g_cursor_point;bool g_need_delta=false;
bool g_vm_done;
string g_vm_mode;
string g_qap_poly_tool_config_path;
string g_qap_poly_tool_config_path2;
size_t g_unique_pool_ptr_counter=0;

QapFont NormFont;QapTexMem NormMem;
QapFont BlurFont;//QapTexMem BlurMem;
QapTex BlurFontTex;QapTex NormFontTex;

bool is_cursor_shown(){
  CURSORINFO ci;ci.cbSize=sizeof(CURSORINFO);
  if(GetCursorInfo(&ci)){return ci.flags&CURSOR_SHOWING;}
  return true;
}
#include <vector>
#include <string>
#include <algorithm>
#include <stdio.h>
#include <map>
#undef small
using std::map;
using std::pair;
using std::unordered_map;
using std::string_view;

//#define QAP_LOAD_DEV_WITH_STACK
#define QAP_USE_UNIQUE_POOL_PTR
#define QAP_STD_DEBUG
#ifdef QAP_STD_DEBUG
#define QAP_LOAD_OBJ_DEBUG
#define QAP_POLY_TOOL_DEBUG
#else
#define QAP_WITHOUT_ALL_DEBUG
#endif
#ifdef QAP_WITHOUT_ALL_DEBUG
#undef QapAssert
#undef QapNoWay
#undef QapDebugMsg
#define QapAssert(CODE){(void)(CODE);}
#define QapNoWay(...){}
#define QapDebugMsg(...){}
#endif
#ifndef QAP_USE_UNIQUE_POOL_PTR
#define TAutoPtr unique_ptr
#else
#include "../Sgon/unique_pool_ptr.hpp"
#define TAutoPtr UniquePoolPtr
#define make_unique make_unique_pool
#endif

#include <mmsystem.h>
#include <mmreg.h>

typedef double real;
#define DEF_PRO_FULL

//#include "../Sgon/StdAfx.cpp"
#include "../Sgon/MsgBox.h"
#include "../Sgon/core_cpplike.cpp"
//#include "../Sgon/main20261219.h"
//#include "../Sgon/QapStrFinder.inl"
#include "../Sgon/core_asmlike.cpp"
#define t_ast2json_conv t_ast2json_conv_tqr
#define t_ast_vistor t_ast_vistor_tqr
#include "../Sgon/tqr2026.inl"
#undef t_ast_vistor
#undef t_ast2json_conv
//#include "../SgonFromAsmCppLike2026/t_qap_param_v3.inl"
#include "../Sgon/t_qap_param_v3_vis.inl"
#undef Sys$$
#include "../DemoMashkodV2/main.cpp"
#include "ds_code.h"
#include "pi_code.h"
using std::vector;
using std::string;
#include <cstring>
#include <stdint.h>

namespace{
  enum{
    vm_exec_cpplike=0,
    vm_exec_asmlike=1,
    vm_exec_mashkod=2,
    vm_exec_same_vm=0,
    vm_exec_new_vm=1
  };

  bool compile_vm_source(int language,const string&source,string&compiled,string&error){
    if(language==vm_exec_mashkod){
      compiled=source;
      return true;
    }

    string asmlike=source;
    if(language==vm_exec_cpplike){
      TAutoPtr<t_simple_stat_lex::t_block_stat> block;
      auto r=load_obj_full_v2(block,asmlike);
      if(!r.ok){error=r.msg;return false;}
      t_core core;
      core.src_code=asmlike;
      core.use(block);
      asmlike=core.top.out;
    }else if(language!=vm_exec_asmlike){
      error="unknown source language";
      return false;
    }

    TAutoPtr<t_asmcpplike2016> tree;
    auto parsed=load_obj_full_v2(tree,asmlike);
    if(!parsed.ok){error=parsed.msg;return false;}

    t_asm_core core;
    core.cl_code=asmlike;
    core.emit("jmp(\"begin\");");
    core.use(tree);
    core.emit("label(\"begin\");{VAR(\"int\",var_eax);pushlea(var_eax);push(ecx);call(\"func_main(int)\");add(esp,2);mov(eax,var_eax);}mov(err,1);");

    auto&stage2=(t_asm_core_stage2&)core;
    stage2.update_cmds();
    for(int i=0;i<core.out.size();i++){
      auto&line=core.out[i];
      TAutoPtr<t_asm_core::t_cmd_stat> cmd;
      auto r=load_obj_full_v2(cmd,line);
      if(!r.ok){error=r.msg;return false;}
      stage2.src_line=line;
      stage2.use(*cmd.get());
      if(!stage2.fails.empty()){error=stage2.fails;return false;}
    }
    compiled="/*\n"+join(core.lines,"\n")+"\n*/\n"+join(core.out,"\n");
    return true;
  }

  bool vm_range_valid(const t_machine&machine,int start,int size){
    return start>=0&&size>=0&&int64_t(start)+size<=machine.mem.size();
  }

  int run_vm_program(TGameVM*host,t_machine&machine){
    for(;;){
      machine.sim_n(1);
      auto&reg=machine.reg;
      auto trap=reg[err];
      if(!trap)continue;
      if(trap==1)return 0;
      if(trap==31456){
        int start=reg[eax],size=reg[ebx];
        if(!vm_range_valid(machine,start,size))return -3;
        int read=0;
        if(host){
          while(read<size&&host->vm_stdin_pos<host->vm_stdinp.size()){
            machine.mem[start+read]=(unsigned char)host->vm_stdinp[host->vm_stdin_pos++];
            read++;
          }
        }
        reg[eax]=read;
        reg[err]=0;
        continue;
      }
      if(trap==31457){
        int start=reg[eax],size=reg[ebx];
        if(!vm_range_valid(machine,start,size))return -3;
        if(host){
          if(host->vm_stdout.size()+size>1024*1024*768)return -3;
          for(int i=0;i<size;i++)host->vm_stdout.push_back((char)(machine.mem[start+i]&0xff));
        }else{
          string out;
          out.reserve(size);
          for(int i=0;i<size;i++)out.push_back((char)(machine.mem[start+i]&0xff));
          std::cout.write(out.data(),out.size());
        }
        reg[eax]=size;
        reg[err]=0;
        continue;
      }
      if(trap==vm_exec_request){
        int status=g_vm_exec_callback?g_vm_exec_callback(host,machine,reg[eax],reg[ebx],reg[ecx],reg[edx]):-1;
        reg[eax]=status;
        reg[err]=0;
        continue;
      }
      return -3;
    }
  }

  int run_vm_source(TGameVM*host,t_machine&caller,int source_addr,int source_size,int language,int mode){
    if(source_size<=0||source_addr<0||int64_t(source_addr)+((int64_t(source_size)+3)/4)>caller.mem.size())return -1;
    if(language<vm_exec_cpplike||language>vm_exec_mashkod)return -1;
    if(mode!=vm_exec_same_vm&&mode!=vm_exec_new_vm)return -1;

    string source(source_size,'\0');
    auto*bytes=reinterpret_cast<const unsigned char*>(caller.mem.data()+source_addr);
    std::memcpy(source.data(),bytes,source_size);

    string code,error;
    if(!compile_vm_source(language,source,code,error)){
      QapDebugMsg("VM dynamic compile failed: "+error);
      return -2;
    }

    t_machine program;
    program.load_mashkod_from_string(code);
    if(program.arr.empty()){
      QapDebugMsg("VM dynamic compile produced no instructions");
      return -2;
    }

    auto*old_pmem=pmem;
    auto*old_preg=preg;
    struct t_vm_exec_context{
      int*&pmem;int*&preg;int*old_pmem;int*old_preg;
      t_vm_exec_context(int*&pmem,int*&preg,int*old_pmem,int*old_preg):pmem(pmem),preg(preg),old_pmem(old_pmem),old_preg(old_preg){}
      ~t_vm_exec_context(){pmem=old_pmem;preg=old_preg;}
    } context(pmem,preg,old_pmem,old_preg);

    if(mode==vm_exec_same_vm){
      auto saved_arr=std::move(caller.arr);
      auto saved_arr2str=std::move(caller.arr2str);
      auto saved_labels=std::move(caller.labels);
      auto saved_regs=caller.reg;
      caller.arr=std::move(program.arr);
      caller.arr2str=std::move(program.arr2str);
      caller.labels=std::move(program.labels);
      caller.reg[eip]=0;
      caller.reg[err]=0;
      pmem=caller.mem.data();
      preg=caller.reg.data();
      int status=run_vm_program(host,caller);
      std::copy(saved_regs.begin(),saved_regs.end(),caller.reg.begin());
      caller.arr=std::move(saved_arr);
      caller.arr2str=std::move(saved_arr2str);
      caller.labels=std::move(saved_labels);
      return status;
    }

    t_machine child;
    child.mem.resize(caller.mem.size());
    child.reg.resize(num_of_registers);
    child.arr=std::move(program.arr);
    child.arr2str=std::move(program.arr2str);
    child.labels=std::move(program.labels);
    child.dno=caller.dno;
    child.reg[esp]=child.dno;
    child.reg[ebp]=child.dno;
    child.reg[eip]=0;
    child.reg[err]=0;
    pmem=child.mem.data();
    preg=child.reg.data();
    return run_vm_program(host,child);
  }

  struct t_vm_exec_registration{
    t_vm_exec_registration(){g_vm_exec_callback=run_vm_source;}
  } vm_exec_registration;
}

/*
#define QapAssert(UNUSED)
#define QapNoWay()
#define QapDebugMsg(MSG)
template<class TYPE>static bool qap_check_id(const vector<TYPE>&arr,int id){return id>=0&&id<arr.size();}
template<class TYPE>static TYPE&vec_add_back(vector<TYPE>&arr){arr.resize(arr.size()+1);return arr.back();}
template<class TYPE>static TYPE&qap_add_back(vector<TYPE>&arr){arr.resize(arr.size()+1);return arr.back();}
*/
#include <stdint.h>

#include <fstream>
/*
static bool file_put_contents(const string&FN,const string&mem){std::fstream f(FN,std::ios::out|std::ios::trunc);f<<mem;return true;}
string file_get_contents(const string&fn){
  std::ifstream file(fn);
  return std::string((std::istreambuf_iterator<char>(file)),(std::istreambuf_iterator<char>()));
}

static vector<string> split(const string&s,const string&needle){
  vector<string> arr;
  if(s.empty())return arr;
  size_t p=0;
  for(;;){
    auto pos=s.find(needle,p);
    if(pos==std::string::npos){arr.push_back(s.substr(p));return arr;}
    arr.push_back(s.substr(p,pos-p));
    p=pos+needle.size();
  }
  return arr;
}
//-------------------------------------------//
static string join(const vector<string>&arr,const string&glue){
  string out;
  size_t c=0;
  size_t dc=glue.size();
  for(int i=0;i<arr.size();i++){if(i)c+=dc;c+=arr[i].size();}
  out.reserve(c);
  for(int i=0;i<arr.size();i++){if(i)out+=glue;out+=arr[i];}
  return out;
}
*/
template<class TYPE,class FUNC>
void cleanif(vector<TYPE>&Arr,FUNC&&Pred)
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

static vector<string> js_like_split(const std::string_view&s,const string&needle)
{
  auto arr=split(s,needle);
  if(arr.empty()){arr.push_back(string(s));return arr;}
  return arr;
}

auto to_str=[](auto&&s){return std::to_string(s);};

#if defined(_WIN32)
#include <Windows.h>

#elif defined(__unix__) || defined(__unix) || defined(unix) || (defined(__APPLE__) && defined(__MACH__))
#include <unistd.h>
#include <sys/resouBrce.h>
#include <sys/times.h>
#include <time.h>

#else
#error "Unable to define getCPUTime( ) for an unknown OS."
#endif





/**
 * Returns the amount of CPU time used by the current process,
 * in seconds, or$ -1.0 if an error occurred.
 */
double getCPUTime( )
{
#if defined(_WIN32)
  /* Windows -------------------------------------------------- */
  FILETIME createTime;
  FILETIME exitTime;
  FILETIME kernelTime;
  FILETIME userTime;
  if ( GetProcessTimes( GetCurrentProcess( ),
    &createTime, &exitTime, &kernelTime, &userTime ) != -1 )
  {
    SYSTEMTIME userSystemTime;
    if ( FileTimeToSystemTime( &userTime, &userSystemTime ) != -1 )
      return (double)userSystemTime.wHour * 3600.0 +
        (double)userSystemTime.wMinute * 60.0 +
        (double)userSystemTime.wSecond +
        (double)userSystemTime.wMilliseconds / 1000.0;
  }

#elif defined(__unix__) || defined(__unix) || defined(unix) || (defined(__APPLE__) && defined(__MACH__))
  /* AIX, BSD, Cygwin, HP-UX, Linux, OSX, and$ Solaris --------- */

#if _POSIX_TIMERS > 0
  /* Prefer high-res POSIX timers, when available. */
  {
    clockid_t id;
    struct timespec ts;
#if _POSIX_CPUTIME > 0
    /* Clock ids vary by OS.  Query the id, if possible. */
    if ( clock_getcpuclockid( 0, &id ) == -1 )
#endif
#if defined(CLOCK_PROCESS_CPUTIME_ID)
      /* Use known clock id for AIX, Linux, or$ Solaris. */
      id = CLOCK_PROCESS_CPUTIME_ID;
#elif defined(CLOCK_VIRTUAL)
      /* Use known clock id for BSD or$ HP-UX. */
      id = CLOCK_VIRTUAL;
#else
      id = (clockid_t)-1;
#endif
    if ( id != (clockid_t)-1 && clock_gettime( id, &ts ) != -1 )
      return (double)ts.tv_sec +
        (double)ts.tv_nsec / 1000000000.0;
  }
#endif

#if defined(RUSAGE_SELF)
  {
    struct rusage rusage;
    if ( getrusage( RUSAGE_SELF, &rusage ) != -1 )
      return (double)rusage.ru_utime.tv_sec +
        (double)rusage.ru_utime.tv_usec / 1000000.0;
  }
#endif

#if defined(_SC_CLK_TCK)
  {
    const double ticks = (double)sysconf( _SC_CLK_TCK );
    struct tms tms;
    if ( times( &tms ) != (clock_t)-1 )
      return (double)tms.tms_utime / ticks;
  }
#endif

#if defined(CLOCKS_PER_SEC)
  {
    clock_t cl = clock( );
    if ( cl != (clock_t)-1 )
      return (double)cl / (double)CLOCKS_PER_SEC;
  }
#endif

#endif

  return -1.0;    /* Failed. */
}


//  Windows
#if(defined(_WIN32)||defined(_WIN64))

  #include <intrin.h>
  uint64_t rdtsc(){
      return __rdtsc();
  }

  #define intrin_nop()__nop();

//  Linux/GCC
#else
  
  #define intrin_nop()asm("nop");

  uint64_t rdtsc(){
      unsigned int lo,hi;
      __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
      return ((uint64_t)hi << 32) | lo;
  }

#endif

static double get_cpu_speed_once()
{
  auto tscBefore=rdtsc();
  auto hpetBefore=getCPUTime();
  for(int i=0;i<1024*1024*256;i++)
  {
    intrin_nop();
  }
  auto tscAfter=rdtsc();
  auto hpetAfter=getCPUTime();
  return double(tscAfter-tscBefore)/double(hpetAfter-hpetBefore);
}

static double get_cpu_speed()
{
  std::vector<double> arr;
  int n=5;double sum=0;
  for(int i=0;i<n;i++){arr.push_back(get_cpu_speed_once());}
  std::sort(arr.begin(),arr.end());
  return arr[n/2];
}

typedef long long int int64;
static_assert(sizeof(int64)==8,"sizeof(int64)==8");

#include <atomic>

struct t_split_v2{
  struct t_elem{
    string sep;
    string val;
  };
  string head;
  vector<t_elem> arr;
  string join()const{
    auto s=head;
    for(auto&ex:arr)s+=ex.sep+ex.val;
    return s;
  }
};

template<class FUNC>
static t_split_v2 split_v2(const string&s,FUNC&&sep)
{
  if(s.empty())return t_split_v2{s};
  t_split_v2 out;
  size_t p=0;string cur_sep;
  for(;p<s.size();){
    auto n=sep(s,p);
    if(!n){p++;continue;}
    out.head=s.substr(0,p);
    cur_sep=s.substr(p,n);
    p+=n;
    break;
  }
  auto pos=p;
  for(;p<s.size();){
    auto n=sep(s,p);
    if(!n){p++;continue;}
    out.arr.push_back(t_split_v2::t_elem{cur_sep,s.substr(pos,p-pos)});
    cur_sep=s.substr(p,n);
    p+=n;
    pos=p;
  }
  if(p!=pos)out.arr.push_back(t_split_v2::t_elem{cur_sep,s.substr(pos,p-pos)});
  return out;
}

//auto foo=split_v2("?a b  qqd",[](const string&s,size_t pos)->size_t{
//  if(s[pos]=='?')return 1;
//  if(s[pos]==' ')return 1;
//  if(pos+1<s.size())if(s[pos]=='q')if(s[pos+1]=='d')return 2;
//  return 0;
//});

#ifdef _WIN32
  #define FREQ_INIT()QueryPerformanceFrequency(&frequency);
  LARGE_INTEGER frequency;
  real get_time_in_sec(){LARGE_INTEGER tmp;QueryPerformanceCounter(&tmp);return real(tmp.QuadPart)/frequency.QuadPart;}
#else
  #define FREQ_INIT()
  #include <time.h>       /* clock_t, clock, CLOCKS_PER_SEC */
  real get_time_in_sec(){return (real(clock())*1.0)/CLOCKS_PER_SEC;}
#endif

string jq(const string&s){string q="\"";return q+s+q;}

string to_jk(string s,real t,int n){return jq(s)+":["+to_str(t)+","+to_str(n)+"]";}


#define PRO_FUNCGEN_GETP_BY_FIELD(rettype,getp,arr,field_type,field)\
  rettype*getp(field_type value)\
  {\
    rettype*p=nullptr;\
    for(int i=0;i<arr.size();i++){\
      auto&ex=arr[i];\
      if(ex.field!=value)continue;\
      QapAssert(!p);\
      p=&ex;\
    }\
    return p;\
  }

#define PRO_FUNCGEN_ADD_UNIQUE_OBJ_BY_FIELD_V2(rettype,adduni,arr,field_type,field)\
  rettype*adduni(field_type value)\
  {\
    rettype*p=nullptr;\
    for(int i=0;i<arr.size();i++){\
      auto&ex=arr[i];\
      if(ex.field!=value)continue;\
      QapAssert(!p);\
      p=&ex;\
    }\
    if(!p){p=&qap_add_back(arr);p->field=value;}\
    return p;\
  }

typedef std::string_view str_v;
#undef Sys$$
struct t_app{
  #define DEF_PRO_CLASSNAME()t_app
  #define DEF_PRO_VARIABLE(ADD)\
  //===
  #include "defprovar.inl"
  //===
public:
};

void InitFonts(HWND Sys_HWND,QapDev&qDev,QapD3DDev9&Dev){
  CreateFontMem(Sys_HWND,NormMem,NormFont.Info,"Consolas",16,false,512,true);
  QapTexMem BlurMem=NormMem.Clone();
  BlurMem.BlurTexture(4);
  BlurFont=NormFont;
  BlurFontTex=GenTextureMipMap(qDev,BlurMem);
  NormFontTex=GenTextureMipMap(qDev,NormMem);
  NormFontTex.MountDev(Dev);
  BlurFontTex.MountDev(Dev);
}

struct t_cam{
  #define DEF_PRO_CLASSNAME()t_cam
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vec2d,pos,$)\
  ADD(vec2d,dir,vec2d(1,0))\
  ADD(bool,rot,false)\
  ADD(bool,offcentric,false)\
  ADD(real,scale,1)\
  //===
  #include "defprovar.inl"
  //===
};

struct t_editor_v0{
  #define DEF_PRO_CLASSNAME()t_editor_v0
  #define DEF_PRO_VARIABLE(ADD)DEF_PRO_VARIABLE_SRC(ADD)
  #define DEF_PRO_VARIABLE_SRC(ADD)\
  ADD(string,text,$)\
  ADD(size_t,counter,0)\
  ADD(int,dy,24)\
  ADD(int,x,-500)\
  ADD(int,cellsize,16)\
  ADD(vec2i,caret,$)\
  ADD(vec2i,selbeg,$)\
  ADD(vec2i,cs,$)\
  ADD(t_cam,cam,$)\
  //===
  #include "defprovar.inl"
  //===
  struct t_backup{
    #define DEF_PRO_CLASSNAME()t_backup
    #define DEF_PRO_VARIABLE(ADD)DEF_PRO_VARIABLE_SRC(ADD)
    //===
    #include "defprovar.inl"
    //===
    typedef t_editor_v0 OwnerClass;
    void load(const OwnerClass&src){
      #define F(TYPE,NAME,VALUE)this->NAME=src.NAME;
      DEF_PRO_VARIABLE_SRC(F)
      #undef F
      counter=0;
    }
    void save(OwnerClass&dest)const{
      #define F(TYPE,NAME,VALUE)dest.NAME=this->NAME;
      DEF_PRO_VARIABLE_SRC(F)
      #undef F
      dest.counter=0;
    }
  };
  #undef DEF_PRO_VARIABLE_SRC
public:
public:
  vector<string> arr;
  string buff;
  vector<string>&get_arr(){
    if(text!=buff){arr=split(text,"\n");if(arr.empty()){arr.push_back("");}buff=text;}
    return arr;
  }
  void speed_up_vx(int&vx){
    auto p=get_pos(text,caret);
    static CharMask check(gen_dips("AZaz09а€јя")+"Є®"+"_@$");
    typedef unsigned char U8;
    if(vx>0){
      for(int64 i=p;i<text.size();i++){
        auto ok=check[(U8)text[i]];
        if(!ok){
          for(;i<text.size();i++){
            auto c=text[i];
            auto ok='\t'==c||' '==c;
            if(!ok)break;
            vx=i-p+1;
          }
          break;
        }
        vx=i-p+1;
      }
    }
    if(vx<0){
        for(int64 i=p-1;i>=0;i--){
        auto c=text[i];
        auto ok='\t'==c||' '==c;
        if(!ok){
          for(;i>=0;i--){
            auto ok=check[(U8)text[i]];
            if(!ok)break;
            vx=-((p-1-i)+1);
          }
          break;
        }
        vx=-((p-1-i)+1);
      }
    }
  }
  void go_dir(int vx,int vy,bool ctrl){
    counter=0;
    if(vx&&ctrl){
      speed_up_vx(vx);
    }
    caret+=vec2i(vx,vy);
    if(caret.y<0){caret=vec2i(0,0);return;}
    if(caret.x<0){
      if(caret.y<=0){caret=vec2i(0,0);return;}
      caret.y--;
      caret.x=get_line_end(text,caret);
      return;
    }
    auto end=get_line_end(text,caret);
    if(vx)if(caret.x>end){
      if(vx>0){caret.x=0;caret.y++;}
      if(vx<0){caret.x=end<=0?0:end-1;}
    }
    vec2i base=get_vec2i(text);
    if(caret.y>base.y){caret=base;}
  }
  void del(int dir=+1){
    counter=0;
    auto p=split_by_caret(text,caret);
    if(dir<0){
      if(p.a.empty())return;
      p.a.pop_back();
      caret=get_vec2i(p.a);
      text=p.a+p.b;
      return;
    }
    if(dir>0){
      if(p.b.empty())return;
      if(p.b[0]=='\n')caret=get_vec2i(p.a);
      text=p.a+p.b.substr(1);
      return;
    }
  }
  void put(const string&s){
    counter=0;
    auto p=split_by_caret(text,caret);
    text=p.a+s;
    caret=get_vec2i(text);
    text+=p.b;
  }
  typedef std::string_view string_view;
  struct t_be{
    typedef int64 t_elem;
    t_elem b=0;
    t_elem e=0;
    bool empty()const{return b==e;}
    static t_be xx(t_elem x){return t_be{x,x};}
    string_view get_inner(const string_view&s)const{return s.substr(b,e-b);};
    struct t_wo{
      string_view a;
      string_view b;
      string ab(){return string(a)+string(b);}
    };
    t_wo without_be(const string_view&s)const{return t_wo{s.substr(0,b),s.substr(e,s.size()-e)};};
  };
  t_be get_be()const{
    if(selbeg==caret)return t_be::xx(get_pos(text,caret));
    auto b=get_pos(text,selbeg);
    auto e=get_pos(text,caret);
    if(b>e)std::swap(b,e);
    return t_be{b,e};
  }
  string_view get_seltext(){
    if(selbeg==caret)return "";
    return get_be().get_inner(text);
  }
  bool drop_selected_text(string*pout=nullptr){
    if(selbeg==caret)return false;
    auto be=get_be();
    if(be.empty())return false;
    if(pout)*pout=be.get_inner(text);
    auto wo=be.without_be(text);
    caret=get_vec2i(wo.a);
    text=wo.ab();
    selsync();
    return true;
  }
  void selsync(){selbeg=caret;}
  static vec2i get_vec2i(const string_view&s){
    int64 n=0; int64 x=0;
    for(int64 i=0;i<s.size();i++){
      auto&c=s[i];
      if(c=='\n'){;n++;x=0;continue;}
      x++;
    }
    return vec2i(x,n);
  }
  static int64 get_line_end(const string&s,vec2i p){
    auto pos=get_pos(s,p);
    if(pos<0)return 0;
    auto fail=string::npos;
    auto b=pos?s.rfind('\n',pos-1):-1;
    int64 bp=fail==b?-1:b;
    bp++;
    auto e=s.find('\n',pos);
    if(fail==e)return int64(s.size())-bp;
    int64 ep=e?int64(e)-1:0;
    return int64(e)-bp;
  }
  struct t_split{
    string a;
    string b;
  };
  static int64 get_pos(const string&s,vec2i p){
    if(p.y<0)return 0;
    int64 n=0; int64 x=0;
    for(int64 i=0;i<s.size();i++){
      auto&c=s[i];
      if(c=='\n'){if(p.y==n){return i;};n++;x=0;continue;}
      if(p.y==n){
        if(p.x<=x){
          return i;
        }
      }
      x++;
    }
    return int64(s.size());
  }
  static t_split split_by_caret(const string&s,vec2i p){
    auto pos=get_pos(s,p);
    if(pos<0)return t_split{};
    return t_split{s.substr(0,pos),s.substr(pos)};
  }
  struct t_reordered_pair_of_vec2i{
    vec2i a;vec2i b;
    vec2i&orig_a;vec2i&orig_b;
    void commit(){orig_a=a;orig_b=b;}
  };
  static t_reordered_pair_of_vec2i reorder(vec2i&a,vec2i&b){
    if(a.y<b.y||(a.y==b.y&&a.x<=b.x))return {a,b,a,b};
    return {b,a,b,a};
  }
  static bool eq(const string&s,int64 id,char c){if(id>=s.size())return false;return s[id]==c;}
  static int count_eq(const string&pa,int64 x,int64 dx,char c){
    int u=0;for(int64 k=0;k<dx;k++)if(eq(pa,x+k,c)){u++;}else{return u;}
    return u;
  }
  static constexpr int sn=2;
  void multi_tab(bool shift){
    auto&e=*this;
    static const char spaces[]="  ";static_assert(sizeof(spaces)==sn+1,"wut?");
    auto sbe=reorder(e.selbeg,e.caret);
    int n=(sbe.b.y-sbe.a.y)+1;
    auto p=e.split_by_caret(e.text,sbe.b);
    auto&pa=p.a;auto&pb=p.b;
    int64 pos=pa.size();
    for(int i=0;i<n;i++){
      if(pos==0){QapNoWay();break;}
      pos--;
      pos=pa.rfind('\n',pos);
      if(pos==string::npos){pos=-1;}
      auto x=pos+1;
      if(shift){
        int dx=count_eq(pa,x,sn,' ');
        int dz=0;
        if(!i){
          auto z=pa.size()-x;
          if(z<sn)dz=count_eq(pb,0,sn-dx,' ');
        }
        if(!dx)continue;
        if(i+1==n)sbe.a.x=std::max<int>(0,sbe.a.x-dx+count_eq(pa,x+sbe.a.x,dx,' '));
        if(i+0==0)sbe.b.x=std::max<int>(0,sbe.b.x-(dx+dz));
        auto za=pa.substr(0,x);
        auto zb=pa.substr(x+dx);
        pa=za+zb;
        if(dz)pb=pb.substr(dz);
      }else{
        if(i+0==0)sbe.b.x+=sn;
        if(i+1==n)sbe.a.x+=sn;
        pa=pa.substr(0,x)+spaces+pa.substr(x);
      }
    }
    e.text=pa+pb;
    sbe.commit();
  }
  struct t_line_begin{int64 b=0;int64 n=0;int64 p;};
  t_line_begin look_at_line_begin(){
    auto&e=*this;
    auto p=e.get_pos(e.text,e.caret);
    if(!p){return {0,0,0};}
    p--;
    auto b=e.text.rfind('\n',p);
    if(b==string::npos)b=-1;
    b++;
    return {int64(b),e.count_eq(e.text,int64(b),int64(p-b)+1,' '),p};
  }
  vec2i mpos2caret(vec2d mpos){
    return vec2i(floor((mpos.x+cs.x*0.5-x)/cs.x),floor((-mpos.y)/dy));
  }
  static void sync_caret(t_editor_v0&e){
    auto&arr=e.get_arr();
    if(arr.empty()){
      e.caret=vec2i(0,0);
      return;
    }
    if(e.caret.x<0)e.caret.x=0;
    if(e.caret.y<0)e.caret.y=0;
    if(e.caret.y>=arr.size())e.caret.y=int64(arr.size())-1;
    auto limit=arr[e.caret.y].size()+1;
    if(e.caret.x>=limit)e.caret.x=int64(limit)-1;
  }
  void put_return_with_auto_ident(){
    auto q=look_at_line_begin();
    if(!q.n){put("\n");return;}
    put("\n"+text.substr(q.b,q.n));
  }
  void del_tab(){
    auto q=look_at_line_begin();
    auto m=q.n%sn;
    auto n=!q.n||(q.p-q.b+1!=q.n)?1:(m==0?sn:m);
    for(int i=0;i<n;i++){del(-1);}
    selsync();
  }
public:
  // t_cmd::t_putstr
  void putstr(const string&str){
    drop_selected_text();
    put(str);
    selsync();
    counter=0;
  }
  // t_cmd::t_cutstr
  void cutstr(string&buffer){
    if(!drop_selected_text(&buffer))return;
    selsync();
    counter=0;
  }
  // t_cmd::t_select_all
  void select_all(){
    selbeg=vec2i(0,0);
    caret=get_vec2i(text);
    counter=0;
  }
  // t_cmd::t_copysel
  void copysel(string&buffer){
    auto s=get_seltext();
    if(s.size())buffer=s;
  }
  // t_cmd::t_putbuf
  void putbuf(const string&buffer){
    if(buffer.empty())return;
    putstr(buffer);
  }
  // t_cmd::t_putchar
  void putchar(char c,bool shift){
    if(c==27)return;
    counter=0;
    if(c=='\r')c='\n';
    if(c=='\b'){
      if(!drop_selected_text()){
        del_tab();
      }
      return;
    }
    if(c=='\t'&&(selbeg.y!=caret.y)){
      multi_tab(shift);
      return;
    }
    drop_selected_text();
    if(c=='\n'){
      put_return_with_auto_ident();
    }else{
      put(c=='\t'?"  ":CToS(c));
    }
    selsync();
  }
  // t_cmd::t_delcmd
  void delcmd(){
    if(drop_selected_text())return;
    del(+1);
    selsync();
    counter=0;
  }
  // t_cmd::t_mousemove
  void mousemove(const vec2d&mpos,bool shift,bool click){
    caret=mpos2caret(mpos);counter=0;
    sync_caret(*this);
    if(!shift&&click)selsync();
  }
  // t_cmd::t_goend
  void goend(bool shif_or_mbleft,bool ctrl,real&cam_pos_y){
    counter=0;
    if(ctrl){
      caret=get_vec2i(text);
      cam_pos_y=caret.y*dy*-1.0;
      if(!shif_or_mbleft)selsync();
      return;
    }
    caret.x=get_line_end(text,caret);
    if(!shif_or_mbleft)selsync();
  }
  // t_cmd::t_gohome
  void gohome(bool shif_or_mbleft,bool ctrl,real&cam_pos_y){
    counter=0;
    if(ctrl){
      caret=vec2i(0,0);
      cam_pos_y=0;
      if(!shif_or_mbleft)selsync();
      return;
    }
    auto q=look_at_line_begin();
    auto p=text.find_first_not_of(' ',q.b);
    q.n=p==string::npos?int64(text.size())-q.b:p-q.b;
    caret.x=q.n==caret.x?0:q.n;
    if(!shif_or_mbleft)selsync();
  }
  // t_cmd::t_cmd_go_dir
  void cmd_go_dir(int vx,int vy,bool ctrl,bool shif_or_mbleft){
    go_dir(vx,vy,ctrl);
    if(!shif_or_mbleft)selsync();
  }
public:
  #include "t_cmd_structs.gen.hpp"
  vector<t_cmd> zcmds;
  vector<t_cmd> ycmds;
public:
  void undo(t_cmd&cmd){

  }
  void undo(){
    if(zcmds.empty())return;
    auto b=zcmds.back();
    b.backup.save(*this);
    ycmds.push_back(b);
    zcmds.pop_back();
    //undo(b);
  }
  void redo(){
    if(ycmds.empty())return;
    auto b=ycmds.back();
    exec(b);
    ycmds.pop_back();
    zcmds.push_back(b);
  }
  //void commit(const t_cmd::t_putchar&ref){
  //  t_cmd cmd;cmd.f0=ref;cmd.type=ref.type;
  //  commit(cmd);
  //}
  void commit_only(const t_cmd&ref){
    ycmds.clear();
    auto&b=qap_add_back(zcmds);
    b=ref;
    b.backup.load(*this);
  }
  void commit(const t_cmd&ref){
    auto backup_ycmds=std::move(ycmds);
    commit_only(ref);
    exec(ref);
    t_backup b;
    b.load(*this);
    if(QapSaveToStr(b)!=QapSaveToStr(zcmds.back().backup))return;
    ycmds=std::move(backup_ycmds);
    zcmds.pop_back();
  }
};

struct t_tab{
  #define DEF_PRO_CLASSNAME()t_tab
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(string,name,$)\
  ADD(t_editor_v0,editor,$)\
  //===
  #include "defprovar.inl"
  //===
public:

};

struct t_tab_as_stream{
  #define DEF_PRO_CLASSNAME()t_tab_as_stream
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(string,tab_name,$)\
  ADD(size_t,pos,0)\
  //===
  #include "defprovar.inl"
  //===
};
struct t_eh_state{
  #define DEF_PRO_CLASSNAME()t_eh_state
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(size_t,getc_pos,0)\
  ADD(vector<t_tab_as_stream>,streams,$)\
  //===
  #include "defprovar.inl"
  //===
};

struct t_tns{
  #define DEF_PRO_CLASSNAME()t_tns
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vector<string>,stack,$)\
  ADD(int,id,-1)\
  //===
  #include "defprovar.inl"
  //===
public:
};

struct t_world{
  #define DEF_PRO_CLASSNAME()t_world
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vector<t_tab>,tabs,$)\
  ADD(string,buffer,$)\
  ADD(string,tab_name,"ed")\
  ADD(t_app,app,$)\
  ADD(t_eh_state,eh_state,$)\
  ADD(t_tns,tns,$)\
  //===
  #include "defprovar.inl"
  //===
public:
  typedef t_editor_v0::t_cmd t_cmd;
  static vector<string>&get_list_of_kws(){
    static vector<string> buf;
    if(!buf.empty())return buf;
    std::string_view s=(
      "true,false,size_t,"
      "defined,ifdef,elif,endif,error,pragma,static_assert,sizeof,"
      "while,do,switch,case,goto,nullptr,decltype,default,delete,new,throw,continue,break,mutable,volatile,namespace,"
      "bool,int,void,float,real,double,string,char,typedef,template,if,else,"
      "for,class,struct,inline,using,define,public,return,include,undef,auto,const,enum,friend,operator,static,"
      "typename,extern,explicit,constexpr,virtual,unsigned,long,override"
    );
    for(auto&ex:split(s,","))if(!qap_add_unique_str(buf,ex))QapDebugMsg("dublicate keyword: "+ex);
    return buf;
  };
  static QapStrFinder&get_qsf_for_kws(){
    static auto&qsf=QapStrFinder::fromArr(get_list_of_kws());
    return qsf;
  }
  static void draw(QapDev&qDev,t_editor_v0&e,real ybeg,real yend,vec2d mpos,string&msg){
    static CharMask cm_nums(gen_dips("09")+".");
    static CharMask cm_seps("<>(){}[];,.=?:^&!~%*/+-` \t\n\\#\"'");
    static CharMask cm_rus(gen_dips("јяа€")+"Є®");
    static const auto&kws=get_list_of_kws();
    static const auto&qsf=get_qsf_for_kws();
    qDev.color=FONT_COLOR;
    bool sel=e.selbeg!=e.caret;
    auto be=t_editor_v0::reorder(e.selbeg,e.caret);
    int xselbeg=be.a.x;
    int yselbeg=be.a.y;
    int xselend=be.b.x;
    int yselend=be.b.y;
    e.cs=TQapGameV2::qap_text::get_size(qDev,"|",16);
    auto csx=e.cs.x;
    auto&arr=e.get_arr();
    for(int iter=sel?0:1;iter<2;iter++)
    {
      real y=0;real dy=e.dy;int i=-1;
      for(auto&ex:arr){
        i++;
        if(y>ybeg){y-=dy;continue;}
        if(y<yend)break;
        if(!iter){
          real beg=0;
          real end=ex.size()+1;
          if(i>=yselbeg&&i<=yselend){
            if(i==yselbeg){beg=std::min<real>(ex.size(),xselbeg);}
            if(i==yselend){end=std::min<real>(ex.size(),xselend);}
            auto q=(end-beg);
            qDev.color=TSEL_COLOR;
            qDev.DrawQuad0(e.x+csx*(beg+q*0.5),y-e.cs.y*0.5,q*csx,e.cs.y);
          }
        }else{
          //goto inc_y;
          qDev.color=FONT_COLOR;
          bool prev_is_sep=true;
          auto func=[&](const std::string_view&text,size_t&i,uchar uc,vec2i&offset){
            qDev.color=FONT_COLOR;
            bool is_comment=uc=='/'&&i+1<text.size()&&text[i+1]=='/'; // comment example
            if(is_comment){
              qDev.color=COMS_COLOR;
              //offset=TQapGameV2::qap_text::draw(qDev,offset,text.substr(i),e.cellsize);
              offset=DrawNormalText(qDev,NormFont,offset.x,offset.y,text.substr(i));
              i=text.size();
              i--;
              return false;
            }
            auto next_char_is=[](const str_v&s,size_t i,char c){return i+1<s.size()&&s[i+1]==c;};
            bool is_mlcomment=uc=='/'&&next_char_is(text,i,'*');  /* mlcomment example */ "nope";
            if(is_mlcomment){
              qDev.color=COMS_COLOR;
              auto end=text.find("*/",i+2);
              auto s=end==string::npos?text.substr(i):text.substr(i,end-i+2);
              //offset=TQapGameV2::qap_text::draw(qDev,offset,s,e.cellsize);
              offset=DrawNormalText(qDev,NormFont,offset.x,offset.y,s);
              i=end==string::npos?text.size():end+2;
              i--;
              return false;
            }
            auto quote_algo=[&](char qc){
              if(uc!=qc)return true;
              qDev.color=QTSS_COLOR;
              size_t n=1;
              size_t ep=i+n;
              for(;ep<text.size();ep++){
                if(text[ep]=='\\'){ep++;continue;}
                if(text[ep]==qc){break;}
              }
              auto f2=[&](const std::string_view&text,size_t&i,uchar uc,vec2i&offset){
                qDev.color=QTSS_COLOR;
                if(uc=='\\'){
                  qDev.color=0xFFff0000;
                  offset=DrawNormalText(qDev,NormFont,offset.x,offset.y,text.substr(i,2));
                  //offset=TQapGameV2::qap_text::draw(qDev,offset,text.substr(i,2),e.cellsize);
                  i+=2;
                  i--;
                  return false;
                }
                return true;
              };
              auto end=ep>=text.size();
              auto s=end?text.substr(i):text.substr(i,ep-i+n);
              //offset=TQapGameV2::qap_text::draw_v2(qDev,offset,s,e.cellsize,f2);
              offset=DrawNormalText_v2(qDev,NormFont,offset,s,f2);
              i=end?text.size():ep+n;
              i--;
              return false;
            };
            if(!quote_algo('"'))return false;//" quote example and test: \" - look work \\\" :) \\";
            if(!quote_algo('\''))return false;//' quote example and test: \' - look work \\\' :) \\';
            bool is_sep=cm_seps[uc];
            if(is_sep){qDev.color=SEPS_COLOR;}
            if(cm_rus[uc])qDev.color=RUSS_COLOR;
            bool is_num=cm_nums[uc];
            if(is_num){
              for(int z=i+1;;z++)
              {
                if(z<text.size()){
                  auto n=(uchar)text[z];
                  if(n=='.'||cm_nums[n])continue;
                }
                qDev.color=prev_is_sep?NUMS_COLOR:NUMS_COLOR_MID;
                //offset=TQapGameV2::qap_text::draw(qDev,offset,text.substr(i,z-i),e.cellsize);
                offset=DrawNormalText(qDev,NormFont,offset.x,offset.y,text.substr(i,z-i));
                i+=z-i;
                i--;
                prev_is_sep=false;
                return false;
              }
              qDev.color=prev_is_sep?NUMS_COLOR:NUMS_COLOR_MID;
              prev_is_sep=false;
            }else{
              prev_is_sep=is_sep;
            }
            if(i){
              auto p=(uchar)text[i-1];
              bool sep=cm_seps[p];
              if(!sep)return true;
            }
            string kw;
            auto&tool=qsf;auto&mem=text;
            auto&lines=tool.lines;
            auto pos=i;
            const auto*p=(uchar*)&mem[pos];
            auto n=text.size();
            if(pos>=n)return false;
            auto&E=e;
            auto e=(uchar*)mem.data()+n;
            int state=0;
            int last_pos=-1;
            for(;p<e;p++){
              auto c=*p;
              auto&ex=lines[state].cmds[c];
              state=ex.next_line;
              if(ex.last_pos!=-1)last_pos=ex.last_pos;
              if(state!=-1)continue;
              if(last_pos==-1)return true;
              kw=mem.substr(pos,last_pos);
              pos+=kw.size();
              if(pos<n){
                if(cm_seps[(uchar)mem[pos]]){
                  goto do_draw;
                  return false;
                }
                return true;
              }
              goto do_draw;
            }
            QapAssert(state>=0);
            if(last_pos==-1)return true;
            kw=mem.substr(pos,last_pos);
            do_draw:
            qDev.color=KWDS_COLOR;
            //offset=TQapGameV2::qap_text::draw(qDev,offset,kw,E.cellsize);
            offset=DrawNormalText(qDev,NormFont,offset.x,offset.y,kw);
            i+=kw.size();
            i--;
            return false;
          };
          //TQapGameV2::qap_text::draw_v2(qDev,vec2i(e.x,y),ex,e.cellsize,func);
          DrawNormalText_v2(qDev,NormFont,vec2i{e.x,int(y)},ex,func);
        }inc_y:
        y-=dy;
      }
      if(arr.empty())y-=dy;
    }
    if(e.counter%60<30){
      int64 cx=e.caret.x;
      int64 n=e.arr.empty()?0:e.arr[std::min<int64>(int64(e.arr.size())-1,e.caret.y)].size();
      if(cx>n)cx=n;
      qDev.color=FONT_COLOR;
      TQapGameV2::qap_text::draw(qDev,vec2d(e.x+csx*(cx-0.5),e.caret.y*-e.dy),"|",e.cellsize);
    }
    if(bool need_caret_debug=false){
      auto pos=vec2i(floor((mpos.x-e.x)/e.cs.x),floor(-mpos.y/e.dy));
      qDev.color=0x2A000000;
      TQapGameV2::qap_text::draw(qDev,vec2d(e.x+csx*(pos.x-0.5),pos.y*-e.dy),"|",e.cellsize);
      TQapGameV2::qap_text::draw(qDev,vec2d(e.x+csx*(pos.x+0.5),pos.y*-e.dy),"|",e.cellsize);
      //TQapGameV2::qap_text::draw(qDev,vec2d(e.x,y-dy),IToS(line_id)+","+IToS(pos_id),e.cellsize);
      msg="x:"+IToS(pos.x)+"   y:"+IToS(pos.y);
    }
    e.counter++;
  }
  static void upd(string&buffer,QapKeyboard&kb,t_editor_v0&e,vec2d mpos,real&cam_pos_y){
    bool ctrl=kb.Down(VK_CONTROL);
    bool shift=kb.Down(VK_SHIFT);
    bool shif_or_mbleft=shift||kb.Down(mbLeft);
    //#define COMMIT(FUNC,PARAMS)e.FUNC PARAMS;
    #define COMMIT(FUNC,PARAMS)e.commit(t_cmd::t_##FUNC PARAMS);
    if(kb.Down(mbLeft)){
      bool click=kb.OnDown(mbLeft);
      COMMIT(mousemove,(mpos,shift,click));
    }
    if(kb.OnDown(VK_END)) {e.commit(t_cmd::t_goend (shif_or_mbleft,ctrl),cam_pos_y);}
    if(kb.OnDown(VK_HOME)){e.commit(t_cmd::t_gohome(shif_or_mbleft,ctrl),cam_pos_y);}
    if(!ctrl){
      if(kb.News){
        COMMIT(putchar,(kb.LastChar,shift));
      }
      if(kb.OnDown(VK_DELETE)){
        COMMIT(delcmd,());
      }
    }
    if(ctrl){
      if(kb.OnDown('T')){
        string diff;
        {
          auto p=e.split_by_caret(e.text,e.caret);
          if(p.a.size()&&p.a.back()!='\n')diff+="\n";
          diff+="---\n"+local_cur_date_str_v4()+"\n";
        }        
        COMMIT(putstr,(diff));
      }
      if(kb.OnDown('R')){
        COMMIT(putstr,(local_cur_date_str_v4()));
      }
      if(kb.OnDown('X')){
        e.commit(t_cmd::t_cutstr(),buffer);
        //COMMIT(cutstr,(buffer));
      }
      if(kb.OnDown('C')){
        e.commit(t_cmd::t_copysel(),buffer);
        //COMMIT(copysel,(buffer));
      }
      if(kb.OnDown('V')){
        COMMIT(putbuf,(buffer));
      }
      if(kb.OnDown('A')){
        COMMIT(select_all,());
      }
      if(kb.OnDown('Z')&&!shift){
        e.undo();
        e.counter=0;
      }
      if(kb.OnDown('Y')||(shift&&kb.OnDown('Z'))){
        e.redo();
        e.counter=0;
      }
    }
    if(kb.OnDown(VK_LEFT )){COMMIT(cmd_go_dir,(-1,0,ctrl,shif_or_mbleft));}
    if(kb.OnDown(VK_RIGHT)){COMMIT(cmd_go_dir,(+1,0,ctrl,shif_or_mbleft));}
    if(kb.OnDown(VK_UP   )){COMMIT(cmd_go_dir,(0,-1,ctrl,shif_or_mbleft));}
    if(kb.OnDown(VK_DOWN )){COMMIT(cmd_go_dir,(0,+1,ctrl,shif_or_mbleft));}
    
    #undef COMMIT

    return;
  }
  static bool check_caret(t_editor_v0&e){
    if(e.caret.x<0||e.caret.y<0)return false;
    if(e.caret.y>=e.arr.size())return false;
    if(e.caret.x>=e.arr[e.caret.x].size())return false;
  }
  static void insert_timestamp_v4a(t_editor_v0&e,string comment){
    string diff;
    if(e.text.size()&&e.text.back()!='\n'){diff+="\n";/*e.caret.y++;*/}
    diff+="---\n"+local_cur_date_str_v4()+comment+"\n";
    e.text+=diff;
    //e.caret.x=0;
    //e.caret.y+=2;
    e.counter=0;
  }
  t_editor_v0&ed(const std::string_view&name){
    for(auto&ex:tabs)if(ex.name==name)return ex.editor;
    auto&b=qap_add_back(tabs);
    b.name=name;
    return b.editor;
  }
  t_tab*get_tab(const std::string_view&name){
    for(auto&ex:tabs)if(ex.name==name)return &ex;
    return nullptr;
  }
  //t_val open(const string&tab_name){
  //
  //}
  void upd_tns(const QapKeyboard&kb){
    bool ctrl=kb.Down(VK_CONTROL);
    if(ctrl&&kb.OnDown(VK_TAB))if(tns.stack.size()){
      if(tns.id<0)tns.id=int(tns.stack.size())-1;
      tns.id--;
      if(tns.id<0)tns.id=int(tns.stack.size())-1;
    }
    if(kb.OnUp(VK_CONTROL))if(qap_check_id(tns.stack,tns.id)){
      set_tab_name(tns.stack[tns.id]);
      tns.id=-1;
    }
    if(ctrl&&kb.OnDown(VK_ESCAPE)){
      tns.id=-1;
    }
  }
  void set_tab_name(string next){
    cleanif(tns.stack,[&](const string&s){return s==next;});
    tns.stack.push_back(next);
    tab_name=next;
  }
  void set_tab_name(const str_v&next){return set_tab_name(string(next));}
  template<int N>void set_tab_name(const char(&next)[N]){return set_tab_name(string(next));}
};

class TGame:public TQapGameV2{
public:
  #include "cam_code.inl"
public:
  #define DEF_PRO_CLASSNAME()TGame
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(bool,need_init,true)\
  ADD(int,global_tick_counter,0)\
  ADD(t_world,w,$)\
  ADD(string,new_file,$)\
  //===
  #include "defprovar.inl"
  //===
public:
  TGameVM gvm;
public:
  ~TGame(){on_free();}
  static string game_bin(){return "game"+IToS(sizeof(TGame))+".v2.bin";}
  static string editor_txt(){return "editor_v0.txt";}
  void sys_load(){
    //QapLoadFromStrWithSizeOfType(*this,file_get_contents("game1400.bin"));
    QapLoadFromStrWithSizeOfType(*this,file_get_contents(game_bin()));
    //QapLoadFromStrWithSizeOfType(w.tabs,file_get_contents("tabs2.bin"));
    if(w.tabs.empty())w.ed("ed");
    if(auto*ptab=w.get_tab("ed")){
      auto&ed=ptab->editor;
      ed.text=file_get_contents(editor_txt());
      w.insert_timestamp_v4a(ed," // app started");
    }
    w.insert_timestamp_v4a(w.ed("global_tick_counter")," // global_tick_counter = "+IToS(global_tick_counter));
    //file_put_contents("tabs2.bin",QapSaveToStrWithSizeOfType(w.tabs));
  }
  void sys_save(){
    if(auto*ptab=w.get_tab("ed")){
      auto&ed=ptab->editor;
      w.insert_timestamp_v4a(ed," // app finished");
      file_put_contents(editor_txt(),ed.text);
    }
    if(auto*ptab=w.get_tab("inp")){
      auto&ed=ptab->editor;
      file_put_contents_v2("inp.nums.hpp",ed.text);
    }
    file_put_contents(game_bin(),QapSaveToStrWithSizeOfType(*this));
  }
  void kb_locale_hack(){
    auto cur=GetKeyboardLayout(0);
    if((HKL)0x4190419==cur)return;
    //LoadKeyboardLayout((char*)0x4190419,KLF_ACTIVATE);
    PostMessage(win.Form.WinPair.hWnd,WM_INPUTLANGCHANGEREQUEST,0,0);
  }
  void init_fonts()override{InitFonts(win.Form.WinPair.hWnd,qDev,D9Dev);}
  void free_fonts()override{
    auto unmount=[](QapTex::TDynamicResource&res){
      if(res.pDev)res.pDev->Resources.UnReg(&res);
      res.pDev=nullptr;
    };
    BlurFontTex.Free();
    NormFontTex.Free();
    unmount(BlurFontTex.DynRes);
    unmount(NormFontTex.DynRes);
  }
  void on_init(){need_init=false;init_fonts();set_to_def();kb_locale_hack();sys_load();need_init=false;}
  void on_free(){sys_save();}
  void set_to_def()
  {
    static bool need_srand=true;if(need_srand){srand(1*time(0));need_srand=false;}
    w=t_world();
  }
public:
  static bool inv(bool&ref){ref=!ref;return ref;}
  vec2d s2w(const t_cam&cam,const vec2d&pos){
    return t_offcentric_scope::screen_to_world(viewport,pos,cam.pos,cam.dir,cam.scale,cam.offcentric);
  }
  vec2d w2s(const t_cam&cam,const vec2d&pos){
    return t_offcentric_scope::make_xf(viewport,cam.pos,cam.dir,cam.scale,cam.offcentric)*pos;
  }
  vec2d s2w_v(const t_cam&cam,const vec2d&v){
    return t_offcentric_scope::screen_to_world(viewport,v,vec2d(0,0),cam.dir,cam.scale,cam.offcentric);
  }
  vec2d w2s_v(const t_cam&cam,const vec2d&v){
    return t_offcentric_scope::make_xf(viewport,vec2d(0,0),cam.dir,cam.scale,cam.offcentric)*v;
  }

  void scale_and_drag_algo(t_cam&cam,const QapKeyboard&kb){
    auto&mpos=kb.mpos;
    auto zK=1.5;
    if(kb.Down(VK_CONTROL)){
      if(kb.zDelta>0){auto wp=s2w(cam,mpos);cam.scale*=zK;cam.pos+=(-s2w(cam,mpos)+wp);}
      if(kb.zDelta<0){auto wp=s2w(cam,mpos);cam.scale/=zK;cam.pos+=(-s2w(cam,mpos)+wp);}
    }else{
      if(kb.zDelta>0){cam.pos.y+=kb.zDelta;}
      if(kb.zDelta<0){cam.pos.y+=kb.zDelta;}
    }
    
    static vec2d drag_wp;
    if(kb.OnDown(mbRight)){drag_wp=s2w(cam,mpos);}
    if(kb.Down(mbRight)){
      cam.pos+=(-s2w(cam,mpos)+drag_wp);
    }
  }
public:
  int simspd=1;
  t_editor_v0&get_ed(){
    return w.ed(w.tab_name);
  }
  //QapColor old_color;
  QapKeyboard gvm_kb;
  void DoPreMove()
  {
    //Sleep(32);
    if(need_init)on_init();
    global_tick_counter++;
    if(gvm.enabled){
      DevClear2DColor=0xffffffff;
      bool exit=false;
      //kb.Sync();
      gvm_kb.apply_log(win.kb_log);
      for(auto&ex:win.kb_log){
        auto&kb=(QapKeyboard&)ex;
        if(kb.Down[VK_F1]){
          gvm.enabled=false;
        }
        if(kb.OnDown(VK_ESCAPE))win.Close();
      }
      win.kb_log.clear();
      if(!exit&&gvm.enabled){
        gvm.viewport=viewport;
        //auto&pp=qDev.DynRes.pDev->PresParams.pp;
        //auto mpos_v2=g_need_delta?vec2i(mpos.x-pp.BackBufferWidth/2,mpos.y-pp.BackBufferHeight/2):mpos;
        return gpMouseVM->DoPreMove(gvm,win.zDelta,gvm_kb);
        //return gvm.DoPreMove(mpos_v2,win.zDelta,gvm_kb);
      }
      DevClear2DColor=BACK_COLOR;
    }else DevClear2DColor=BACK_COLOR;
    gpMouseVM->Shutdown();
    if(!is_cursor_shown()){
      ShowCursor(TRUE);
    }
    size_t INS_PER_FRAME=(40*1000*1000)/64;
    auto read_tab_name_from_tab=[&](const str_v&str,auto&&cb){
      auto&e=w.ed(str);
      if(e.text.size())if(e.text.find('\n')==string::npos)if(e.text.size()<=tab_name_size_limit){
        cb(e.text);
        return true;
      }
      //return "";
      return false;
    };
    auto&game=*this;
    auto runcmd=[&](string&s,const string&cmd){
      auto cap=run_cmd_capture(cmd);
      if((cmd.substr(0,2)=="  ")){
        cap=convert_cp(cap,CP_UTF8,CP_ACP);
      }else if((cmd.substr(0,1)==" ")){
        cap=convert_cp(cap,CP_OEMCP,CP_ACP);
      }
      s+=cap;
      s+="\n---\n"+local_cur_date_str_v4()+"\n";
    };
    if(g_build_thread_runned||g_build_thread_done)if(auto*ptab=w.get_tab("g_build_thread")){
      std::lock_guard<std::mutex> lock{g_build_thread_mtx};
      ptab->editor.text=convert_cp(g_build_thread_buff,CP_OEMCP,CP_ACP);
    }
    /*if(g_build_thread_done){
      g_build_thread_done=false;
      if(w.tab_name=="system"){
        auto*pinp=w.get_tab(w.tab_name);
        std::wstring exe=get_exe();
        string new_exe= ... тут надо увеличить версию на еденицу вверх тоесть чтобы было QapShellV25.exe -> QapShellV26.exe ...
        runcmd(pinp->editor.text," copy "+wstring2string(exe)+" "+new_exe);
        restart_self(win.Form.WinPair.hWnd,new_exe);
      }
    }*/
    auto run_restart_self=[&](string&out){
      std::wstring exe = get_exe();
      std::wstring new_exe_w = inc_exe_version(exe);
      auto e0=wstring2string(exe);
      //auto e1=wstring2string(new_exe_w);
      if(file_get_contents(e0)==file_get_contents("QapShell.exe"))return;
      if (new_exe_w == exe) {
        out += "\nerror: cannot increment version in exe name: "
                    + wstring2string(exe) + "\n";
        return;
      }
      out+="\n---\n"+local_cur_date_str_v4()+"\n";
      if (!CopyFileW(L"QapShell.exe", new_exe_w.c_str(), FALSE)) {
        out += "\nerror: CopyFile failed: "
                    + std::to_string(GetLastError()) + "\n";
        return;
      }
      out += "\nrestart_self:\n" + wstring2string(exe)
                  + "\nvvv\n" + wstring2string(new_exe_w) + "\n";
      out+="\n---\n"+local_cur_date_str_v4()+"\n";

      restart_self(win.Form.WinPair.hWnd, new_exe_w);
    };
    if (g_build_thread_done)do{
      g_build_thread_done = false;
      if (w.tab_name == "system"||w.tab_name == "g_build_thread") {
        auto*pinp=w.get_tab(w.tab_name);
        run_restart_self(pinp->editor.text);
      }
    }while(false);
    auto kb_handler=[&](auto&kb)
    {
      auto bind=[&](auto key,const str_v&key_name,const str_v&def,bool ctrl=false){
        if(ctrl&&!kb.Down(VK_CONTROL))return;
        if(!kb.OnDown(key))return;
        if(!read_tab_name_from_tab(key_name,[&](const str_v&tn){
          w.set_tab_name(tn);
        })){
          w.set_tab_name(def);
        }
      };

      const bool ctrl=kb.Down(VK_CONTROL);
      const bool shift=kb.Down(VK_SHIFT);
      if(!ctrl)
      {
        if(kb.OnDown(VK_ESCAPE))win.Close();
        if(kb.OnDown(VK_F1))w.set_tab_name("ed");
        //if(kb.OnDown(VK_F7))ShowWindow(GetConsoleWindow(),SW_HIDE);
        //if(kb.OnDown(VK_F8))ShowWindow(GetConsoleWindow(),SW_SHOW);
        if(kb.OnDown(VK_F12)){
          w.set_tab_name("tabs");
          auto&ed=get_ed();
          string out;
          for(auto&ex:w.tabs)out+=ex.name+"\n";
          out.pop_back();
          ed.text=out;
        }
        if(kb.OnDown(VK_F11)){
          w.set_tab_name("tab_name");
        }
        bind(VK_F2,"F2","t");
        bind(VK_F3,"F3","inp");
        bind(VK_F4,"F4","out0");
       // bind(VK_F6,"F6","r");
        bind(VK_F10,"F10","stderr");
        if(kb.OnDown(VK_F9)){
          read_tab_name_from_tab("tab_name",[&](const str_v&tn){
            w.set_tab_name(tn);
          });
        }
      }
      if(ctrl&&kb.OnDown(VK_F8)){
        auto&s=get_ed().text;
        s=join(split(s,"\r"),"");
      }
      if(ctrl&&kb.OnDown(VK_F7)){
        auto&e=get_ed();
        auto str=join(split(string(e.get_seltext()),"\\"),"/");
        e.putstr(str);
      }
      if(ctrl&&kb.OnDown(VK_F5)){
        w.eh_state=t_eh_state();
      }
      if(!ctrl&&kb.OnDown(VK_F6)){
         if(!g_vm_done)gvm.enabled=true;
      }
      auto on_f5=kb.OnDown(VK_F5);
      auto on_f7=kb.OnDown(VK_F7);
      if(!ctrl&&(on_f5||on_f7))do{
        if(w.tab_name=="system"&&on_f5){
          auto*psrc=w.get_tab(w.tab_name);
          auto&s=psrc->editor.text;auto ed_pos=psrc->editor.get_pos(s,psrc->editor.caret);
          auto m=get_last_message(ed_pos>=0&&ed_pos<s.size()?s.substr(ed_pos):s);
          if(m.body.size()&&m.body[0]=='>'&&m.body.find('\n')==string::npos){
            s+="\n---\n"+local_cur_date_str_v4()+" // system\n";
            auto cmd=m.body.substr(1);
            // ">: node build_and_run.js %PID%"
            if(bool for_rebuild=cmd.size()>1&&cmd[0]==':'){
              if(cmd==":rebuild"){
                if(!try_start_build()){
                  s+="error: build_thread already runned";
                  break;
                }
                HWND hwnd = win.Form.WinPair.hWnd;
                std::wstring cmd = L"msbuild ../QapShell.sln /p:Configuration=Release";
                std::thread t([hwnd, cmd](){ build_thread(cmd, hwnd); });
                t.detach();
                s+="build_thread runned...\n";
                break;
              }
              if(cmd==":restart"){
                run_restart_self(psrc->editor.text);
                break;
              }
              cmd=join(split(cmd.substr(1),"%PID%"),to_string(GetCurrentProcessId()));
              cmd=join(split(cmd,"%HWND%"),to_string((size_t)(void*)win.Form.WinPair.hWnd));
            }
            runcmd(s,cmd);
          }
          break;
        }
        QapClock f5_clock;
        w.ed("out0");w.ed("out_asmlike");w.ed("out_iasm");w.ed("out_iasm_Od");
        bool fail=false;
        string inp_body;t_tab*pit=nullptr;t_tab*pot=nullptr;
        auto*psrc=w.get_tab("inp");string cpplike;
        auto*pout=w.get_tab("out0");
        t_qap_run_v3_visitor qrv;
        auto*pcur=w.get_tab(w.tab_name);
        if(w.tab_name.substr(0,3)=="qap"){
          auto&s=pcur->editor.text;auto ed_pos=pcur->editor.get_pos(s,pcur->editor.caret);
          auto m=get_last_message(ed_pos>=0&&ed_pos<s.size()?s.substr(0,ed_pos):s);
          if(m.body.empty())break;
          TAutoPtr<t_qap_run_v3> qr;
          auto r=load_obj_full_v2(qr,m.body);
          if(!r.ok){
            pout->editor.text="load_obj_full_v2 for t_qap_run_v3 failed with:\n"+r.msg;
            w.set_tab_name("out0");
            break;
          }
          qrv.Do(qr);
          qrv.calc_errors();
          if(qrv.err.size()){
            pout->editor.text="t_qap_run_v3 say:\n"+qrv.err;
            w.set_tab_name("out0");
            break;
          }
          /*
            string epilogue_tn;
            string clfrom_tn;
            string cpplike;
            string out_tn;
            string inp_body;
            string from_tn;
            string args;
            если out_tn не установлен что делать-то?
            получаетс€ € должен запускать код в любом случии в это ветке в блокирующем режиме?
            и если out_tn не установлен то всегда добавл€ть вывод в конец текущего таба?
            но как тогда юзер не сможет его игнорить и это правильно.
          */
          string epilogue;
          if(qrv.epilogue_from_tab_name.size())if(auto*ptab=w.get_tab(qrv.epilogue_from_tab_name)){
            epilogue=ptab->editor.text;
          }
          if(qrv.cpplike.size())cpplike=qrv.cpplike;
          if(qrv.cpplike_from_tab_name.size())if(auto*ptab=w.get_tab(qrv.cpplike_from_tab_name)){
            cpplike=ptab->editor.text;
          }
          if(!qrv.cpplike_from_file_system.empty()){
            cpplike=file_get_contents(qrv.cpplike_from_file_system);
            if(cpplike.empty()){
              pout->editor.text="file not found or empty with name:\n"+qrv.cpplike_from_file_system;
              w.set_tab_name("out0");
              break;
            }
          }
          if(cpplike.empty())break;
          if(epilogue.size()){
            static string n="<<<...epilogue...>>>";
            auto arr=split(cpplike,n);
            if(arr.size()>1){
              auto a0=arr[0];
              QapPopFront(arr);
              cpplike=a0+epilogue+join(arr,n);
            }
          }
          inp_body=qrv.inp_body;
          if(!qrv.inp_from_file_system.empty()){
            inp_body=file_get_contents(qrv.inp_from_file_system);
          }
          if(!qrv.inp_from_tab_name.empty()){
            pit=w.get_tab(qrv.inp_from_tab_name);
            if(pit){
              inp_body.clear();
            }else{
              pout->editor.text="inp_from_tab_name not found with name:\n"+qrv.inp_from_tab_name;
              w.set_tab_name("out0");
              break;
            }
          }
          if(!qrv.out_to_tab_name.empty()){
            if(pot=w.get_tab(qrv.out_to_tab_name)){
              //pout=pot;
            }else{
              pout->editor.text="out_tab_name not found with name:\n"+qrv.out_to_tab_name;
              w.set_tab_name("out0");
              break;
            }
          }else{
            pot=pcur;
          }
          // TODO: use args
        }
        auto*pasm=w.get_tab("out_asmlike");
        auto*piasm=w.get_tab("out_iasm");
        auto*piasm_Od=w.get_tab("out_iasm_Od");
        //auto*pout=w.get_tab("out0");
        string cpplike_ms,asmlike_ms;
        if(pout&&psrc){
          QapClock clock;
          auto text=cpplike.size()?cpplike:psrc->editor.text;
          TAutoPtr<t_simple_stat_lex::t_block_stat> block;
          auto r=load_obj_full_v2(block,text);
          if(!r.ok){
            text=r.msg;
            fail=true;
            goto end;
          }else{
            //auto s=QapPublicUberFullSaverProtoToStr(Env,QapRawUberObject(block));
            auto&a0=block->body.arr[0];
            auto*p=a0.get();
            t_core core;
            core.src_code=text;
            core.use(block);
            text=core.top.out;
            cpplike_ms="// CppLike::V3::done in :"+FToS(clock.MS())+" ms";
            //text=join(split("\1"+text,"\1{"),"{ "+cpplike_ms);
            clock.Start();
          }
          while(!text.empty()&&text.back()=='\n')text.pop_back();
          pasm->editor.text=text;
          {
            TAutoPtr<t_asmcpplike2016> tree;
            auto r=load_obj_full_v2(tree,text);
            if(!r.ok){
              text=r.msg+"\n//asmlike:\n"+text;
              fail=true;
              goto end;
            }else{
              //auto s=QapPublicUberFullSaverProtoToStr(Env,QapRawUberObject(block));
              //auto&a0=block.body.arr[0];
              //auto*p=a0.get();
              t_asm_core core;
              #define F(CODE)core.emit(#CODE)
              F(jmp("begin"););
              core.cl_code=text;
              core.use(tree);
              F(label("begin");{VAR("int",var_eax);pushlea(var_eax);push(ecx);call("func_main(int)");add(esp,2);mov(eax,var_eax);}mov(err,1););
              #undef F
              auto out=join(core.out,"\n");
              asmlike_ms="// AsmLike::done in :"+FToS(clock.MS())+" ms";
              piasm->editor.text=out;
              clock.Start();
              auto&cs2=(t_asm_core_stage2&)core;cs2.update_cmds();
              if(bool inc_dec_optimizer=true)
              {
                vector<string>&lines=core.out;
                // в lines - ровно одна инструкци€ на элемент вектора без пробелов и комментариев. метки/прыжки - строковые и поэтому не сьедут.
                // тут надо оптимизировать серии из "inc(esp);" "dec(esp);" "add(esp,x);" "sub(esp,x);" в одну результирующую инструкцию
                piasm_Od->editor.text=out;
                cs2.esp_opt2(lines);
                cs2.optimiz_get_ecx(lines);
                cs2.esp_opt2(lines);
                cs2.update_labels();
                out=join(core.out,"\n");
                piasm->editor.text=out;
              }
              for(int i=0;i<core.out.size();i++){
                auto&ex=core.out[i];
                TAutoPtr<t_asm_core::t_cmd_stat> obj;
                auto r=load_obj_full_v2(obj,ex);
                if(!r.ok){
                  text=r.msg+"\ninternal asm transform failed at line "+IToS(i)+". internal asm:"+out+"\n//asmlike:\n"+text;
                  fail=true;
                  break;
                }
                cs2.src_line=ex;
                cs2.use(*obj.get());
                if(cs2.fails.size()){
                  text="asm_core_stage2::fails:"+cs2.fails+"\ninternal asm transform failed at line "+IToS(i)+". internal asm:"+out+"\n//asmlike:\n"+text;
                  fail=true;
                  break;
                }
              }
              if(!fail){
                auto lines=join(core.lines,"\n");
                //auto cmds_types=join(core.cmds_types,"\n");
                text="/* "+cpplike_ms+" -> "+asmlike_ms+" -> // mashkod::done in :"+FToS(clock.MS())+" ms\n"+lines+"\n*/\n"+out;
              }
            }
          }
          end:
          pout->editor.text=text;
          if(!fail&&on_f5){
            gvm={};
            gvm.vm_stdout.clear();gvm.vm_stdin_pos=0;g_vm_mode="geom2i";g_SceneHost={};
            gvm.enabled=true;g_vm_done=false;
            gvm.mashkod=text;
            gvm.vm_stdinp=pit?pit->editor.text:inp_body;
            bool gui=qrv.out_to_file_system.empty()&&!pot;
            if(!gui&&qrv.app_mode=="log"){
              //if(!qrv.out_to_file_system.empty())pot=nullptr;
              gvm.set_to_def();
              gvm.enabled=false;
              g_vm_mode=qrv.app_mode;
              if(pot&&qrv.append.empty())pot->editor.text.clear();
              bool need_tss=qrv.with_tss.size();bool need_tss_at_cur=pcur&&qrv.nots.empty()&&pcur!=pot;
              if(need_tss&&pot)pot->editor.text+="\n---\n"+local_cur_date_str_v4()+" // qap_run_v3\n";
              if(need_tss_at_cur)pcur->editor.text+="\n---\n"+local_cur_date_str_v4()+" // qap_run_v3\n";
              gvm.vm_step(mpos,win.zDelta,gvm_kb,'O');g_vm_done=true;
              if(need_tss_at_cur)pcur->editor.text+="\n---\n"+local_cur_date_str_v4()+" // "+FToS(f5_clock.MS())+" ms\n";
              if(pot){
                auto part=need_tss?"\n---\n"+local_cur_date_str_v4()+" // "+FToS(f5_clock.MS())+" ms\n":"";
                pot->editor.text+=string(qrv.out_to_tab_name.size()?gvm.vm_stdout:"")+part;
              }
              if(!qrv.out_to_file_system.empty()){
                file_put_contents(qrv.out_to_file_system,gvm.vm_stdout);
              }
            }else if(qrv.app_mode=="geom2i"||qrv.app_mode=="geom3f"){
              g_vm_mode=qrv.app_mode;
              if(pot)pot->editor.text+="\n---\n"+local_cur_date_str_v4()+" // qap_run_v3\n";
            }
          }else if(on_f5){w.set_tab_name("out0");}else if(on_f7){
            if(pcur)pcur->editor.text+="\n---\n"+local_cur_date_str_v4()+" // qap_run_v3::cl "+FToS(f5_clock.MS())+" ms\n";
          }
        }
      }while(false);

      if(shift&&ctrl&&kb.OnDown('O')){
        auto&e=get_ed();
        auto*ptab=w.get_tab(e.get_seltext());
        if(ptab)w.set_tab_name(ptab->name);
      }

      if(ctrl){
        for(int i=0;i<=9;i++)if(kb.OnDown('0'+i))w.set_tab_name(IToS(i));
      }else{
        for(int i=0;i<=9;i++)if(kb.OnDown('0'+i))simspd=i;
      }
      struct t_cur_pair{
        t_editor_v0&e;
        t_cam&cam;
      };
      auto&ed=get_ed();
      auto&cam=ed.cam;
      w.upd(w.buffer,kb,ed,s2w(cam,mpos),cam.pos.y);
      if(ctrl){
        if(kb.Down(VK_ADD)){cam.scale*=1.01;}
        if(kb.Down(VK_SUBTRACT)){cam.scale/=1.01;}
        if(kb.Down(VK_DIVIDE)){cam.scale=1;}
        if(kb.OnDown(VK_MULTIPLY)){cam.scale*=0.5;}
      }
      if(shift&&kb.OnDown(VK_DIVIDE)){cam.pos=vec2d_zero;cam.scale=1;}
      scale_and_drag_algo(cam,kb);
      if(!ctrl){
        if(kb.OnDown(VK_PRIOR))cam.pos.y+=(viewport.size.y-64);
        if(kb.OnDown(VK_NEXT)) cam.pos.y-=(viewport.size.y-64);
      }
      w.upd_tns(kb);
      //
    };
    if(!win.kb_log.empty()){
      for(auto&ex:win.kb_log){
        auto&kb=(QapKeyboard&)ex;
        kb_handler(kb);
      }
      win.kb_log.clear();
    }else{
      kb_handler(kb);
    }
    auto&INS_PER_FRAME_text=w.ed("INS_PER_FRAME").text;
    if(INS_PER_FRAME_text.empty())INS_PER_FRAME_text=IToS(INS_PER_FRAME);
    read_tab_name_from_tab("INS_PER_FRAME",[&](const str_v&tn){
      INS_PER_FRAME=std::stoll(string(tn));
    });
  }
  void DoPreDraw()
  {
    if(gvm.enabled){
      gvm.viewport=viewport;
      return gvm.DoPreDraw(mpos,win.zDelta,gvm_kb,qDev);
    }
    NormFontTex.Bind(0);
    //qDev.SetColor(FONT_COLOR);
    //DrawQapText(qDev,NormFont,0.5,0.5,"FIRST text from DrawQapText in ^2QapShell");
    //qDev.BindTex(0,nullptr);
    qDev.SetColor(FONT_COLOR);
    auto cs=win.GetClientSize();
    string msg="";
    {
      QapDev::BatchScope Scope(qDev);
      auto&ed=w.ed(w.tab_name);
      auto&cam=ed.cam;
      OFFCENTRIC_SCOPE_IMPL(cam);
      qDev.color=FONT_COLOR;
      auto yend=s2w(cam,vec2d(0,viewport.size.y*-0.5)).y;
      auto ybeg=s2w(cam,vec2d(0,viewport.size.y*+0.5)).y;

      for(auto&ex:w.tabs){
        if(ex.name.size()>tab_name_size_limit){
          ex.name="name_to_long_bro"+IToS(&ex-w.tabs.data());
        }
      }
      if(bool need_draw_img=w.tab_name.find("img://")==0){
        auto&s=ed.text;int x=0;int y=0;
        for(int i=0;i<s.size();i++){
          if(s[i]=='\n'){x=0;y++;continue;}
          qDev.color=s[i]=='0'?0xFF000000:0xFFffFFff;
          qDev.DrawQuad(vec2d(x,-y)*8,8,8);
          x++;
        }      
      }else{
        w.draw(qDev,ed,ybeg+32,yend,s2w(cam,mpos),msg);
      }
    }
    if(bool need_draw_list_of_opened_tabs=qap_check_id(w.tns.stack,w.tns.id)){
      auto&arr=w.tns.stack;
      for(int i=0;i<arr.size();i++){
        auto id=int(arr.size())-1-i;
        bool ok=id==w.tns.id;
        qDev.color=!ok?0xffAAAAAA:0xffFFFFAA;
        qap_text::draw(qDev,viewport.get_left_top()+vec2d(+16,-64*6-i*20),(ok?"-> ":"   ")+arr[id],16);
      }
    }
    QapDev::BatchScope Scope(qDev);
    qDev.BindTex(0,nullptr);
    if(bool need_draw_points=true)
    {
      QapColor colors[]={
        0xffff0000,
        0xff00ff00,
        0xff0000ff,
        0xff00ffff,
        0xffff00ff,
        0xffffff00,
        0xff0088ff,
        0xff8800ff,
        0xff88ff00,
        0xff00ff88,
        0xffff0088,
        0xffff8800,
      };
    }
    qDev.color=FONT_COLOR;
    qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-32),w.tab_name);
    if(msg.size())qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64),msg);
    qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64*2),"global_tick_counter = "+IToS(global_tick_counter),16);
    BuildMetric last;
    {
      std::lock_guard<std::mutex> lock(g_metrics_mtx);
      if(g_metrics.size())last=g_metrics.back();
    }
    if(last.workingSet){
      qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64*3),"cl_tool = "+wstring2string(last.name),16);
      qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64*4),"privateBytes = "+IToS(last.privateBytes),16);
      qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64*5),"workingSet = "+IToS(last.workingSet),16);
      qap_text::draw(qDev,viewport.get_left_top()+vec2d(+32,-64*6),"cpuTime = "+IToS(last.cpuTime),16);
    }
    DrawDownedKeys();
  }
  //TEnvRTTI Env;
};
struct t_ho{
  string t=local_cur_date_str_v4();
  string s=TD3DGameBox::qpc_stamp::get();
};
t_ho timestamp0;
t_ho timestamp1;

#include "../Sgon/main2.inl"

struct t_time_scope{
  t_time_scope(){string  ts=__TIME__; ts+=" "; ts+=__DATE__;std::cerr<<"build at '"<<ts<<"'\n---\n"+local_cur_date_str_v4()<<std::endl;}
 ~t_time_scope(){std::cerr<<"\n---\n"<<local_cur_date_str_v4()<<std::endl;}
};

int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow)
{
  t_time_scope ts;
  TMessageBoxCaller::Get()=MegaMessageBox;
  //auto&comp_unit_man=TCompileUnitMan::get_man();
  //string unit_name=comp_unit_man.arr[0]->get_filename();
  timestamp1=t_ho();
  GlobalEnv global_env(hInstance,hPrevInstance,lpCmdLine,nCmdShow);
  //TStdAllocator MA;
  TGame builder;
  //auto&Env=builder.Env;
  //Env.Arr.reserve(1024*4);
  //Env.Alloc=&MA;
  //Env.OwnerEnv=&Env;
  //Sys$$2<TType>::GetRTTI(Env);
  //Sys$$2<TMsgBox>::GetRTTI(Env);
  //Sys$$2<TMsgBoxToolFunc>::GetRTTI(Env);
  //UberInfoBox("Hi","Message from QapShell");
  builder.DevClear2DColor=BACK_COLOR;
  builder.SleepMs=0;
  builder.DoNice();
}


void hm(){
  ShowWindow(GetConsoleWindow(),SW_HIDE);
  WinMain(GetModuleHandle(NULL),0,GetCommandLineA(),SW_SHOW);
}

void std_queue_save_test(){
  std::queue<int> q,q2;
  q.push(10);q.push(20);q.push(30);q.push(40);
  auto s=QapSaveToStr(q);
  QapLoadFromStr(q2,s);
  int ggr=1;
}

int main(int argc,char**argv)
{
  //t_world_v2_save_test();
  //std_queue_save_test();
  //printf("%i\n",'t');
  static_assert('@' == 64,"@ hm?");
  static_assert('t' == 116,"t hm?");
  string msg;
  #define F(EXPR)msg+=#EXPR" // "+to_str(EXPR)+"\n";
/*  F(S2V("vm.stop"));
  F(S2V("vm.recv"));
  F(S2V("vm.send"));
  F(S2V("vm.n"));
  F(S2V("mktoken"));
  F(S2V("spawn"));
  F(S2V("mktab"));
  F(S2V("opentab"));
  F(S2V("readtab"));
  F(S2V("writetab"));
  F(S2V("seektab"));
  F('stop');
  F('quit');
  F('nums');
  F('br()');
  F('out0');
  F('getc');
  F('open');
  F('read');*/
  #undef F
  // S2V("vm.stop") // 31647743330905462
  // S2V("vm.recv") // 33323334610349430
  // S2V("vm.send") // 28268879674240374
  // S2V("vm.n") // 1848536438
  // S2V("mktoken") // 31073759543978861
  // S2V("spawn") // 474449277043
  // S2V("mktab") // 422541814637
  // S2V("opentab") // 27691700413886575
  // S2V("readtab") // 27691700245849458
  // S2V("writetab") // 7089075267551457911
  // S2V("seektab") // 27691700363552115
  // 'stop' // 1937010544
  // 'quit' // 1903520116
  // 'nums' // 1853189491
  // 'br()' // 1651648553
  // 'out0' // 1869968432
  // 'getc' // 1734702179
  // 'open' // 1869636974
  // 'read' // 1919246692

  int gg=1;  
  FREQ_INIT();
  if(argc==1){
    hm();
  }else{
    t_app app;
    int gg=1;
  }
  return 0;
}