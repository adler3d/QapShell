#ifndef DEF_BUILD_MICRO
//#include "QapLite.h"
//#include "TQapGameV2.inl"
#include <memory>
#include <iostream>
#include <fcntl.h>
#include <io.h>
using std::unique_ptr;
#endif
//#include "get_cpu_speed.cpp"
//=====>>>>>main
#ifndef DEF_BUILD_MICRO
  //  #define DEF_BUILD_MACRO
#endif
#ifdef DEF_BUILD_MACRO
  #include "../Macro/all.h"
#else

#define CL_WITHOUT_ASM_APP

static void pad_in_place(string&s,int pad_to){string h;h.resize(std::max<int>(0,pad_to-s.size()),' ');s=s+h;}
static void pad_bef_in_place(string&s,int pad_to){string h;h.resize(std::max<int>(0,pad_to-s.size()),' ');s=h+s;}
static string pad(string s,int pad_to){pad_in_place(s,pad_to);return s;}
static string pad_bef(string s,int pad_to){pad_bef_in_place(s,pad_to);return s;}
struct t_cmd{
  #define DEF_PRO_CLASSNAME()t_cmd
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,id,0)\
  ADD(int,dest,0)\
  ADD(int,a,0)\
  ADD(int,b,0)\
  //===
  #include "defprovar.inl"
  //===
  void set(int id,int dest=0,int a=0,int b=0){this->id=id;this->dest=dest;this->a=a;this->b=b;}
  t_cmd(int id,int dest=0,int a=0,int b=0){this->id=id;this->dest=dest;this->a=a;this->b=b;}
  t_cmd(t_cmd&)=default;
  t_cmd&operator=(const t_cmd&)=default;
  string to_source()const{
    return "arr.push_back(t_cmd("+to_nums()+"));";
  }
  string to_nums()const{
    vector<string> out;
    auto f=[&](int v){out.push_back(IToS(v));};
    f(id);f(dest);f(a);f(b);
    return join(out,",");
  }
  void from_nums(const string&s){
    auto arr=split(s,",");int i=0;
    auto f=[&](int&v){QapAssert(qap_check_id(arr,i));v=SToI(arr[i]);i++;};
    f(id);f(dest);f(a);f(b);
  }
};

#define CMD_LIKE_ADD(CMD,func)\
CMD(func(reg[dest],reg[a],reg[b]))\
CMD(func(reg[dest],reg[a],mem[b]))\
CMD(func(reg[dest],reg[a],raw[b]))\
CMD(func(reg[dest],mem[a],reg[b]))\
CMD(func(reg[dest],mem[a],mem[b]))\
CMD(func(reg[dest],mem[a],raw[b]))\
CMD(func(reg[dest],raw[a],reg[b]))\
CMD(func(reg[dest],raw[a],mem[b]))\
CMD(func(reg[dest],raw[a],raw[b]))\
CMD(func(mem[dest],reg[a],reg[b]))\
CMD(func(mem[dest],reg[a],mem[b]))\
CMD(func(mem[dest],reg[a],raw[b]))\
CMD(func(mem[dest],mem[a],reg[b]))\
CMD(func(mem[dest],mem[a],mem[b]))\
CMD(func(mem[dest],mem[a],raw[b]))\
CMD(func(mem[dest],raw[a],reg[b]))\
CMD(func(mem[dest],raw[a],mem[b]))\
CMD(func(mem[dest],raw[a],raw[b]))\
/* CMD_LIKE_ADD */

#define CMD_LIKE_MOV(CMD,func)\
CMD(func(reg[dest],reg[src]))\
CMD(func(reg[dest],mem[src]))\
CMD(func(reg[dest],raw[src]))\
CMD(func(mem[dest],reg[src]))\
CMD(func(mem[dest],mem[src]))\
CMD(func(mem[dest],raw[src]))\
CMD(func(raw[dest],reg[src]))\
CMD(func(raw[dest],mem[src]))\
CMD(func(raw[dest],raw[src]))\
\
CMD(func(ptr(dest),reg[src]))\
CMD(func(ptr(dest),mem[src]))\
CMD(func(ptr(dest),raw[src]))\
CMD(func(reg[dest],ptr(src)))\
CMD(func(mem[dest],ptr(src)))\
CMD(func(raw[dest],ptr(src)))\
\
CMD(func(ptr[reg[dest]+raw[a]],reg[b]))\
CMD(func(ptr[reg[dest]+raw[a]],mem[b]))\
CMD(func(ptr[reg[dest]+raw[a]],raw[b]))\
CMD(func(ptr[reg[dest]+raw[a]],ptr(b)))\
CMD(func(reg[dest],ptr[reg[a]+raw[b]]))\
CMD(func(mem[dest],ptr[reg[a]+raw[b]]))\
CMD(func(raw[dest],ptr[reg[a]+raw[b]]))\
CMD(func(ptr(dest),ptr[reg[a]+raw[b]]))\
/* CMD_LIKE_MOVPTR */

#define CMD_ONEPARAM_IS_OUT(CMD,func)\
CMD(func(reg[dest]))\
CMD(func(mem[dest]))\
\
CMD(func(ptr[reg[dest]+raw[a]]))\
/* CMD_ONEPARAM_IS_OUT */

#define CMD_ONEPARAM_IS_INP(CMD,func)\
CMD(func(reg[dest]))\
CMD(func(mem[dest]))\
CMD(func(raw[dest]))\
\
CMD(func(ptr[reg[dest]+raw[a]]))\
/* CMD_ONEPARAM_IS_INP */

#define CMD_ZERO(CMD,func)\
CMD(func())\
/* CMD_ZERO */

#define F_INC_DEC(F,CMD,PART)F(CMD,PART##_inc);F(CMD,PART##_dec);F(CMD,rep_##PART##_inc);F(CMD,rep_##PART##_dec);

#define CMDS_LIKE_ADD(CMD,F)\
F(CMD,hypot)\
F(CMD,add)\
F(CMD,sub)\
F(CMD,mul)\
F(CMD,div)\
F(CMD,mod)\
F(CMD,eq)\
F(CMD,neq)\
F(CMD,less)\
F(CMD,more)\
F(CMD,nless)\
F(CMD,nmore)\
F(CMD,or)\
F(CMD,and)\
F(CMD,bwxor)\
F(CMD,bwor)\
F(CMD,bwand)\
F(CMD,shr)\
F(CMD,shl)\
F(CMD,ushr)\
F(CMD,ushl)\
\
F(CMD,getbit)\
F(CMD,setbit)\
F(CMD,getbyte)\
F(CMD,setbyte)\
/* CMDS_LIKE_ADD */

#define CMDS_LIKE_MOV(CMD,F)\
F_INC_DEC(F,CMD,add_mulsd)\
F(CMD,jz)\
F(CMD,jnz)\
F(CMD,mov)\
F(CMD,not)\
F(CMD,inv)\
F(CMD,sqrt)\
CMDS_LIKE_ADD(CMD,F)\
/* CMDS_LIKE_MOV */

#define CMDS_ONEPARAM_IS_INP(CMD,F)\
F(CMD,memgetuaint)\
F(CMD,memsetuaint)\
F(CMD,memgetbyte)\
F(CMD,memsetbyte)\
F(CMD,jmp)\
F(CMD,call)\
F(CMD,push)\
F(CMD,loop)\
F_INC_DEC(F,CMD,addsd)\
F_INC_DEC(F,CMD,subsd)\
F_INC_DEC(F,CMD,mulsd)\
F_INC_DEC(F,CMD,divsd)\
F_INC_DEC(F,CMD,modsd)\
F_INC_DEC(F,CMD,bwxorsd)\
F_INC_DEC(F,CMD,bworsd)\
F_INC_DEC(F,CMD,bwandsd)\
/* CMDS_ONEPARAM_IS_INP */

#define CMDS_ONEPARAM_IS_OUT(CMD,F)\
F(CMD,pop)\
F(CMD,inc)\
F(CMD,dec)\
F(CMD,not)\
F(CMD,inv)\
/* CMDS_ONEPARAM_IS_OUT */

#define CMDS_ZERO(CMD,F)\
F(CMD,ret)\
F(CMD,nop)\
F(CMD,label)\
F(CMD,CatmullRomEx)\
F(CMD,CatmullRom)\
F(CMD,movsd_inc)\
F(CMD,movsd_dec)\
F(CMD,lodsd_inc)\
F(CMD,lodsd_dec)\
F(CMD,stosd_inc)\
F(CMD,stosd_dec)\
F(CMD,rep_movsd_inc)\
F(CMD,rep_movsd_dec)\
F(CMD,rep_lodsd_inc)\
F(CMD,rep_lodsd_dec)\
F(CMD,rep_stosd_inc)\
F(CMD,rep_stosd_dec)\
/* CMDS_ZERO */

#define CMDS(CMD)\
CMDS_LIKE_MOV(CMD,CMD_LIKE_MOV)\
CMDS_LIKE_ADD(CMD,CMD_LIKE_ADD)\
CMDS_ONEPARAM_IS_INP(CMD,CMD_ONEPARAM_IS_INP)\
CMDS_ONEPARAM_IS_OUT(CMD,CMD_ONEPARAM_IS_OUT)\
CMDS_ZERO(CMD,CMD_ZERO)\
CMD(lea(reg[dest],ptr[reg[a]+raw[b]]))\
CMD(pushlea(ptr[reg[dest]+raw[a]]))\
/* CMDS */
#if(0)
#define FLOAT_CMDS(CMD) \
  /* mov / load / store */ \
  CMD(f_mov(freg[dest], freg[src])) \
  CMD(f_mov(freg[dest], fmem[src])) \
  CMD(f_mov(freg[dest], fraw[src])) \
  CMD(f_mov(freg[dest], fptr(src))) \
  CMD(f_mov(fmem[dest], freg[src])) \
  CMD(f_mov(fmem[dest], fmem[src])) \
  CMD(f_mov(fmem[dest], fraw[src])) \
  CMD(f_mov(fptr(dest), freg[src])) \
  \
  /* add */ \
  CMD(f_add(freg[dest], freg[a], freg[b])) \
  CMD(f_add(freg[dest], freg[a], fmem[b])) \
  CMD(f_add(freg[dest], freg[a], fraw[b])) \
  CMD(f_add(freg[dest], fmem[a], freg[b])) \
  CMD(f_add(freg[dest], fmem[a], fmem[b])) \
  CMD(f_add(freg[dest], fmem[a], fraw[b])) \
  CMD(f_add(fmem[dest], freg[a], freg[b])) \
  CMD(f_add(fmem[dest], fmem[a], fmem[b])) \
  \
  /* sub */ \
  CMD(f_sub(freg[dest], freg[a], freg[b])) \
  CMD(f_sub(freg[dest], freg[a], fmem[b])) \
  CMD(f_sub(freg[dest], freg[a], fraw[b])) \
  CMD(f_sub(freg[dest], fmem[a], freg[b])) \
  CMD(f_sub(freg[dest], fmem[a], fmem[b])) \
  CMD(f_sub(freg[dest], fmem[a], fraw[b])) \
  CMD(f_sub(fmem[dest], freg[a], freg[b])) \
  CMD(f_sub(fmem[dest], fmem[a], fmem[b])) \
  \
  /* mul */ \
  CMD(f_mul(freg[dest], freg[a], freg[b])) \
  CMD(f_mul(freg[dest], freg[a], fmem[b])) \
  CMD(f_mul(freg[dest], freg[a], fraw[b])) \
  CMD(f_mul(freg[dest], fmem[a], freg[b])) \
  CMD(f_mul(freg[dest], fmem[a], fmem[b])) \
  CMD(f_mul(freg[dest], fmem[a], fraw[b])) \
  CMD(f_mul(fmem[dest], freg[a], freg[b])) \
  CMD(f_mul(fmem[dest], fmem[a], fmem[b])) \
  \
  /* div */ \
  CMD(f_div(freg[dest], freg[a], freg[b])) \
  CMD(f_div(freg[dest], freg[a], fmem[b])) \
  CMD(f_div(freg[dest], freg[a], fraw[b])) \
  CMD(f_div(freg[dest], fmem[a], freg[b])) \
  CMD(f_div(freg[dest], fmem[a], fmem[b])) \
  CMD(f_div(freg[dest], fmem[a], fraw[b])) \
  CMD(f_div(fmem[dest], freg[a], freg[b])) \
  CMD(f_div(fmem[dest], fmem[a], fmem[b])) \
  \
  /* unary math */ \
  CMD(f_exp(freg[dest], freg[src])) \
  CMD(f_exp(freg[dest], fmem[src])) \
  CMD(f_exp(freg[dest], fraw[src])) \
  CMD(f_exp(fmem[dest], fmem[src])) \
  CMD(f_log(freg[dest], freg[src])) \
  CMD(f_log(freg[dest], fmem[src])) \
  CMD(f_log(freg[dest], fraw[src])) \
  CMD(f_log(fmem[dest], fmem[src])) \
  CMD(f_log2(freg[dest], freg[src])) \
  CMD(f_log10(freg[dest], freg[src])) \
  CMD(f_exp2(freg[dest], freg[src])) \
  CMD(f_sin(freg[dest], freg[src])) \
  CMD(f_sin(freg[dest], fmem[src])) \
  CMD(f_cos(freg[dest], freg[src])) \
  CMD(f_cos(freg[dest], fmem[src])) \
  CMD(f_tan(freg[dest], freg[src])) \
  CMD(f_asin(freg[dest], freg[src])) \
  CMD(f_acos(freg[dest], freg[src])) \
  CMD(f_atan(freg[dest], freg[src])) \
  CMD(f_sqrt(freg[dest], freg[src])) \
  CMD(f_sqrt(freg[dest], fmem[src])) \
  CMD(f_sqrt(freg[dest], fraw[src])) \
  CMD(f_cbrt(freg[dest], freg[src])) \
  CMD(f_abs(freg[dest], freg[src])) \
  CMD(f_abs(fmem[dest], fmem[src])) \
  CMD(f_neg(freg[dest], freg[src])) \
  CMD(f_neg(fmem[dest], fmem[src])) \
  CMD(f_floor(freg[dest], freg[src])) \
  CMD(f_ceil(freg[dest], freg[src])) \
  CMD(f_round(freg[dest], freg[src])) \
  CMD(f_trunc(freg[dest], freg[src])) \
  \
  /* binary math */ \
  CMD(f_atan2(freg[dest], freg[a], freg[b])) \
  CMD(f_atan2(freg[dest], freg[a], fmem[b])) \
  CMD(f_atan2(freg[dest], fmem[a], freg[b])) \
  CMD(f_atan2(freg[dest], fmem[a], fmem[b])) \
  CMD(f_hypot(freg[dest], freg[a], freg[b])) \
  CMD(f_hypot(freg[dest], freg[a], fmem[b])) \
  CMD(f_hypot(freg[dest], fmem[a], fmem[b])) \
  CMD(f_pow(freg[dest], freg[a], freg[b])) \
  CMD(f_pow(freg[dest], freg[a], fraw[b])) \
  CMD(f_pow(freg[dest], fmem[a], fmem[b])) \
  CMD(f_min(freg[dest], freg[a], freg[b])) \
  CMD(f_min(freg[dest], freg[a], fmem[b])) \
  CMD(f_max(freg[dest], freg[a], freg[b])) \
  CMD(f_max(freg[dest], freg[a], fmem[b])) \
  \
  /* comparisons -> int reg/mem */ \
  CMD(f_cmpeq(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpeq(reg[dest], freg[a], fmem[b])) \
  CMD(f_cmpeq(reg[dest], fmem[a], fmem[b])) \
  CMD(f_cmpneq(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpneq(reg[dest], freg[a], fmem[b])) \
  CMD(f_cmplt(reg[dest], freg[a], freg[b])) \
  CMD(f_cmplt(reg[dest], freg[a], fmem[b])) \
  CMD(f_cmplt(reg[dest], fmem[a], fmem[b])) \
  CMD(f_cmpgt(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpgt(reg[dest], freg[a], fmem[b])) \
  CMD(f_cmple(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpge(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpnlt(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpngt(reg[dest], freg[a], freg[b])) \
  CMD(f_cmpunord(reg[dest], freg[a], freg[b])) \
  \
  /* conversions int <-> float */ \
  CMD(f_i2f(freg[dest], reg[src])) \
  CMD(f_i2f(freg[dest], mem[src])) \
  CMD(f_i2f(fmem[dest], reg[src])) \
  CMD(f_i2f(fmem[dest], mem[src])) \
  CMD(f_f2i(reg[dest], freg[src])) \
  CMD(f_f2i(reg[dest], fmem[src])) \
  CMD(f_f2i(mem[dest], freg[src])) \
  CMD(f_f2i(mem[dest], fmem[src]))
/* FLOAT_CMDS */

// 2. Единый список для VM, дампа и свитча
#define ALL_CMDS(CMD) \
  CMDS(CMD) \
  FLOAT_CMDS(CMD)
/* ALL_CMDS */
#endif
enum t_fregister {
  #define DEF_PRO_FREGISTERS(F) \
  F(xmm0) \
  F(xmm1) \
  F(xmm2) \
  F(xmm3) \
  F(xmm4) \
  F(xmm5) \
  F(xmm6) \
  F(xmm7) \
  /* DEF_PRO_FREGISTERS */
  #define F(NAME) NAME,
  DEF_PRO_FREGISTERS(F)
  #undef F
  num_of_fregisters
};
static array<float,8> freg;
float* pfmem = nullptr; // алиас на те же 32-битные слоты, что и pmem
float* pfreg = &freg[0]; // массив из num_of_fregisters float (младший lane XMM0..7)
//float*xmm=pfreg; // TODO: sync this with pfreg or replace

static __forceinline float  bits2f(int v)   { float r;  std::memcpy(&r, &v, 4); return r; }
static __forceinline int    f2bits(float v) { int r;    std::memcpy(&r, &v, 4); return r; }

#define FLOAT_CMD_LIST(F) \
  F(f_add,   a + b) \
  F(f_sub,   a - b) \
  F(f_mul,   a * b) \
  F(f_div,   b != 0.0f ? a / b : 0.0f) \
  F(f_hypot, ::hypotf(a, b)) \
  F(f_atan2, ::atan2f(a, b)) \
  F(f_pow,   ::powf(a, b)) \
  F(f_min,   a < b ? a : b) \
  F(f_max,   a > b ? a : b) \
  F(f_eq,    bits2f(f2bits(a == b))) /* лучше отдельный cmp/bool-хелпер */ \
  F(f_neq,   float(a != b)) \
  F(f_less,  float(a <  b)) \
  F(f_more,  float(a >  b)) \
  F(f_nless, float(!(a <  b))) \
  F(f_nmore, float(!(a >  b)))
/* FLOAT_CMD_LIST */

#define FLOAT_UNARY_EXTRA(F) \
  F(f_log2,  ::log2f ) \
  F(f_log10, ::log10f) \
  F(f_exp2,  ::exp2f ) \
  F(f_tan,   ::tanf  ) \
  F(f_asin,  ::asinf ) \
  F(f_acos,  ::acosf ) \
  F(f_atan,  ::atanf ) \
  F(f_cbrt,  ::cbrtf ) \
  F(f_floor, ::floorf) \
  F(f_ceil,  ::ceilf ) \
  F(f_round, ::roundf) \
  F(f_trunc, ::truncf)
/* FLOAT_UNARY_EXTRA */

#define F(NAME, FN) \
  __forceinline void NAME(float& dest, float a) { dest = FN(a); } \
  __forceinline void NAME(const float&, float)   { QapNoWay(); }
FLOAT_UNARY_EXTRA(F)
#undef F
#undef FLOAT_UNARY_EXTRA

#define F(CMD, CODE) __forceinline void CMD(float& dest, float a, float b) { dest = (CODE); }
FLOAT_CMD_LIST(F)
#undef F
#define F(CMD, CODE) __forceinline void CMD(float& a, float b) { a = (CODE); }
FLOAT_CMD_LIST(F)
#undef F
#define F(CMD, CODE) __forceinline void CMD(const float&, float) { QapNoWay(); }
FLOAT_CMD_LIST(F)
#undef F
#undef FLOAT_CMD_LIST

float fneg(float x){return -x;}

// Унарные (в VM - как вызовы/хвост SSE2, без раздувания CMD_LIKE_ADD)
#define FLOAT_UNARY_LIST(F) \
  F(f_sqrt, ::sqrtf) \
  F(f_exp,  ::expf) \
  F(f_log,  ::logf) \
  F(f_sin,  ::sinf) \
  F(f_cos,  ::cosf) \
  F(f_abs,  ::fabsf)\
  F(f_neg,  fneg)
/* FLOAT_UNARY_LIST */

#define F(CMD, FN) __forceinline void CMD(float& dest, float a) { dest = FN(a); }
FLOAT_UNARY_LIST(F)
#undef F
#define F(CMD, FN) __forceinline void CMD(const float&, float) { QapNoWay(); }
FLOAT_UNARY_LIST(F)
#undef F
#undef FLOAT_UNARY_LIST

// Явные конверсии между int-слотами и float-слотами
__forceinline void f_mov(float& dest, float src) { dest = src; }
__forceinline void f_mov(float& dest, int src) { dest = (float&)src; }
__forceinline void f_mov(int&dest, float src) { dest = (int&)src; }
__forceinline void f_mov(const float&, float)    { QapNoWay(); }
__forceinline void f_inv(float& dest)            { dest = -dest; }
__forceinline void f_i2f(float& dest, int src)   { dest = static_cast<float>(src); }
__forceinline void f_f2i(int&   dest, float src) { dest = static_cast<int>(src); } // аналог cvttss2si
__forceinline void f_f2i(float&   dest, int src) { QapNoWay(); }

struct t_fraw_const {
  __forceinline float operator[](int bits) const { return bits2f(bits); }
};
struct t_fptr_proxy {
  float* mem;
  __forceinline float& operator[](int addr) const { return mem[addr]; }
};

static string freg2str(int id) {
  int cur_id = 0;
  #define F(REG) if (id == cur_id++) return #REG;
  DEF_PRO_FREGISTERS(F)
  #undef F
  return "[... error in freg2str ...]";
}

enum t_register{
  #define DEF_PRO_REGISTERS(F)\
  F(eax               )\
  F(ebx               )\
  F(ecx               )\
  F(edx               )\
  F(ebp               )\
  F(esp               )\
  F(edi               )\
  F(esi               )\
  F(eip               )\
  F(err               )\
  F(cmd_counter       )\
  F(debug_depth       )\
  /* DEF_PRO_REGISTERS */
  #define F(NAME)NAME,
  DEF_PRO_REGISTERS(F)
  #undef F
  num_of_registers
};

static vector<string> iplog;
static int total_iters=0;

static void fuck_u_debugger()
{
  string win=join(iplog,"\n");
  file_put_contents("fuck_u_debugger.txt",win);
  int gg=win.size();
}

int*pmem=0;
int*preg=0;
int fmem=0;//TODO: sync with pmem;
struct t_machine;
struct TGameVM;
using t_vm_exec_callback=int(*)(TGameVM*,t_machine&,int,int,int,int);
t_vm_exec_callback g_vm_exec_callback=nullptr;
// ABI: see QapShell/vm_dynamic_exec_abi.txt.
constexpr int vm_exec_request=-2000031457;
// Внутри области видимости t_machine / new_exec:
//#define xmm(X)   freg[X]
#define mem32 fmem
#define reg32 reg

namespace fcmp_detail {
  __forceinline bool is_nan(float x) { return x != x; }

  __forceinline int eq   (float a, float b) { return (!is_nan(a) && !is_nan(b) && (a == b)) ? 1 : 0; }
  __forceinline int neq  (float a, float b) { return (is_nan(a) || is_nan(b) || (a != b))  ? 1 : 0; }
  __forceinline int lt   (float a, float b) { return (!is_nan(a) && !is_nan(b) && (a < b))  ? 1 : 0; }
  __forceinline int gt   (float a, float b) { return (!is_nan(a) && !is_nan(b) && (a > b))  ? 1 : 0; }
  __forceinline int le   (float a, float b) { return (!is_nan(a) && !is_nan(b) && (a <= b)) ? 1 : 0; }
  __forceinline int ge   (float a, float b) { return (!is_nan(a) && !is_nan(b) && (a >= b)) ? 1 : 0; }
  __forceinline int nlt  (float a, float b) { return !lt(a, b) ? 1 : 0; }
  __forceinline int ngt  (float a, float b) { return !gt(a, b) ? 1 : 0; }
  __forceinline int unord(float a, float b) { return (is_nan(a) || is_nan(b)) ? 1 : 0; }
}

#define FLOAT_CMP_LIST(F) \
  F(f_cmpeq,    fcmp_detail::eq   ) \
  F(f_cmpneq,   fcmp_detail::neq  ) \
  F(f_cmplt,    fcmp_detail::lt   ) \
  F(f_cmpgt,    fcmp_detail::gt   ) \
  F(f_cmple,    fcmp_detail::le   ) \
  F(f_cmpge,    fcmp_detail::ge   ) \
  F(f_cmpnlt,   fcmp_detail::nlt  ) \
  F(f_cmpngt,   fcmp_detail::ngt  ) \
  F(f_cmpunord, fcmp_detail::unord)
/* FLOAT_CMP_LIST */

// Выход всегда int& (в reg[dest] или mem[dest]), входы - float
#define F(NAME, FN) \
  __forceinline void NAME(int& dest, float a, float b) { dest = FN(a, b); } \
  __forceinline void NAME(const int&, float, float)    { QapNoWay(); }
FLOAT_CMP_LIST(F)
#undef F


struct t_machine{
  #define DEF_PRO_CLASSNAME()t_machine
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,dno,1024*16)\
  ADD(vector<t_cmd>,arr,$)\
  ADD(vector<int>,mem,$)\
  ADD(vector<int>,reg,$)\
  ADD(vector<string>,arr2str,$)\
  ADD(vector<string>,labels,$)\
  //===
  #include "defprovar.inl"
  //===
  void memgetuaint(int addr){QapAssert(addr>=0&&addr+3<mem.size()*sizeof(int));reg[eax]=(int&)(((unsigned char*)&mem[0])[addr]);}
  void memsetuaint(int addr){QapAssert(addr>=0&&addr+3<mem.size()*sizeof(int));(int&)(((unsigned char*)&mem[0])[addr])=reg[eax];}
  void memgetbyte(int addr){QapAssert(addr>=0&&addr<mem.size()*sizeof(int));reg[eax]=((unsigned char*)&mem[0])[addr];}
  void memsetbyte(int addr){QapAssert(addr>=0&&addr<mem.size()*sizeof(int));((unsigned char*)&mem[0])[addr]=reg[eax];}
  #define reg preg
  #define mem pmem
  #define void __forceinline void
  //
  void getbit (int&dest,int src,int id){dest=(*(std::bitset<32>*)&dest)[abs(id)%32];}
  void setbit (int&dest,int src,int id){(*(std::bitset<32>*)&dest)[abs(id)%32]=src;}
  void getbyte(int&dest,int src,int id){dest=((unsigned char*)&src)[abs(id)%4];}
  void setbyte(int&dest,int src,int id){((unsigned char*)&dest)[abs(id)%4]=src;}
  //
  void getbit (int&inout,int id){inout=(*(std::bitset<32>*)&inout)[abs(id)%32];}
  void setbit (int&inout,int id){QapNoWay();}
  void getbyte(int&inout,int id){inout=((unsigned char*)&inout)[abs(id)%4];}
  void setbyte(int&inout,int id){QapNoWay();}
  //
  void getbit (const int&,int,int){QapNoWay();}
  void setbit (const int&,int,int){QapNoWay();}
  void getbyte(const int&,int,int){QapNoWay();}
  void setbyte(const int&,int,int){QapNoWay();}
  //
  void getbit (const int&,int){QapNoWay();}
  void setbit (const int&,int){QapNoWay();}
  void getbyte(const int&,int){QapNoWay();}
  void setbyte(const int&,int){QapNoWay();}
  //
  void jz(const int&dest,const int&src){if(!src)jmp(dest);}
  void jnz(const int&dest,const int&src){if(src)jmp(dest);}
  void lea(const int&dest,const int&src){QapNoWay();}
  void mov(const int&,const int&){QapNoWay();}
  void not(const int&,const int&){QapNoWay();}
  void inv(const int&,const int&){QapNoWay();}
  void sqrt(const int&dest,const int&src){QapNoWay();}
  void lea(int&dest,const int&src){dest=(&src)-(&mem[0]);}
  void mov(int&dest,const int&src){dest=src;}
  void not(int&dest,const int&src){dest=!bool(src);}
  void inv(int&dest,const int&src){dest=-src;}
  void sqrt(int&dest,const int&src){dest=::sqrt(double(src));}
  //
  void not(int&dest){dest=!bool(dest);}
  void inv(int&dest){dest=-dest;}
  void pushlea(const int&src){push((&src)-(&mem[0]));}
  void loop(const int&dest){reg[ecx]--;if(!reg[ecx])return;mov(reg[eip],dest);}
  void movsd_inc(){mov(mem[reg[edi]],mem[reg[esi]]);reg[edi]++;reg[esi]++;}
  void movsd_dec(){mov(mem[reg[edi]],mem[reg[esi]]);reg[edi]--;reg[esi]--;}
  void lodsd_inc(){mov(reg[eax],mem[reg[esi]]);reg[esi]++;}
  void lodsd_dec(){mov(reg[eax],mem[reg[esi]]);reg[esi]--;}
  void stosd_inc(){mov(mem[reg[edi]],reg[eax]);reg[edi]++;}
  void stosd_dec(){mov(mem[reg[edi]],reg[eax]);reg[edi]--;}
  //
  void add_mulsd_inc(const int&k,const int&dv){lodsd_inc();mul(reg[eax],k);add(reg[eax],dv);stosd_inc();}
  void add_mulsd_dec(const int&k,const int&dv){lodsd_dec();mul(reg[eax],k);add(reg[eax],dv);stosd_dec();}
  void rep_add_mulsd_inc(const int&k,const int&dv){if(!reg[ecx])return;reg[ecx]--;reg[eip]--;add_mulsd_dec(k,dv);}
  void rep_add_mulsd_dec(const int&k,const int&dv){if(!reg[ecx])return;reg[ecx]--;reg[eip]--;add_mulsd_dec(k,dv);}
  //
  #define F(PROC)void rep_##PROC(){if(!reg[ecx])return;reg[ecx]--;reg[eip]--;PROC();}
  #define REP(NAME)F(NAME##_inc);F(NAME##_dec);
  REP(movsd);
  REP(lodsd);
  REP(stosd);
  #undef REP
  #undef F
  //
  #define F(CMD,DIR,OPER)void CMD##sd_##DIR(const int&b){mem[reg[edi]]=mem[reg[esi]]##OPER##b;DIR(reg[esi]);DIR(reg[edi]);}
  #define SD_INC_DEC(NAME,OPER)F(NAME,inc,OPER);F(NAME,dec,OPER);
  SD_INC_DEC(add,+);
  SD_INC_DEC(sub,-);
  SD_INC_DEC(mul,*);
  SD_INC_DEC(div,/);
  SD_INC_DEC(mod,%);
  SD_INC_DEC(bwxor,^);
  SD_INC_DEC(bwor,|);
  SD_INC_DEC(bwand,&);
  #undef SD_INC_DEC
  #undef F
  //
  #define F(PROC)void rep_##PROC(const int&dv){if(!reg[ecx])return;reg[ecx]--;reg[eip]--;PROC(dv);}
  #define REP(NAME)F(NAME##sd_inc);F(NAME##sd_dec);
  REP(add);
  REP(sub);
  REP(mul);
  REP(div);
  REP(mod);
  REP(bwxor);
  REP(bwor);
  REP(bwand);
  #undef REP
  #undef F
  //
  #define CMD_LIST(F)\
  F(hypot,::sqrt(double(a*a+b*b)))\
  F(add  ,a+b )\
  F(sub  ,a-b )\
  F(mul  ,a*b )\
  F(div  ,b?a/b:0 )\
  F(mod  ,b?a%b:0 )\
  F(eq   ,a==b)\
  F(neq  ,a!=b)\
  F(less ,a<b )\
  F(more ,a>b )\
  F(nless ,a>=b )\
  F(nmore ,a<=b )\
  F(bwxor,a^b )\
  F(bwor ,a|b )\
  F(bwand,a&b )\
  F(or   ,a||b)\
  F(and  ,a&&b)\
  F(shr  ,a>>b)\
  F(shl  ,a<<b)\
  F(ushr  ,unsigned(a)>>b)\
  F(ushl  ,unsigned(a)<<b)\
  /* CMD_LIST */
  #define F(CMD,CODE)void CMD(int&dest,int a,int b){dest=CODE;}
  CMD_LIST(F);
  #undef F
  #define F(CMD,CODE)void CMD(int&a,int b){a=CODE;}
  CMD_LIST(F);
  #undef F
  #define F(CMD,CODE)void CMD(const int&a,int b){QapNoWay();}
  CMD_LIST(F);
  #undef F
  #undef CMD_LIST
  //
  void jmp(const int&dest){reg[eip]=dest;}
  void inc(int&inout){inout++;}
  void dec(int&inout){inout--;}
  void push(const int&inp){reg[esp]--;mem[reg[esp]]=inp;}
  void pop(int&dest){dest=mem[reg[esp]];reg[esp]++;}
  void call(const int&addr){
    push(reg[eip]);
    jmp(addr);
    reg[debug_depth]++;// mem[ebp]==old_ebp; mem[mem[reg[ebp]]-1]-1==call_ip
  }
  void ret(){pop(reg[eip]);jmp(reg[eip]);reg[debug_depth]--;/*for(int i=reg[esp]-1;i>=0;i--)mem[i]=0;*/}
  void nop(){}
  void label(){}
  void CatmullRomEx(){
    int pos_param=1+6;
    #define F(p)auto&p=mem[reg[ebp]+pos_param--];
    F(p1)F(p2)F(p3)F(p4)F(t)F(z);
    #undef F
    reg[eax]=native_CatmullRomEx(p1,p2,p3,p4,t,z);
  }
  int native_hypot(int x,int y){return ::sqrt(double(x*x+y*y));}
  int native_CatmullRomEx(int p1,int p2,int p3,int p4,int t,int z){
    int a=p2;
    int b=p3-p1;
    int c=2*p1-5*p2+4*p3-p4;
    int d=3*(p2-p3)+p4-p1;
    d=(d*t)/z;
    d+=c;
    d=(d*t)/z;
    d+=b;
    d=(d*t)/z;
    return a+d/2;
  }
  void CatmullRom()
  {
    int pos_param=1+11;
    #define F(p)auto&p=mem[reg[ebp]+pos_param--];
    F(addr)F(ax_)F(ay_)F(bx)F(by)F(cx)F(cy)F(dx_)F(dy_)F(t)F(z)
    #undef F
    int ax=ax_;int ay=ay_;int dx=dx_;int dy=dy_;
    int m=native_hypot(bx-cx,by-cy);
    {
      int x=ax-bx;
      int y=ay-by;
      int d=native_hypot(x,y);
      if(d)
      {
        ax=bx+m*x/d;
        ay=by+m*y/d;
      }
    }
    {
      int x=dx-cx;
      int y=dy-cy;
      int d=native_hypot(x,y);
      if(d)
      {
        dx=cx+m*x/d;
        dy=cy+m*y/d;
      }
    }
    int out_x=native_CatmullRomEx(ax,bx,cx,dx,t,z);
    int out_y=native_CatmullRomEx(ay,by,cy,dy,t,z);
    int p=addr;
    mem[p++]=out_x;
    mem[p++]=out_y;
    reg[eax]=p;
  }
  static string cmd2body(int id){
    int cur_id=0;
    #define F(BODY)if(id==cur_id++){return #BODY;};;
    CMDS(F);
if (id == 1449) return "f_mov(freg[dest],freg[src])";
if (id == 1450) return "f_mov(freg[dest],fmem[src])";
if (id == 1451) return "f_mov(freg[dest],fraw[src])";
if (id == 1452) return "f_mov(freg[dest],fptr(src))";
if (id == 1453) return "f_mov(fmem[dest],freg[src])";
if (id == 1454) return "f_mov(fmem[dest],fmem[src])";
if (id == 1455) return "f_mov(fmem[dest],fraw[src])";
if (id == 1456) return "f_mov(fptr(dest),freg[src])";
if (id == 1457) return "f_add(freg[dest],freg[a],freg[b])";
if (id == 1458) return "f_add(freg[dest],freg[a],fmem[b])";
if (id == 1459) return "f_add(freg[dest],freg[a],fraw[b])";
if (id == 1460) return "f_add(freg[dest],fmem[a],freg[b])";
if (id == 1461) return "f_add(freg[dest],fmem[a],fmem[b])";
if (id == 1462) return "f_add(freg[dest],fmem[a],fraw[b])";
if (id == 1463) return "f_add(fmem[dest],freg[a],freg[b])";
if (id == 1464) return "f_add(fmem[dest],freg[a],fmem[b])";
if (id == 1465) return "f_add(fmem[dest],freg[a],fraw[b])";
if (id == 1466) return "f_add(fmem[dest],fmem[a],freg[b])";
if (id == 1467) return "f_add(fmem[dest],fmem[a],fmem[b])";
if (id == 1468) return "f_add(fmem[dest],fmem[a],fraw[b])";
if (id == 1469) return "f_sub(freg[dest],freg[a],freg[b])";
if (id == 1470) return "f_sub(freg[dest],freg[a],fmem[b])";
if (id == 1471) return "f_sub(freg[dest],freg[a],fraw[b])";
if (id == 1472) return "f_sub(freg[dest],fmem[a],freg[b])";
if (id == 1473) return "f_sub(freg[dest],fmem[a],fmem[b])";
if (id == 1474) return "f_sub(freg[dest],fmem[a],fraw[b])";
if (id == 1475) return "f_sub(fmem[dest],freg[a],freg[b])";
if (id == 1476) return "f_sub(fmem[dest],freg[a],fmem[b])";
if (id == 1477) return "f_sub(fmem[dest],freg[a],fraw[b])";
if (id == 1478) return "f_sub(fmem[dest],fmem[a],freg[b])";
if (id == 1479) return "f_sub(fmem[dest],fmem[a],fmem[b])";
if (id == 1480) return "f_sub(fmem[dest],fmem[a],fraw[b])";
if (id == 1481) return "f_mul(freg[dest],freg[a],freg[b])";
if (id == 1482) return "f_mul(freg[dest],freg[a],fmem[b])";
if (id == 1483) return "f_mul(freg[dest],freg[a],fraw[b])";
if (id == 1484) return "f_mul(freg[dest],fmem[a],freg[b])";
if (id == 1485) return "f_mul(freg[dest],fmem[a],fmem[b])";
if (id == 1486) return "f_mul(freg[dest],fmem[a],fraw[b])";
if (id == 1487) return "f_mul(fmem[dest],freg[a],freg[b])";
if (id == 1488) return "f_mul(fmem[dest],freg[a],fmem[b])";
if (id == 1489) return "f_mul(fmem[dest],freg[a],fraw[b])";
if (id == 1490) return "f_mul(fmem[dest],fmem[a],freg[b])";
if (id == 1491) return "f_mul(fmem[dest],fmem[a],fmem[b])";
if (id == 1492) return "f_mul(fmem[dest],fmem[a],fraw[b])";
if (id == 1493) return "f_div(freg[dest],freg[a],freg[b])";
if (id == 1494) return "f_div(freg[dest],freg[a],fmem[b])";
if (id == 1495) return "f_div(freg[dest],freg[a],fraw[b])";
if (id == 1496) return "f_div(freg[dest],fmem[a],freg[b])";
if (id == 1497) return "f_div(freg[dest],fmem[a],fmem[b])";
if (id == 1498) return "f_div(freg[dest],fmem[a],fraw[b])";
if (id == 1499) return "f_div(fmem[dest],freg[a],freg[b])";
if (id == 1500) return "f_div(fmem[dest],freg[a],fmem[b])";
if (id == 1501) return "f_div(fmem[dest],freg[a],fraw[b])";
if (id == 1502) return "f_div(fmem[dest],fmem[a],freg[b])";
if (id == 1503) return "f_div(fmem[dest],fmem[a],fmem[b])";
if (id == 1504) return "f_div(fmem[dest],fmem[a],fraw[b])";
if (id == 1505) return "f_hypot(freg[dest],freg[a],freg[b])";
if (id == 1506) return "f_hypot(freg[dest],freg[a],fmem[b])";
if (id == 1507) return "f_hypot(freg[dest],freg[a],fraw[b])";
if (id == 1508) return "f_hypot(freg[dest],fmem[a],freg[b])";
if (id == 1509) return "f_hypot(freg[dest],fmem[a],fmem[b])";
if (id == 1510) return "f_hypot(freg[dest],fmem[a],fraw[b])";
if (id == 1511) return "f_hypot(fmem[dest],freg[a],freg[b])";
if (id == 1512) return "f_hypot(fmem[dest],freg[a],fmem[b])";
if (id == 1513) return "f_hypot(fmem[dest],freg[a],fraw[b])";
if (id == 1514) return "f_hypot(fmem[dest],fmem[a],freg[b])";
if (id == 1515) return "f_hypot(fmem[dest],fmem[a],fmem[b])";
if (id == 1516) return "f_hypot(fmem[dest],fmem[a],fraw[b])";
if (id == 1517) return "f_atan2(freg[dest],freg[a],freg[b])";
if (id == 1518) return "f_atan2(freg[dest],freg[a],fmem[b])";
if (id == 1519) return "f_atan2(freg[dest],freg[a],fraw[b])";
if (id == 1520) return "f_atan2(freg[dest],fmem[a],freg[b])";
if (id == 1521) return "f_atan2(freg[dest],fmem[a],fmem[b])";
if (id == 1522) return "f_atan2(freg[dest],fmem[a],fraw[b])";
if (id == 1523) return "f_atan2(fmem[dest],freg[a],freg[b])";
if (id == 1524) return "f_atan2(fmem[dest],freg[a],fmem[b])";
if (id == 1525) return "f_atan2(fmem[dest],freg[a],fraw[b])";
if (id == 1526) return "f_atan2(fmem[dest],fmem[a],freg[b])";
if (id == 1527) return "f_atan2(fmem[dest],fmem[a],fmem[b])";
if (id == 1528) return "f_atan2(fmem[dest],fmem[a],fraw[b])";
if (id == 1529) return "f_pow(freg[dest],freg[a],freg[b])";
if (id == 1530) return "f_pow(freg[dest],freg[a],fmem[b])";
if (id == 1531) return "f_pow(freg[dest],freg[a],fraw[b])";
if (id == 1532) return "f_pow(freg[dest],fmem[a],freg[b])";
if (id == 1533) return "f_pow(freg[dest],fmem[a],fmem[b])";
if (id == 1534) return "f_pow(freg[dest],fmem[a],fraw[b])";
if (id == 1535) return "f_pow(fmem[dest],freg[a],freg[b])";
if (id == 1536) return "f_pow(fmem[dest],freg[a],fmem[b])";
if (id == 1537) return "f_pow(fmem[dest],freg[a],fraw[b])";
if (id == 1538) return "f_pow(fmem[dest],fmem[a],freg[b])";
if (id == 1539) return "f_pow(fmem[dest],fmem[a],fmem[b])";
if (id == 1540) return "f_pow(fmem[dest],fmem[a],fraw[b])";
if (id == 1541) return "f_min(freg[dest],freg[a],freg[b])";
if (id == 1542) return "f_min(freg[dest],freg[a],fmem[b])";
if (id == 1543) return "f_min(freg[dest],freg[a],fraw[b])";
if (id == 1544) return "f_min(freg[dest],fmem[a],freg[b])";
if (id == 1545) return "f_min(freg[dest],fmem[a],fmem[b])";
if (id == 1546) return "f_min(freg[dest],fmem[a],fraw[b])";
if (id == 1547) return "f_min(fmem[dest],freg[a],freg[b])";
if (id == 1548) return "f_min(fmem[dest],freg[a],fmem[b])";
if (id == 1549) return "f_min(fmem[dest],freg[a],fraw[b])";
if (id == 1550) return "f_min(fmem[dest],fmem[a],freg[b])";
if (id == 1551) return "f_min(fmem[dest],fmem[a],fmem[b])";
if (id == 1552) return "f_min(fmem[dest],fmem[a],fraw[b])";
if (id == 1553) return "f_max(freg[dest],freg[a],freg[b])";
if (id == 1554) return "f_max(freg[dest],freg[a],fmem[b])";
if (id == 1555) return "f_max(freg[dest],freg[a],fraw[b])";
if (id == 1556) return "f_max(freg[dest],fmem[a],freg[b])";
if (id == 1557) return "f_max(freg[dest],fmem[a],fmem[b])";
if (id == 1558) return "f_max(freg[dest],fmem[a],fraw[b])";
if (id == 1559) return "f_max(fmem[dest],freg[a],freg[b])";
if (id == 1560) return "f_max(fmem[dest],freg[a],fmem[b])";
if (id == 1561) return "f_max(fmem[dest],freg[a],fraw[b])";
if (id == 1562) return "f_max(fmem[dest],fmem[a],freg[b])";
if (id == 1563) return "f_max(fmem[dest],fmem[a],fmem[b])";
if (id == 1564) return "f_max(fmem[dest],fmem[a],fraw[b])";
if (id == 1565) return "f_exp(freg[dest],freg[src])";
if (id == 1566) return "f_exp(freg[dest],fmem[src])";
if (id == 1567) return "f_exp(freg[dest],fraw[src])";
if (id == 1568) return "f_exp(fmem[dest],freg[src])";
if (id == 1569) return "f_exp(fmem[dest],fmem[src])";
if (id == 1570) return "f_exp(fmem[dest],fraw[src])";
if (id == 1571) return "f_log(freg[dest],freg[src])";
if (id == 1572) return "f_log(freg[dest],fmem[src])";
if (id == 1573) return "f_log(freg[dest],fraw[src])";
if (id == 1574) return "f_log(fmem[dest],freg[src])";
if (id == 1575) return "f_log(fmem[dest],fmem[src])";
if (id == 1576) return "f_log(fmem[dest],fraw[src])";
if (id == 1577) return "f_log2(freg[dest],freg[src])";
if (id == 1578) return "f_log2(freg[dest],fmem[src])";
if (id == 1579) return "f_log2(freg[dest],fraw[src])";
if (id == 1580) return "f_log2(fmem[dest],freg[src])";
if (id == 1581) return "f_log2(fmem[dest],fmem[src])";
if (id == 1582) return "f_log2(fmem[dest],fraw[src])";
if (id == 1583) return "f_log10(freg[dest],freg[src])";
if (id == 1584) return "f_log10(freg[dest],fmem[src])";
if (id == 1585) return "f_log10(freg[dest],fraw[src])";
if (id == 1586) return "f_log10(fmem[dest],freg[src])";
if (id == 1587) return "f_log10(fmem[dest],fmem[src])";
if (id == 1588) return "f_log10(fmem[dest],fraw[src])";
if (id == 1589) return "f_exp2(freg[dest],freg[src])";
if (id == 1590) return "f_exp2(freg[dest],fmem[src])";
if (id == 1591) return "f_exp2(freg[dest],fraw[src])";
if (id == 1592) return "f_exp2(fmem[dest],freg[src])";
if (id == 1593) return "f_exp2(fmem[dest],fmem[src])";
if (id == 1594) return "f_exp2(fmem[dest],fraw[src])";
if (id == 1595) return "f_sin(freg[dest],freg[src])";
if (id == 1596) return "f_sin(freg[dest],fmem[src])";
if (id == 1597) return "f_sin(freg[dest],fraw[src])";
if (id == 1598) return "f_sin(fmem[dest],freg[src])";
if (id == 1599) return "f_sin(fmem[dest],fmem[src])";
if (id == 1600) return "f_sin(fmem[dest],fraw[src])";
if (id == 1601) return "f_cos(freg[dest],freg[src])";
if (id == 1602) return "f_cos(freg[dest],fmem[src])";
if (id == 1603) return "f_cos(freg[dest],fraw[src])";
if (id == 1604) return "f_cos(fmem[dest],freg[src])";
if (id == 1605) return "f_cos(fmem[dest],fmem[src])";
if (id == 1606) return "f_cos(fmem[dest],fraw[src])";
if (id == 1607) return "f_tan(freg[dest],freg[src])";
if (id == 1608) return "f_tan(freg[dest],fmem[src])";
if (id == 1609) return "f_tan(freg[dest],fraw[src])";
if (id == 1610) return "f_tan(fmem[dest],freg[src])";
if (id == 1611) return "f_tan(fmem[dest],fmem[src])";
if (id == 1612) return "f_tan(fmem[dest],fraw[src])";
if (id == 1613) return "f_asin(freg[dest],freg[src])";
if (id == 1614) return "f_asin(freg[dest],fmem[src])";
if (id == 1615) return "f_asin(freg[dest],fraw[src])";
if (id == 1616) return "f_asin(fmem[dest],freg[src])";
if (id == 1617) return "f_asin(fmem[dest],fmem[src])";
if (id == 1618) return "f_asin(fmem[dest],fraw[src])";
if (id == 1619) return "f_acos(freg[dest],freg[src])";
if (id == 1620) return "f_acos(freg[dest],fmem[src])";
if (id == 1621) return "f_acos(freg[dest],fraw[src])";
if (id == 1622) return "f_acos(fmem[dest],freg[src])";
if (id == 1623) return "f_acos(fmem[dest],fmem[src])";
if (id == 1624) return "f_acos(fmem[dest],fraw[src])";
if (id == 1625) return "f_atan(freg[dest],freg[src])";
if (id == 1626) return "f_atan(freg[dest],fmem[src])";
if (id == 1627) return "f_atan(freg[dest],fraw[src])";
if (id == 1628) return "f_atan(fmem[dest],freg[src])";
if (id == 1629) return "f_atan(fmem[dest],fmem[src])";
if (id == 1630) return "f_atan(fmem[dest],fraw[src])";
if (id == 1631) return "f_sqrt(freg[dest],freg[src])";
if (id == 1632) return "f_sqrt(freg[dest],fmem[src])";
if (id == 1633) return "f_sqrt(freg[dest],fraw[src])";
if (id == 1634) return "f_sqrt(fmem[dest],freg[src])";
if (id == 1635) return "f_sqrt(fmem[dest],fmem[src])";
if (id == 1636) return "f_sqrt(fmem[dest],fraw[src])";
if (id == 1637) return "f_cbrt(freg[dest],freg[src])";
if (id == 1638) return "f_cbrt(freg[dest],fmem[src])";
if (id == 1639) return "f_cbrt(freg[dest],fraw[src])";
if (id == 1640) return "f_cbrt(fmem[dest],freg[src])";
if (id == 1641) return "f_cbrt(fmem[dest],fmem[src])";
if (id == 1642) return "f_cbrt(fmem[dest],fraw[src])";
if (id == 1643) return "f_abs(freg[dest],freg[src])";
if (id == 1644) return "f_abs(freg[dest],fmem[src])";
if (id == 1645) return "f_abs(freg[dest],fraw[src])";
if (id == 1646) return "f_abs(fmem[dest],freg[src])";
if (id == 1647) return "f_abs(fmem[dest],fmem[src])";
if (id == 1648) return "f_abs(fmem[dest],fraw[src])";
if (id == 1649) return "f_neg(freg[dest],freg[src])";
if (id == 1650) return "f_neg(freg[dest],fmem[src])";
if (id == 1651) return "f_neg(freg[dest],fraw[src])";
if (id == 1652) return "f_neg(fmem[dest],freg[src])";
if (id == 1653) return "f_neg(fmem[dest],fmem[src])";
if (id == 1654) return "f_neg(fmem[dest],fraw[src])";
if (id == 1655) return "f_floor(freg[dest],freg[src])";
if (id == 1656) return "f_floor(freg[dest],fmem[src])";
if (id == 1657) return "f_floor(freg[dest],fraw[src])";
if (id == 1658) return "f_floor(fmem[dest],freg[src])";
if (id == 1659) return "f_floor(fmem[dest],fmem[src])";
if (id == 1660) return "f_floor(fmem[dest],fraw[src])";
if (id == 1661) return "f_ceil(freg[dest],freg[src])";
if (id == 1662) return "f_ceil(freg[dest],fmem[src])";
if (id == 1663) return "f_ceil(freg[dest],fraw[src])";
if (id == 1664) return "f_ceil(fmem[dest],freg[src])";
if (id == 1665) return "f_ceil(fmem[dest],fmem[src])";
if (id == 1666) return "f_ceil(fmem[dest],fraw[src])";
if (id == 1667) return "f_round(freg[dest],freg[src])";
if (id == 1668) return "f_round(freg[dest],fmem[src])";
if (id == 1669) return "f_round(freg[dest],fraw[src])";
if (id == 1670) return "f_round(fmem[dest],freg[src])";
if (id == 1671) return "f_round(fmem[dest],fmem[src])";
if (id == 1672) return "f_round(fmem[dest],fraw[src])";
if (id == 1673) return "f_trunc(freg[dest],freg[src])";
if (id == 1674) return "f_trunc(freg[dest],fmem[src])";
if (id == 1675) return "f_trunc(freg[dest],fraw[src])";
if (id == 1676) return "f_trunc(fmem[dest],freg[src])";
if (id == 1677) return "f_trunc(fmem[dest],fmem[src])";
if (id == 1678) return "f_trunc(fmem[dest],fraw[src])";
if (id == 1679) return "f_cmpeq(reg[dest],freg[a],freg[b])";
if (id == 1680) return "f_cmpeq(reg[dest],freg[a],fmem[b])";
if (id == 1681) return "f_cmpeq(reg[dest],fmem[a],freg[b])";
if (id == 1682) return "f_cmpeq(reg[dest],fmem[a],fmem[b])";
if (id == 1683) return "f_cmpeq(mem[dest],freg[a],freg[b])";
if (id == 1684) return "f_cmpeq(mem[dest],freg[a],fmem[b])";
if (id == 1685) return "f_cmpeq(mem[dest],fmem[a],freg[b])";
if (id == 1686) return "f_cmpeq(mem[dest],fmem[a],fmem[b])";
if (id == 1687) return "f_cmpneq(reg[dest],freg[a],freg[b])";
if (id == 1688) return "f_cmpneq(reg[dest],freg[a],fmem[b])";
if (id == 1689) return "f_cmpneq(reg[dest],fmem[a],freg[b])";
if (id == 1690) return "f_cmpneq(reg[dest],fmem[a],fmem[b])";
if (id == 1691) return "f_cmpneq(mem[dest],freg[a],freg[b])";
if (id == 1692) return "f_cmpneq(mem[dest],freg[a],fmem[b])";
if (id == 1693) return "f_cmpneq(mem[dest],fmem[a],freg[b])";
if (id == 1694) return "f_cmpneq(mem[dest],fmem[a],fmem[b])";
if (id == 1695) return "f_cmplt(reg[dest],freg[a],freg[b])";
if (id == 1696) return "f_cmplt(reg[dest],freg[a],fmem[b])";
if (id == 1697) return "f_cmplt(reg[dest],fmem[a],freg[b])";
if (id == 1698) return "f_cmplt(reg[dest],fmem[a],fmem[b])";
if (id == 1699) return "f_cmplt(mem[dest],freg[a],freg[b])";
if (id == 1700) return "f_cmplt(mem[dest],freg[a],fmem[b])";
if (id == 1701) return "f_cmplt(mem[dest],fmem[a],freg[b])";
if (id == 1702) return "f_cmplt(mem[dest],fmem[a],fmem[b])";
if (id == 1703) return "f_cmpgt(reg[dest],freg[a],freg[b])";
if (id == 1704) return "f_cmpgt(reg[dest],freg[a],fmem[b])";
if (id == 1705) return "f_cmpgt(reg[dest],fmem[a],freg[b])";
if (id == 1706) return "f_cmpgt(reg[dest],fmem[a],fmem[b])";
if (id == 1707) return "f_cmpgt(mem[dest],freg[a],freg[b])";
if (id == 1708) return "f_cmpgt(mem[dest],freg[a],fmem[b])";
if (id == 1709) return "f_cmpgt(mem[dest],fmem[a],freg[b])";
if (id == 1710) return "f_cmpgt(mem[dest],fmem[a],fmem[b])";
if (id == 1711) return "f_cmple(reg[dest],freg[a],freg[b])";
if (id == 1712) return "f_cmple(reg[dest],freg[a],fmem[b])";
if (id == 1713) return "f_cmple(reg[dest],fmem[a],freg[b])";
if (id == 1714) return "f_cmple(reg[dest],fmem[a],fmem[b])";
if (id == 1715) return "f_cmple(mem[dest],freg[a],freg[b])";
if (id == 1716) return "f_cmple(mem[dest],freg[a],fmem[b])";
if (id == 1717) return "f_cmple(mem[dest],fmem[a],freg[b])";
if (id == 1718) return "f_cmple(mem[dest],fmem[a],fmem[b])";
if (id == 1719) return "f_cmpge(reg[dest],freg[a],freg[b])";
if (id == 1720) return "f_cmpge(reg[dest],freg[a],fmem[b])";
if (id == 1721) return "f_cmpge(reg[dest],fmem[a],freg[b])";
if (id == 1722) return "f_cmpge(reg[dest],fmem[a],fmem[b])";
if (id == 1723) return "f_cmpge(mem[dest],freg[a],freg[b])";
if (id == 1724) return "f_cmpge(mem[dest],freg[a],fmem[b])";
if (id == 1725) return "f_cmpge(mem[dest],fmem[a],freg[b])";
if (id == 1726) return "f_cmpge(mem[dest],fmem[a],fmem[b])";
if (id == 1727) return "f_cmpnlt(reg[dest],freg[a],freg[b])";
if (id == 1728) return "f_cmpnlt(reg[dest],freg[a],fmem[b])";
if (id == 1729) return "f_cmpnlt(reg[dest],fmem[a],freg[b])";
if (id == 1730) return "f_cmpnlt(reg[dest],fmem[a],fmem[b])";
if (id == 1731) return "f_cmpnlt(mem[dest],freg[a],freg[b])";
if (id == 1732) return "f_cmpnlt(mem[dest],freg[a],fmem[b])";
if (id == 1733) return "f_cmpnlt(mem[dest],fmem[a],freg[b])";
if (id == 1734) return "f_cmpnlt(mem[dest],fmem[a],fmem[b])";
if (id == 1735) return "f_cmpngt(reg[dest],freg[a],freg[b])";
if (id == 1736) return "f_cmpngt(reg[dest],freg[a],fmem[b])";
if (id == 1737) return "f_cmpngt(reg[dest],fmem[a],freg[b])";
if (id == 1738) return "f_cmpngt(reg[dest],fmem[a],fmem[b])";
if (id == 1739) return "f_cmpngt(mem[dest],freg[a],freg[b])";
if (id == 1740) return "f_cmpngt(mem[dest],freg[a],fmem[b])";
if (id == 1741) return "f_cmpngt(mem[dest],fmem[a],freg[b])";
if (id == 1742) return "f_cmpngt(mem[dest],fmem[a],fmem[b])";
if (id == 1743) return "f_cmpunord(reg[dest],freg[a],freg[b])";
if (id == 1744) return "f_cmpunord(reg[dest],freg[a],fmem[b])";
if (id == 1745) return "f_cmpunord(reg[dest],fmem[a],freg[b])";
if (id == 1746) return "f_cmpunord(reg[dest],fmem[a],fmem[b])";
if (id == 1747) return "f_cmpunord(mem[dest],freg[a],freg[b])";
if (id == 1748) return "f_cmpunord(mem[dest],freg[a],fmem[b])";
if (id == 1749) return "f_cmpunord(mem[dest],fmem[a],freg[b])";
if (id == 1750) return "f_cmpunord(mem[dest],fmem[a],fmem[b])";
if (id == 1751) return "f_i2f(freg[dest],reg[src])";
if (id == 1752) return "f_i2f(fmem[dest],reg[src])";
if (id == 1753) return "f_i2f(freg[dest],mem[src])";
if (id == 1754) return "f_i2f(fmem[dest],mem[src])";
if (id == 1755) return "f_f2i(reg[dest],freg[src])";
if (id == 1756) return "f_f2i(mem[dest],freg[src])";
if (id == 1757) return "f_f2i(reg[dest],fmem[src])";
if (id == 1758) return "f_f2i(mem[dest],fmem[src])";
if (id == 1759) return "f_mov(freg[dest],reg[src])";
if (id == 1760) return "f_mov(reg[dest],freg[src])";
if (id == 1761) return "f_mov(freg[dest],freg[src])";
    #undef F
    return "";
  }
  static string reg2str(int id)
  {
    int cur_id=0;
    #define F(REG)if(id==cur_id++)return #REG;
    DEF_PRO_REGISTERS(F);
    #undef F
    return "[... error in reg2str ...]";
  }
  string ptrreg2str(int id){
    return "ptr["+reg2str(id)+"]";
  }
  string mem2str(int id){return "mem["+IToS(id)+"]";}
  #undef reg
  #undef mem
  string cmd2str(t_cmd cmd)
  {
    auto s=cmd2body(cmd.id);
    auto sxraw=[](string s,string b){return s+"["+b+"]";};
    auto sxreg=[](string s,string b){return s+"["+b+"]";};
    auto sxptr=[](string s,string b){return s+"("+b+")";};
    auto sxmem=[](string s,string b){return s+"["+b+"]";};
    auto sxfraw  = [](string s, string b) { return s + "[" + b + "]"; };
    auto sxreg32 = [](string s, string b) { return s + "[" + b + "]"; };
    auto sxxmm   = [](string s, string b) { return s + "[" + b + "]"; };
    auto sxmem32 = [](string s, string b) { return s + "[" + b + "]"; };
    auto sxfmem  = [](string s, string b) { return s + "[" + b + "]"; };
    #define PRO_F(CMD,CONV,dest)s=join(split(s,sx##CMD(#CMD,#dest)),CONV(__if_not_exists(t_cmd::dest){cmd.a}__if_exists(t_cmd::dest){cmd.dest}));
    #define LIST(CMD,CONV,F)F(CMD,CONV,dest)F(CMD,CONV,src)F(CMD,CONV,a)F(CMD,CONV,b)
    LIST(raw,IToS,PRO_F);
    LIST(reg,reg2str,PRO_F);
    LIST(ptr,ptrreg2str,PRO_F);
    LIST(mem,mem2str,PRO_F);
    LIST(fraw,  IToS,     PRO_F);
    LIST(reg32, reg2str,  PRO_F);
    LIST(xmm,   freg2str, PRO_F);
    LIST(mem32, mem2str,  PRO_F);
    LIST(fmem,  mem2str,  PRO_F);
    #undef LIST
    #undef PRO_F
    s=join(split(s,"+-"),"-");
    return s;
  }
  struct t_raw_const{__forceinline int operator[](int value)const{return value;}};
  struct t_ptr_proxy{vector<int>&mem;__forceinline int&operator[](int addr)const{return mem[addr];}};
  void new_exec(const t_cmd&cmd)
  {
    static const t_raw_const raw;static const t_ptr_proxy ptr={mem};
    static const t_fraw_const fraw;
    #define reg preg
    #define mem pmem
    #define freg pfreg
    #define fmem pfmem
    auto&dest=cmd.dest;auto&dst=cmd.dest;
    auto&src=cmd.a;
    auto&a=cmd.a;
    auto&b=cmd.b;
    int cur_id=0;
    const int base_counter=__COUNTER__+1; 
    switch(cmd.id)
    {
      #define ptr(REG)pmem[reg[REG]]
      #define fptr(REG) pfmem[reg[REG]]
      #define F(BODY)case __COUNTER__-base_counter:{BODY;break;};;
      CMDS(F);
case 1449: { f_mov(freg[dest],freg[src]); break; }
case 1450: { f_mov(freg[dest],fmem[src]); break; }
case 1451: { f_mov(freg[dest],fraw[src]); break; }
case 1452: { f_mov(freg[dest],fptr(src)); break; }
case 1453: { f_mov(fmem[dest],freg[src]); break; }
case 1454: { f_mov(fmem[dest],fmem[src]); break; }
case 1455: { f_mov(fmem[dest],fraw[src]); break; }
case 1456: { f_mov(fptr(dest),freg[src]); break; }
case 1457: { f_add(freg[dest],freg[a],freg[b]); break; }
case 1458: { f_add(freg[dest],freg[a],fmem[b]); break; }
case 1459: { f_add(freg[dest],freg[a],fraw[b]); break; }
case 1460: { f_add(freg[dest],fmem[a],freg[b]); break; }
case 1461: { f_add(freg[dest],fmem[a],fmem[b]); break; }
case 1462: { f_add(freg[dest],fmem[a],fraw[b]); break; }
case 1463: { f_add(fmem[dest],freg[a],freg[b]); break; }
case 1464: { f_add(fmem[dest],freg[a],fmem[b]); break; }
case 1465: { f_add(fmem[dest],freg[a],fraw[b]); break; }
case 1466: { f_add(fmem[dest],fmem[a],freg[b]); break; }
case 1467: { f_add(fmem[dest],fmem[a],fmem[b]); break; }
case 1468: { f_add(fmem[dest],fmem[a],fraw[b]); break; }
case 1469: { f_sub(freg[dest],freg[a],freg[b]); break; }
case 1470: { f_sub(freg[dest],freg[a],fmem[b]); break; }
case 1471: { f_sub(freg[dest],freg[a],fraw[b]); break; }
case 1472: { f_sub(freg[dest],fmem[a],freg[b]); break; }
case 1473: { f_sub(freg[dest],fmem[a],fmem[b]); break; }
case 1474: { f_sub(freg[dest],fmem[a],fraw[b]); break; }
case 1475: { f_sub(fmem[dest],freg[a],freg[b]); break; }
case 1476: { f_sub(fmem[dest],freg[a],fmem[b]); break; }
case 1477: { f_sub(fmem[dest],freg[a],fraw[b]); break; }
case 1478: { f_sub(fmem[dest],fmem[a],freg[b]); break; }
case 1479: { f_sub(fmem[dest],fmem[a],fmem[b]); break; }
case 1480: { f_sub(fmem[dest],fmem[a],fraw[b]); break; }
case 1481: { f_mul(freg[dest],freg[a],freg[b]); break; }
case 1482: { f_mul(freg[dest],freg[a],fmem[b]); break; }
case 1483: { f_mul(freg[dest],freg[a],fraw[b]); break; }
case 1484: { f_mul(freg[dest],fmem[a],freg[b]); break; }
case 1485: { f_mul(freg[dest],fmem[a],fmem[b]); break; }
case 1486: { f_mul(freg[dest],fmem[a],fraw[b]); break; }
case 1487: { f_mul(fmem[dest],freg[a],freg[b]); break; }
case 1488: { f_mul(fmem[dest],freg[a],fmem[b]); break; }
case 1489: { f_mul(fmem[dest],freg[a],fraw[b]); break; }
case 1490: { f_mul(fmem[dest],fmem[a],freg[b]); break; }
case 1491: { f_mul(fmem[dest],fmem[a],fmem[b]); break; }
case 1492: { f_mul(fmem[dest],fmem[a],fraw[b]); break; }
case 1493: { f_div(freg[dest],freg[a],freg[b]); break; }
case 1494: { f_div(freg[dest],freg[a],fmem[b]); break; }
case 1495: { f_div(freg[dest],freg[a],fraw[b]); break; }
case 1496: { f_div(freg[dest],fmem[a],freg[b]); break; }
case 1497: { f_div(freg[dest],fmem[a],fmem[b]); break; }
case 1498: { f_div(freg[dest],fmem[a],fraw[b]); break; }
case 1499: { f_div(fmem[dest],freg[a],freg[b]); break; }
case 1500: { f_div(fmem[dest],freg[a],fmem[b]); break; }
case 1501: { f_div(fmem[dest],freg[a],fraw[b]); break; }
case 1502: { f_div(fmem[dest],fmem[a],freg[b]); break; }
case 1503: { f_div(fmem[dest],fmem[a],fmem[b]); break; }
case 1504: { f_div(fmem[dest],fmem[a],fraw[b]); break; }
case 1505: { f_hypot(freg[dest],freg[a],freg[b]); break; }
case 1506: { f_hypot(freg[dest],freg[a],fmem[b]); break; }
case 1507: { f_hypot(freg[dest],freg[a],fraw[b]); break; }
case 1508: { f_hypot(freg[dest],fmem[a],freg[b]); break; }
case 1509: { f_hypot(freg[dest],fmem[a],fmem[b]); break; }
case 1510: { f_hypot(freg[dest],fmem[a],fraw[b]); break; }
case 1511: { f_hypot(fmem[dest],freg[a],freg[b]); break; }
case 1512: { f_hypot(fmem[dest],freg[a],fmem[b]); break; }
case 1513: { f_hypot(fmem[dest],freg[a],fraw[b]); break; }
case 1514: { f_hypot(fmem[dest],fmem[a],freg[b]); break; }
case 1515: { f_hypot(fmem[dest],fmem[a],fmem[b]); break; }
case 1516: { f_hypot(fmem[dest],fmem[a],fraw[b]); break; }
case 1517: { f_atan2(freg[dest],freg[a],freg[b]); break; }
case 1518: { f_atan2(freg[dest],freg[a],fmem[b]); break; }
case 1519: { f_atan2(freg[dest],freg[a],fraw[b]); break; }
case 1520: { f_atan2(freg[dest],fmem[a],freg[b]); break; }
case 1521: { f_atan2(freg[dest],fmem[a],fmem[b]); break; }
case 1522: { f_atan2(freg[dest],fmem[a],fraw[b]); break; }
case 1523: { f_atan2(fmem[dest],freg[a],freg[b]); break; }
case 1524: { f_atan2(fmem[dest],freg[a],fmem[b]); break; }
case 1525: { f_atan2(fmem[dest],freg[a],fraw[b]); break; }
case 1526: { f_atan2(fmem[dest],fmem[a],freg[b]); break; }
case 1527: { f_atan2(fmem[dest],fmem[a],fmem[b]); break; }
case 1528: { f_atan2(fmem[dest],fmem[a],fraw[b]); break; }
case 1529: { f_pow(freg[dest],freg[a],freg[b]); break; }
case 1530: { f_pow(freg[dest],freg[a],fmem[b]); break; }
case 1531: { f_pow(freg[dest],freg[a],fraw[b]); break; }
case 1532: { f_pow(freg[dest],fmem[a],freg[b]); break; }
case 1533: { f_pow(freg[dest],fmem[a],fmem[b]); break; }
case 1534: { f_pow(freg[dest],fmem[a],fraw[b]); break; }
case 1535: { f_pow(fmem[dest],freg[a],freg[b]); break; }
case 1536: { f_pow(fmem[dest],freg[a],fmem[b]); break; }
case 1537: { f_pow(fmem[dest],freg[a],fraw[b]); break; }
case 1538: { f_pow(fmem[dest],fmem[a],freg[b]); break; }
case 1539: { f_pow(fmem[dest],fmem[a],fmem[b]); break; }
case 1540: { f_pow(fmem[dest],fmem[a],fraw[b]); break; }
case 1541: { f_min(freg[dest],freg[a],freg[b]); break; }
case 1542: { f_min(freg[dest],freg[a],fmem[b]); break; }
case 1543: { f_min(freg[dest],freg[a],fraw[b]); break; }
case 1544: { f_min(freg[dest],fmem[a],freg[b]); break; }
case 1545: { f_min(freg[dest],fmem[a],fmem[b]); break; }
case 1546: { f_min(freg[dest],fmem[a],fraw[b]); break; }
case 1547: { f_min(fmem[dest],freg[a],freg[b]); break; }
case 1548: { f_min(fmem[dest],freg[a],fmem[b]); break; }
case 1549: { f_min(fmem[dest],freg[a],fraw[b]); break; }
case 1550: { f_min(fmem[dest],fmem[a],freg[b]); break; }
case 1551: { f_min(fmem[dest],fmem[a],fmem[b]); break; }
case 1552: { f_min(fmem[dest],fmem[a],fraw[b]); break; }
case 1553: { f_max(freg[dest],freg[a],freg[b]); break; }
case 1554: { f_max(freg[dest],freg[a],fmem[b]); break; }
case 1555: { f_max(freg[dest],freg[a],fraw[b]); break; }
case 1556: { f_max(freg[dest],fmem[a],freg[b]); break; }
case 1557: { f_max(freg[dest],fmem[a],fmem[b]); break; }
case 1558: { f_max(freg[dest],fmem[a],fraw[b]); break; }
case 1559: { f_max(fmem[dest],freg[a],freg[b]); break; }
case 1560: { f_max(fmem[dest],freg[a],fmem[b]); break; }
case 1561: { f_max(fmem[dest],freg[a],fraw[b]); break; }
case 1562: { f_max(fmem[dest],fmem[a],freg[b]); break; }
case 1563: { f_max(fmem[dest],fmem[a],fmem[b]); break; }
case 1564: { f_max(fmem[dest],fmem[a],fraw[b]); break; }
case 1565: { f_exp(freg[dest],freg[src]); break; }
case 1566: { f_exp(freg[dest],fmem[src]); break; }
case 1567: { f_exp(freg[dest],fraw[src]); break; }
case 1568: { f_exp(fmem[dest],freg[src]); break; }
case 1569: { f_exp(fmem[dest],fmem[src]); break; }
case 1570: { f_exp(fmem[dest],fraw[src]); break; }
case 1571: { f_log(freg[dest],freg[src]); break; }
case 1572: { f_log(freg[dest],fmem[src]); break; }
case 1573: { f_log(freg[dest],fraw[src]); break; }
case 1574: { f_log(fmem[dest],freg[src]); break; }
case 1575: { f_log(fmem[dest],fmem[src]); break; }
case 1576: { f_log(fmem[dest],fraw[src]); break; }
case 1577: { f_log2(freg[dest],freg[src]); break; }
case 1578: { f_log2(freg[dest],fmem[src]); break; }
case 1579: { f_log2(freg[dest],fraw[src]); break; }
case 1580: { f_log2(fmem[dest],freg[src]); break; }
case 1581: { f_log2(fmem[dest],fmem[src]); break; }
case 1582: { f_log2(fmem[dest],fraw[src]); break; }
case 1583: { f_log10(freg[dest],freg[src]); break; }
case 1584: { f_log10(freg[dest],fmem[src]); break; }
case 1585: { f_log10(freg[dest],fraw[src]); break; }
case 1586: { f_log10(fmem[dest],freg[src]); break; }
case 1587: { f_log10(fmem[dest],fmem[src]); break; }
case 1588: { f_log10(fmem[dest],fraw[src]); break; }
case 1589: { f_exp2(freg[dest],freg[src]); break; }
case 1590: { f_exp2(freg[dest],fmem[src]); break; }
case 1591: { f_exp2(freg[dest],fraw[src]); break; }
case 1592: { f_exp2(fmem[dest],freg[src]); break; }
case 1593: { f_exp2(fmem[dest],fmem[src]); break; }
case 1594: { f_exp2(fmem[dest],fraw[src]); break; }
case 1595: { f_sin(freg[dest],freg[src]); break; }
case 1596: { f_sin(freg[dest],fmem[src]); break; }
case 1597: { f_sin(freg[dest],fraw[src]); break; }
case 1598: { f_sin(fmem[dest],freg[src]); break; }
case 1599: { f_sin(fmem[dest],fmem[src]); break; }
case 1600: { f_sin(fmem[dest],fraw[src]); break; }
case 1601: { f_cos(freg[dest],freg[src]); break; }
case 1602: { f_cos(freg[dest],fmem[src]); break; }
case 1603: { f_cos(freg[dest],fraw[src]); break; }
case 1604: { f_cos(fmem[dest],freg[src]); break; }
case 1605: { f_cos(fmem[dest],fmem[src]); break; }
case 1606: { f_cos(fmem[dest],fraw[src]); break; }
case 1607: { f_tan(freg[dest],freg[src]); break; }
case 1608: { f_tan(freg[dest],fmem[src]); break; }
case 1609: { f_tan(freg[dest],fraw[src]); break; }
case 1610: { f_tan(fmem[dest],freg[src]); break; }
case 1611: { f_tan(fmem[dest],fmem[src]); break; }
case 1612: { f_tan(fmem[dest],fraw[src]); break; }
case 1613: { f_asin(freg[dest],freg[src]); break; }
case 1614: { f_asin(freg[dest],fmem[src]); break; }
case 1615: { f_asin(freg[dest],fraw[src]); break; }
case 1616: { f_asin(fmem[dest],freg[src]); break; }
case 1617: { f_asin(fmem[dest],fmem[src]); break; }
case 1618: { f_asin(fmem[dest],fraw[src]); break; }
case 1619: { f_acos(freg[dest],freg[src]); break; }
case 1620: { f_acos(freg[dest],fmem[src]); break; }
case 1621: { f_acos(freg[dest],fraw[src]); break; }
case 1622: { f_acos(fmem[dest],freg[src]); break; }
case 1623: { f_acos(fmem[dest],fmem[src]); break; }
case 1624: { f_acos(fmem[dest],fraw[src]); break; }
case 1625: { f_atan(freg[dest],freg[src]); break; }
case 1626: { f_atan(freg[dest],fmem[src]); break; }
case 1627: { f_atan(freg[dest],fraw[src]); break; }
case 1628: { f_atan(fmem[dest],freg[src]); break; }
case 1629: { f_atan(fmem[dest],fmem[src]); break; }
case 1630: { f_atan(fmem[dest],fraw[src]); break; }
case 1631: { f_sqrt(freg[dest],freg[src]); break; }
case 1632: { f_sqrt(freg[dest],fmem[src]); break; }
case 1633: { f_sqrt(freg[dest],fraw[src]); break; }
case 1634: { f_sqrt(fmem[dest],freg[src]); break; }
case 1635: { f_sqrt(fmem[dest],fmem[src]); break; }
case 1636: { f_sqrt(fmem[dest],fraw[src]); break; }
case 1637: { f_cbrt(freg[dest],freg[src]); break; }
case 1638: { f_cbrt(freg[dest],fmem[src]); break; }
case 1639: { f_cbrt(freg[dest],fraw[src]); break; }
case 1640: { f_cbrt(fmem[dest],freg[src]); break; }
case 1641: { f_cbrt(fmem[dest],fmem[src]); break; }
case 1642: { f_cbrt(fmem[dest],fraw[src]); break; }
case 1643: { f_abs(freg[dest],freg[src]); break; }
case 1644: { f_abs(freg[dest],fmem[src]); break; }
case 1645: { f_abs(freg[dest],fraw[src]); break; }
case 1646: { f_abs(fmem[dest],freg[src]); break; }
case 1647: { f_abs(fmem[dest],fmem[src]); break; }
case 1648: { f_abs(fmem[dest],fraw[src]); break; }
case 1649: { f_neg(freg[dest],freg[src]); break; }
case 1650: { f_neg(freg[dest],fmem[src]); break; }
case 1651: { f_neg(freg[dest],fraw[src]); break; }
case 1652: { f_neg(fmem[dest],freg[src]); break; }
case 1653: { f_neg(fmem[dest],fmem[src]); break; }
case 1654: { f_neg(fmem[dest],fraw[src]); break; }
case 1655: { f_floor(freg[dest],freg[src]); break; }
case 1656: { f_floor(freg[dest],fmem[src]); break; }
case 1657: { f_floor(freg[dest],fraw[src]); break; }
case 1658: { f_floor(fmem[dest],freg[src]); break; }
case 1659: { f_floor(fmem[dest],fmem[src]); break; }
case 1660: { f_floor(fmem[dest],fraw[src]); break; }
case 1661: { f_ceil(freg[dest],freg[src]); break; }
case 1662: { f_ceil(freg[dest],fmem[src]); break; }
case 1663: { f_ceil(freg[dest],fraw[src]); break; }
case 1664: { f_ceil(fmem[dest],freg[src]); break; }
case 1665: { f_ceil(fmem[dest],fmem[src]); break; }
case 1666: { f_ceil(fmem[dest],fraw[src]); break; }
case 1667: { f_round(freg[dest],freg[src]); break; }
case 1668: { f_round(freg[dest],fmem[src]); break; }
case 1669: { f_round(freg[dest],fraw[src]); break; }
case 1670: { f_round(fmem[dest],freg[src]); break; }
case 1671: { f_round(fmem[dest],fmem[src]); break; }
case 1672: { f_round(fmem[dest],fraw[src]); break; }
case 1673: { f_trunc(freg[dest],freg[src]); break; }
case 1674: { f_trunc(freg[dest],fmem[src]); break; }
case 1675: { f_trunc(freg[dest],fraw[src]); break; }
case 1676: { f_trunc(fmem[dest],freg[src]); break; }
case 1677: { f_trunc(fmem[dest],fmem[src]); break; }
case 1678: { f_trunc(fmem[dest],fraw[src]); break; }
case 1679: { f_cmpeq(reg[dest],freg[a],freg[b]); break; }
case 1680: { f_cmpeq(reg[dest],freg[a],fmem[b]); break; }
case 1681: { f_cmpeq(reg[dest],fmem[a],freg[b]); break; }
case 1682: { f_cmpeq(reg[dest],fmem[a],fmem[b]); break; }
case 1683: { f_cmpeq(mem[dest],freg[a],freg[b]); break; }
case 1684: { f_cmpeq(mem[dest],freg[a],fmem[b]); break; }
case 1685: { f_cmpeq(mem[dest],fmem[a],freg[b]); break; }
case 1686: { f_cmpeq(mem[dest],fmem[a],fmem[b]); break; }
case 1687: { f_cmpneq(reg[dest],freg[a],freg[b]); break; }
case 1688: { f_cmpneq(reg[dest],freg[a],fmem[b]); break; }
case 1689: { f_cmpneq(reg[dest],fmem[a],freg[b]); break; }
case 1690: { f_cmpneq(reg[dest],fmem[a],fmem[b]); break; }
case 1691: { f_cmpneq(mem[dest],freg[a],freg[b]); break; }
case 1692: { f_cmpneq(mem[dest],freg[a],fmem[b]); break; }
case 1693: { f_cmpneq(mem[dest],fmem[a],freg[b]); break; }
case 1694: { f_cmpneq(mem[dest],fmem[a],fmem[b]); break; }
case 1695: { f_cmplt(reg[dest],freg[a],freg[b]); break; }
case 1696: { f_cmplt(reg[dest],freg[a],fmem[b]); break; }
case 1697: { f_cmplt(reg[dest],fmem[a],freg[b]); break; }
case 1698: { f_cmplt(reg[dest],fmem[a],fmem[b]); break; }
case 1699: { f_cmplt(mem[dest],freg[a],freg[b]); break; }
case 1700: { f_cmplt(mem[dest],freg[a],fmem[b]); break; }
case 1701: { f_cmplt(mem[dest],fmem[a],freg[b]); break; }
case 1702: { f_cmplt(mem[dest],fmem[a],fmem[b]); break; }
case 1703: { f_cmpgt(reg[dest],freg[a],freg[b]); break; }
case 1704: { f_cmpgt(reg[dest],freg[a],fmem[b]); break; }
case 1705: { f_cmpgt(reg[dest],fmem[a],freg[b]); break; }
case 1706: { f_cmpgt(reg[dest],fmem[a],fmem[b]); break; }
case 1707: { f_cmpgt(mem[dest],freg[a],freg[b]); break; }
case 1708: { f_cmpgt(mem[dest],freg[a],fmem[b]); break; }
case 1709: { f_cmpgt(mem[dest],fmem[a],freg[b]); break; }
case 1710: { f_cmpgt(mem[dest],fmem[a],fmem[b]); break; }
case 1711: { f_cmple(reg[dest],freg[a],freg[b]); break; }
case 1712: { f_cmple(reg[dest],freg[a],fmem[b]); break; }
case 1713: { f_cmple(reg[dest],fmem[a],freg[b]); break; }
case 1714: { f_cmple(reg[dest],fmem[a],fmem[b]); break; }
case 1715: { f_cmple(mem[dest],freg[a],freg[b]); break; }
case 1716: { f_cmple(mem[dest],freg[a],fmem[b]); break; }
case 1717: { f_cmple(mem[dest],fmem[a],freg[b]); break; }
case 1718: { f_cmple(mem[dest],fmem[a],fmem[b]); break; }
case 1719: { f_cmpge(reg[dest],freg[a],freg[b]); break; }
case 1720: { f_cmpge(reg[dest],freg[a],fmem[b]); break; }
case 1721: { f_cmpge(reg[dest],fmem[a],freg[b]); break; }
case 1722: { f_cmpge(reg[dest],fmem[a],fmem[b]); break; }
case 1723: { f_cmpge(mem[dest],freg[a],freg[b]); break; }
case 1724: { f_cmpge(mem[dest],freg[a],fmem[b]); break; }
case 1725: { f_cmpge(mem[dest],fmem[a],freg[b]); break; }
case 1726: { f_cmpge(mem[dest],fmem[a],fmem[b]); break; }
case 1727: { f_cmpnlt(reg[dest],freg[a],freg[b]); break; }
case 1728: { f_cmpnlt(reg[dest],freg[a],fmem[b]); break; }
case 1729: { f_cmpnlt(reg[dest],fmem[a],freg[b]); break; }
case 1730: { f_cmpnlt(reg[dest],fmem[a],fmem[b]); break; }
case 1731: { f_cmpnlt(mem[dest],freg[a],freg[b]); break; }
case 1732: { f_cmpnlt(mem[dest],freg[a],fmem[b]); break; }
case 1733: { f_cmpnlt(mem[dest],fmem[a],freg[b]); break; }
case 1734: { f_cmpnlt(mem[dest],fmem[a],fmem[b]); break; }
case 1735: { f_cmpngt(reg[dest],freg[a],freg[b]); break; }
case 1736: { f_cmpngt(reg[dest],freg[a],fmem[b]); break; }
case 1737: { f_cmpngt(reg[dest],fmem[a],freg[b]); break; }
case 1738: { f_cmpngt(reg[dest],fmem[a],fmem[b]); break; }
case 1739: { f_cmpngt(mem[dest],freg[a],freg[b]); break; }
case 1740: { f_cmpngt(mem[dest],freg[a],fmem[b]); break; }
case 1741: { f_cmpngt(mem[dest],fmem[a],freg[b]); break; }
case 1742: { f_cmpngt(mem[dest],fmem[a],fmem[b]); break; }
case 1743: { f_cmpunord(reg[dest],freg[a],freg[b]); break; }
case 1744: { f_cmpunord(reg[dest],freg[a],fmem[b]); break; }
case 1745: { f_cmpunord(reg[dest],fmem[a],freg[b]); break; }
case 1746: { f_cmpunord(reg[dest],fmem[a],fmem[b]); break; }
case 1747: { f_cmpunord(mem[dest],freg[a],freg[b]); break; }
case 1748: { f_cmpunord(mem[dest],freg[a],fmem[b]); break; }
case 1749: { f_cmpunord(mem[dest],fmem[a],freg[b]); break; }
case 1750: { f_cmpunord(mem[dest],fmem[a],fmem[b]); break; }
case 1751: { f_i2f(freg[dest],reg[src]); break; }
case 1752: { f_i2f(fmem[dest],reg[src]); break; }
case 1753: { f_i2f(freg[dest],mem[src]); break; }
case 1754: { f_i2f(fmem[dest],mem[src]); break; }
case 1755: { f_f2i(reg[dest],freg[src]); break; }
case 1756: { f_f2i(mem[dest],freg[src]); break; }
case 1757: { f_f2i(reg[dest],fmem[src]); break; }
case 1758: { f_f2i(mem[dest],fmem[src]); break; }
case 1759: { f_mov(freg[dest],reg[src]); break; }
case 1760: { f_mov(reg[dest],freg[src]); break; }
case 1761: { f_mov(freg[dest],freg[src]); break; }
      #undef F
      #undef ptr
    }
    #undef fptr
  }
  string ip2str(int ip)
  {
    if(!qap_check_id(arr2str,ip))return qap_check_id(arr,ip)?cmd2str(arr[ip]):"...[ip="+IToS(ip)+"]...";
    return arr2str[ip];
  }
  void sim_n(int n)
  {
    for(int i=0;i<n;i++)
    {
      auto ip=reg[eip]++;
      if(0)if(total_iters>=0)
      {
        total_iters++;
        auto f=[](string s,int n)->string{pad_bef(s,n);return s;};
        auto r=[&](int xxx){return f(IToS(reg[xxx]),6);};
        auto comment=[](string s){return "/* "+s+" */  ";};
        auto d=comment(f(IToS(reg[debug_depth]),3))+ip2str(ip);pad(d,60);
        auto s=d+" // "+r(ebp)+"  "+r(esp)+" ;  "+(reg[ebp]==dno?"dno":ip2str(mem[reg[ebp]+1]-1));
        qap_add_back(iplog)=s;
        int gg=1;
      }
      //if(651==total_iters){
      //  fuck_u_debugger();
      //}
      //if(ip==818){
      //  auto cmd=ip2str(ip);
      //  int gg=1;
      //}
      if(0)if(!qap_check_id(arr,ip))QapNoWay();
      //static bool need_debug=true;
      //#define F(offset)ip2str(ip+(offset));
      //string cmdprev2=F(-2);
      //string cmdprev1=F(-1);
      //string cmdthis0=F(-0);//---
      //string cmdnext1=F(+1);
      //string cmdnext2=F(+2);
      //string cmdnext3=F(+3);
      //string cmdnext4=F(+4);
      //#undef F
      //if(this->reg[cmd_counter]==260||this->reg[cmd_counter]==1060){
      //  int gg=1;
      //}
      //if(reg[debug_depth]==3){
      //  int gg=1;
      //  if(mem[reg[ebp]-2]==3){
      //    int gg=1;
      //  }
      //}
      //if(reg[debug_depth]==2){
      //  int gg=1;
      //}
      //if(reg[debug_depth]==1){
      //  int gg=1;
      //}
      //if(reg[debug_depth]==0){
      //  int gg=1;
      //}
      //if(cmdprev1=="call(\"streq\")"){
      //  int gg=1;
      //}
      //if(cmdprev1=="call(\"get_int\")"){
      //  int gg=1;
      //}
      //if(cmdprev1=="call(\"get_byte\")"){
      //  int gg=1;
      //}
      new_exec(arr[ip]);
      reg[cmd_counter]++;
      //if(preg[esp]<dno/4||preg[esp]>dno){
      //  preg[err]=31458;
      //  int gg=1;
      //}
    }
  }
  void sim_till_err()
  {
    auto*parr=arr.data();
    for(;!reg[err];){
      auto ip=reg[eip]++;
      new_exec(parr[ip]);
      reg[cmd_counter]++;
      //if(preg[esp]<dno/4||preg[esp]>dno){
      //  preg[err]=31458;
      //  int gg=1;
      //}
    }
    int gg=1;
  }
  #undef void
  static int max_str_size_in_vec_of_str(const vector<string>&arr){int max=-1;for(int i=0;i<arr.size();i++)max=std::max<int>(max,arr[i].size());return max;}
  static void vec_pad(vector<string>&arr,int pad_to){for(int i=0;i<arr.size();i++)pad(arr[i],pad_to);}
 
  #ifndef CL_WITHOUT_ASM_APP
  #include "pro_app_build_impl.inl"
  struct t_mash_code_provider:public t_app_builder
  {
    void proc(const string&s){label(s);}
    #define REG_SCOPE()t_reg_scope scope(this);
    struct t_reg_scope{
      t_app_builder*p;
      #define F(REG)p->push(reg[REG]);
      t_reg_scope(t_app_builder*p):p(p){t_reg reg(p->ctti);F(eax)F(ebx)F(ecx)F(edx)}
      #undef F
      #define F(REG)p->pop(reg[REG]);
     ~t_reg_scope(){t_reg reg(p->ctti);F(edx)F(ecx)F(ebx)F(eax)}
      #undef F
      #undef LIST
    };

    #define DEF_PRO_PROXY_REG(NAME)auto&NAME=reg[::NAME];

    void move_from(t_mash_code_provider*other){
      auto&arr=other->out;
      for(int i=0;i<arr.size();i++)qap_add_back(out)=std::move(arr[i]);
    }

    int calc_header_size(){int int_size=ctti.type2size("int");return int_size+int_size;}// esp_old=esp;push(eip); push(ebp);return abs(esp_old-esp);
    int get_header_size(){static int header_size=calc_header_size();return header_size;}

    struct t_proc_scope{
      typedef t_mash_code_provider t_prov;
      string name;
      int&pos_param;
      t_prov*prov;
      t_proc_scope(t_prov*prov,const string&name,int&pos_param):prov(prov),name(name),pos_param(pos_param){start();}
      ~t_proc_scope(){finish();}
      int get_params_size(const vector<string>&arr){
        int out=0;
        for(int i=0;i<arr.size();i++){
          auto&ex=arr[i];
          out+=prov->ctti.type2size(ex);
        }
        return out;
      }
      int get_params_size(const string&s){return get_params_size(split(s,","));}
      void start(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        if(split(name,"(").size()>1)
        {
          //pos_param+=
          pos_param=get_params_size(split(split(name,"(")[1],")")[0]);
        }
        prov->proc(name);
        prov->push(ebp);
        prov->mov(ebp,esp);
      }
      void finish(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        prov->label(name+"::ret");
        prov->mov(esp,ebp);
        prov->pop(ebp);
        prov->ret();
      }
      struct t_ret{
        t_proc_scope*owner;
        t_ret(t_proc_scope*owner):owner(owner){};
        void operator()(){owner->prov->jmp(owner->name+"::ret");}
      };
    };

    struct t_var_scope{
      typedef t_mash_code_provider t_prov;
      int&pos_var;
      t_prov*prov;
      int size;
      t_var_scope(t_prov*prov,int&pos_var,int size):prov(prov),pos_var(pos_var),size(size){start();}
      ~t_var_scope(){finish();}
      void start(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        pos_var+=size;
        if(1==size){prov->dec(esp);}else{prov->sub(esp,size);}
      }
      void finish(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        pos_var-=size;
        if(1==size){prov->inc(esp);}else{prov->add(esp,size);}
      }
    };

    struct t_caller_scope{
      typedef t_mash_code_provider t_prov;
      int&pos_var;
      t_prov*prov;
      int old_pos;
      t_caller_scope(t_prov*prov,int&pos_var):prov(prov),pos_var(pos_var){start();}
      ~t_caller_scope(){finish();}
      void start(){
        old_pos=pos_var;
        prov->esp_info.caller_scope_bef();
      }
      //static bool mode(){return file_get_contents("caller_scope_mode.txt").size();}
      void finish(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        prov->esp_info.caller_scope_aft();
        //static const int k=mode()?+1:-1;
        QapAssert(pos_var==old_pos);
        prov->add(esp,old_pos-pos_var+prov->esp_info.n);
      }
    };
    struct t_loop_scope{
      typedef t_mash_code_provider t_prov;
      t_prov*prov;
      int beg_eip;
      t_loop_scope(t_prov*prov):prov(prov){start();}
      ~t_loop_scope(){finish();}
      void start(){
        beg_eip=prov->out.size();
      }
      void finish(){
        auto&ctti=prov->ctti;
        #include "asm_header.inl"
        prov->loop(beg_eip);
      }
    };
    struct t_result{
      t_ctti&ctti;
      int phs;
      int&pos_param;
      string type;
      int offset;
      t_result(t_ctti&ctti,int phs,int&pos_param,const string&type):ctti(ctti),phs(phs),pos_param(pos_param),type(type),offset(0){start();}
      void reserve_mem_for_result(const string&type){pos_param+=ctti.type2size(type);}
      void start(){
        reserve_mem_for_result("int");
        pos_param-=ctti.type2size("int");
        offset=pos_param;
      }
      t_ptr_reg_offset get_presult(){
        #include "asm_header.inl"
        return ptr[ebp+(phs+offset)].set_type("int");
      }
    };
    #define LOOP_SCOPE()t_loop_scope loop_scope(this);
    #define CALLER_SCOPE()t_caller_scope caller_scope(this,pos_var);
    #define STRUCT(NAME)qap_add_back(ctti.structs).name=NAME;
    #define FIELD(TYPE,NAME)qap_add_back(ctti.structs.back().fields).set(TYPE,NAME);
    #define proc(NAME)int pos_member=0;int pos_var=0;int pos_param=0;t_proc_scope proc_scope(this,NAME,pos_param);t_proc_scope::t_ret ret(&proc_scope);
    #define VAR_THIS_PTR()VAR("int",this_ptr);mov(this_ptr,ecx);
    #define VAR(TYPE,NAME)t_var_scope varscope_##NAME(this,pos_var,ctti.type2size(TYPE));auto NAME=ptr[ebp-pos_var].set_type(TYPE);
    #define PARAM(TYPE,NAME)pos_param-=ctti.type2size(TYPE);QapAssert(pos_param>=0);auto NAME=ptr[ebp+(phs+pos_param)].set_type(TYPE);
    #define PARAM_RESULT(TYPE)t_result result(ctti,phs,pos_param,TYPE);//pos_param+=ctti.type2size(TYPE);PARAM(TYPE,result);
    #define MEMBER(TYPE,NAME)auto NAME=ptr[ecx+pos_member].set_type(TYPE);pos_member+=ctti.type2size(TYPE);
    void copy(t_ptr_reg_offset&dest,int src){
      QapAssert(dest.type=="int");
      mov(dest,src);
    }
    void copy(t_ptr_reg_offset&dest,t_reg&src){
      QapAssert(dest.type=="int");
      mov(dest,src);
    }
    void copy(t_result&dest,t_reg&src)
    {
      #include "asm_header.inl"
      mov(edx,dest.get_presult());
      auto res=ptr[edx+0].set_type(dest.type);
      copy(res,src);
    }
    void copy(t_result&dest,int src)
    {
      #include "asm_header.inl"
      mov(edx,dest.get_presult());
      auto res=ptr[edx+0].set_type(dest.type);
      copy(res,src);
    }
    void copy(t_result&dest,t_ptr_reg_offset&src)
    {
      #include "asm_header.inl"
      mov(edx,dest.get_presult());
      auto res=ptr[edx+0].set_type(dest.type);
      copy(res,src);
    }
    void copy(t_ptr_reg_offset&dest,t_ptr_reg_offset&src){
      QapAssert(dest.type==src.type);
      push(src);pop(dest);
      //auto n=ctti.type2size(dest.type);
      //auto tmpd=dest;tmpd.type="int";
      //auto tmps=src; tmps.type="int";
      //for(int i=0;i<n;i++){
      //  push(tmps);
      //  pop(tmpd);
      //  tmpd.offset++;
      //  tmps.offset++;
      //}
    }
    void pushlea(t_ptr_reg_offset&ref){
      auto&self=*(t_app_builder*)this;
      self.pushlea(ref);
      self.esp_info.n++;
    }
    void push(t_ptr_reg_offset&ref){
      auto&self=*(t_app_builder*)this;
      auto n=ctti.type2size(ref.type);
      auto tmp=ref;tmp.type="int";tmp.offset+=n;
      for(int i=0;i<n;i++){
        tmp.offset--;
        self.push(tmp);
      }
      self.esp_info.n+=n;
    }
    void push(int value){
      auto&self=*(t_app_builder*)this;
      self.push(value);
      self.esp_info.n++;
    }
    void push(t_machine::t_reg&value)
    {
      auto&self=*(t_app_builder*)this;
      self.push(value);
      self.esp_info.n++;
    }
    void check_pop_allowed(){QapAssert(!esp_info.inside_call_scope);}
    void pop()
    {
      check_pop_allowed();
      QapNoWay();
    }
    void pop(t_ptr_reg_offset&ref){
      check_pop_allowed();
      auto&self=*(t_app_builder*)this;
      auto n=ctti.type2size(ref.type);
      auto tmp=ref;tmp.type="int";
      for(int i=n-1;i>=0;i--){
        self.pop(tmp);
        tmp.offset++;
      }
    }
    void pop(int&value){
      check_pop_allowed();
      auto&self=*(t_app_builder*)this;
      self.pop(value);
    }
    void pop(t_machine::t_reg&value)
    {
      check_pop_allowed();
      auto&self=*(t_app_builder*)this;
      self.pop(value);
    }
    void asmogovno()
    {
      #include "asm_header.inl"
      int phs=get_header_size();
      //int forid=1000;
      //string s;
      //int gg=1;

      jmp("begin");

      if(1)
      {
        #include "asmogovno.inl"
      }else{
        {proc("func_new_main()"){
          ret();
        }}
      }
      ////---------------------
      label("begin");
      if(0)
      {
        mov(eax,0);
        mov(ebx,0);
        call("func_new_main()");
        add(esp,2);
      }else
      {
        int pos_var=0;
        VAR("int",var_eax);
        pushlea(var_eax);
        push(ecx);
        call("func_main(int)");
        add(esp,2);
        mov(eax,var_eax);
      }
      mov(err,1);
    }
    //void Less(t_ptr_reg_offset&flag,t_ptr_reg_offset&i,t_ptr_reg_offset&n){DEF_PRO_VSE_PIZDEC();mov(eax,i);mov(ebx,n);less(edx,eax,ebx);mov(flag,edx);}
  };

 void def_app_raw()
  {
    t_mash_code_provider prov;
    prov.asmogovno();
    arr=prov.get();
    labels.clear();
    {
      auto&out=prov.out;labels.resize(out.size());
      for(int i=0;i<out.size();i++){
        if(out[i]->is_lable())if(auto*p=(t_label*)out[i].get())labels[i]=p->name;
      }
    }
  }
  struct t_def_app_result{
    vector<string> out;vector<string> note;
  };
  t_def_app_result def_app()
  {
    def_app_raw();
    t_def_app_result result;auto&out=result.out;auto&note=result.note;
    for(int i=0;i<arr.size();i++){
      out.push_back(arr[i].to_source());
      auto cmd=cmd2str(arr[i]);
      if(cmd=="label()"){
        cmd="label(\""+labels[i]+"\")  //"+IToS(i);
      }
      auto f=[&](string&cmd,string bef,string aft){
        auto tmp=split(cmd,bef);
        if(tmp.size()>1){
          auto tmp2=split(tmp[1],aft);
          auto strid=tmp2[0];
          cmd=bef+"\""+labels[SToI(strid)]+"\""+aft+joinwithoutfirst(tmp2,aft);
        }
      };
      f(cmd,"call(",")");
      f(cmd,"jmp(",")");
      f(cmd,"jz(",",");
      f(cmd,"jnz(",",");
      qap_add_back(note)=" // "+cmd;
      qap_add_back(arr2str)=cmd;
    }
    int ms=max_str_size_in_vec_of_str(out);
    vec_pad(out,ms);
    for(int i=0;i<out.size();i++)out[i]+=note[i];
    string code=join(out,"\n"); // CODE <<--------------------------<<<<<<<<<<<<<<<<<-----------------
    file_put_contents("asm_app.txt.inl",code);
    file_put_contents("asm.txt.inl",join(arr2str,"\n"));
    num_of_registers;
    int end=code.size();
    return result;
  }
  #endif
  void load_mashkod(const string&mashkod="mashkod.txt")
  {
    auto fc=file_get_contents(mashkod);
    if(fc.empty())return;
    auto lines=split(fc,"\n");
    QapAssert(lines[0]=="/*");
    arr.clear();int id=-1;
    for(int i=0;i<lines.size();i++){
      auto&ex=lines[i];
      if(ex=="/*")continue;
      if(ex=="*/"){id=i;break;}
      qap_add_back(arr).from_nums(ex);
    }
    if(id<0)return;
    for(int i=id+1;i<lines.size();i++){
      auto&ex=lines[i];
      qap_add_back(arr2str)=lines[i];
    }
  }
  void load_mashkod_from_string(const string&fc){
    if(fc.empty())return;
    auto lines=split(fc,"\n");
    //QapAssert(lines[0]=="/*");
    arr.clear();int id=-1;
    for(int i=0;i<lines.size();i++){
      auto&ex=lines[i];
      if(ex.size()>=2&&ex[0]=='/'&&(ex[1]=='*'||ex[1]=='/'))continue;
      if(ex=="*/"){id=i;break;}
      qap_add_back(arr).from_nums(ex);
    }
    if(id<0)return;
    for(int i=id+1;i<lines.size();i++){
      auto&ex=lines[i];
      qap_add_back(arr2str)=lines[i];
    }
  }
  string get_mashkod()
  {
    vector<string> out;
    for(int i=0;i<arr.size();i++){
      out.push_back(arr[i].to_nums());//
    }
    return "/*\n"+join(out,"\n")+"\n*/\n"+join(arr2str,"\n");
  }
  static string joinwithoutfirst(const vector<string>&arr,const string&glue){
    auto tmp=arr;
    QapPopFront(tmp);
    return join(tmp,glue);
  }
  int write_to(int addr,const vector<int>&arr){for(int i=0;i<arr.size();i++)mem[addr+i]=arr[i];return addr+arr.size();}
  string read_str(int addr,int size){
    string out;
    if(size<=0)return out;
    out.resize(size*sizeof(int));
    int*p=(int*)&out[0];
    for(int i=0;i<size;i++){
      *p=mem[i+addr];
      p++;
    }
    return out;
  }
  static vector<int> str2arr(const string&s)
  {
    vector<int> out;
    out.resize(s.size()/4+Sign<int>(s.size()%4),0);
    //out[0]=s.size();
    if(s.empty())return out;
    char*p=(char*)&out[0];
    for(int i=0;i<s.size();i++){
      p[i]=s[i];
    }
    return out;
  }
};

struct t_on_init{
  t_on_init(){
    return;
    t_machine m;
    vector<string> out;
    for(int i=0;i<100000;i++){
      qap_add_back(out)=m.cmd2body(i);
      if(out.back().empty()){
        out.pop_back();
        break;
      }
    }
    string s=join(out,"\n");
    file_put_contents("cmds_3f.txt",s);
  }
} on_init;

inline float clamp01(float x){ return x < 0.f ? 0.f : (x > 1.f ? 1.f : x); }
inline uint8_t to_byte(float x){ return (uint8_t)(clamp01(x) * 255.f + 0.5f); }

inline void cross3(const float a[3], const float b[3], float out[3]){
    out[0] = a[1]*b[2] - a[2]*b[1];
    out[1] = a[2]*b[0] - a[0]*b[2];
    out[2] = a[0]*b[1] - a[1]*b[0];
}
inline float dot3(const float a[3], const float b[3]){
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}
inline void norm3(float v[3]){
    float len = std::sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if(len > 1e-8f){ float inv = 1.f/len; v[0]*=inv; v[1]*=inv; v[2]*=inv; }
}

struct qap_vertex{
  #define DEF_PRO_CLASSNAME()qap_vertex
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(QapColor,color,$)\
  ADD(vec2i,pos,$)\
  //===
  #include "defprovar.inl"
  //===
};
struct qap_mesh{
  #define DEF_PRO_CLASSNAME()qap_mesh
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vector<qap_vertex>,VA,$)\
  ADD(vector<int>,IA,$)\
  //===
  #include "defprovar.inl"
  //===
};
//static int doit=t_machine::main();
struct qap_vertex3f{
  #define DEF_PRO_COPY_OPER()
  #define DEF_PRO_CLASSNAME()qap_vertex3f
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vec3f,pos,$)\
  ADD(QapColor,color,$)\
  //===
  #include "defprovar.inl"
  //===
};
struct TOurMatrics{
  #define DEF_PRO_CLASSNAME()TOurMatrics
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(QapMat4,proj,$)\
  ADD(QapMat4,world,$)\
  ADD(QapMat4,view,$)\
  //===
  #include "defprovar.inl"
  //===
};
struct qap_msg{
  #define DEF_PRO_CLASSNAME()qap_msg
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(QapColor,color,QapColor(0xff000000))\
  ADD(vec2i,pos,$)\
  ADD(vector<int>,text,$)\
  //===
  #include "defprovar.inl"
  //===
};
struct qap_cursor{
  #define DEF_PRO_CLASSNAME()qap_cursor
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,hide,0)\
  ADD(int,setpos,0)\
  ADD(vec2i,newpos,$)\
  ADD(int,rawinput,0)\
  //===
  #include "defprovar.inl"
  //===
};
struct qap_light3f{
  #define DEF_PRO_COPY_OPER()
  #define DEF_PRO_CLASSNAME()qap_light3f
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vec3f,pos,$)\
  ADD(vec3f,color,$)\
  ADD(float,intensity,$)\
  //===
  #include "defprovar.inl"
  //===
};
/*
если shared=1 и VA/IA пустые - это удаление!
VA без IA - не валидно - это удаление!
*/
struct qap_geom3f_sobj{
  #define DEF_PRO_CLASSNAME()qap_geom3f_sobj
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,sobj_id,0)/*не dobj_id, на хосте мапа по ним*/\
  ADD(vector<qap_vertex3f>,VA/*можно перезаписывать старые вершины на хосте только все разом*/,$)\
  ADD(vector<int>,IA,$)/*если указать новые индексы тут, если обект с пустым IA появился в update_sobjs то он удаляется*/\
  ADD(int,shared,0)/*невидимая геометрия, видимая для sobjm*/\
  //===
  #include "defprovar.inl"
  //===
};
/*
если keep_geom=1 и пришёл новый VA/IA - заменяется!
если keep_geom=0 и не пришёл новый VA/IA - рисуется!
короче, всё рисуется всегда, кроме sobj::shared==истина
чтобы удалить занулите(0==(&int)весь_элемента_матрицы) матрицу!
*/
struct qap_geom3f_dobj{
  #define DEF_PRO_CLASSNAME()qap_geom3f_dobj
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,dobj_id,0)/*не sobj_id, на хосте мапа по ним*/\
  ADD(vector<qap_vertex3f>,VA,$)/*логика также что и у sobj*/\
  ADD(vector<int>,IA,$)/*логика также что и у sobj*/\
  ADD(int,keep_geom,0)/*но если keep_geom, то геометри живёт*/\
  ADD(QapMat4,mat,$)/*на cpu умножается до освещения каждый кадр*/\
  //===
  #include "defprovar.inl"
  //===
};
/*
need_kill==1: "удалить этот sobjm после применения"
need_kill==2: "удалить и не применять"
*/
struct qap_geom3f_sobjm{
  #define DEF_PRO_CLASSNAME()qap_geom3f_sobjm
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,sobjm_id,0)/*не sobj_id и не dobj_id, на хосте мапа по ним*/\
  ADD(int,sobj_id,0)/*какую статическую геометрию брать*/\
  ADD(int,color,0)/*можно все вершины осветить одним цветом*/\
  ADD(int,need_use_color,0)/*если тут истина*/\
  ADD(int,need_kill,0)/*что не понятно?*/\
  ADD(QapMat4,mat,$)\
  //===
  #include "defprovar.inl"
  //===
};
struct qap_geom3f{
  #define DEF_PRO_CLASSNAME()qap_geom3f
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,version,54)\
  ADD(QapColor,ClearColor,QapColor(0xffc8c8c8))\
  ADD(TOurMatrics,OurMatrics,$)\
  ADD(vector<qap_vertex3f>,VA,$)\
  ADD(vector<int>,IA,$)\
  ADD(vector<qap_msg>,msgs,$)\
  ADD(qap_mesh,geom2i,$)\
  ADD(qap_cursor,cursor,$)\
  ADD(vector<qap_light3f>,lights,$)\
  ADD(int,use_lights,0)\
  ADD(float,ambient,0.0f)\
  ADD(vector<qap_geom3f_sobj>,update_sobjs,$)\
  ADD(vector<qap_geom3f_dobj>,update_dobjs,$)\
  ADD(vector<qap_geom3f_sobjm>,update_sobjms,$)\
  //===
  #include "defprovar.inl"
  //===
};

struct t_vm_input{
  #define DEF_PRO_CLASSNAME()t_vm_input
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vec2i,mpos,$)\
  ADD(int,zDelta,$)\
  ADD(vector<int>,kb_down,$)\
  ADD(vector<int>,kb_changed,$)\
  ADD(vec2i,acc_mpos,$)\
  ADD(vec2i,sm_wh,$)\
  ADD(t_quad,viewport,$)\
  //===
  #include "defprovar.inl"
  //===
  void load(QapKeyboard&kb){
    static const int n=QapKeyboard::TKeyState::MAX_KEY;
    kb_down.resize(n);
    kb_changed.resize(n);
    for(int i=0;i<n;i++)kb_down[i]=kb.Down[i];
    for(int i=0;i<n;i++)kb_changed[i]=kb.Changed[i];
  }
};
struct vector_int{
  #define DEF_PRO_CLASSNAME()vector_int
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(int,p,0)\
  ADD(int,n,0)\
  ADD(int,cap,0)\
  ADD(int,elem_size,0)\
  //===
  #include "defprovar.inl"
  //===
};

struct t_vm_input_new{
  #define DEF_PRO_CLASSNAME()t_vm_input_new
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(vec2i,mpos,$)\
  ADD(int,zDelta,$)\
  ADD(vector_int,kb_down,$)\
  ADD(vector_int,kb_changed,$)\
  ADD(vec2i,acc_mpos,$)\
  ADD(vec2i,sm_wh,$)\
  ADD(t_quad,viewport,$)\
  //===
  #include "defprovar.inl"
  //===
  void load(QapKeyboard&kb){
    static const int n=QapKeyboard::TKeyState::MAX_KEY;
    kb_down.elem_size=1;
    kb_down.p=1024*1024*32;
    kb_down.n=n;
    kb_down.cap=n;
    for(int i=0;i<n;i++)pmem[kb_down.p+i]=kb.Down[i];
    kb_changed.elem_size=1;
    kb_changed.p=kb_down.p+n;
    kb_changed.n=n;
    kb_changed.cap=n;
    for(int i=0;i<n;i++)pmem[kb_changed.p+i]=kb.Changed[i];
  }
};

// --- пулы хоста ---
struct h_sobj {
    std::vector<qap_vertex3f> VA;
    std::vector<int> IA;
    bool shared = false;
};

struct h_dobj {
    std::vector<qap_vertex3f> VA;
    std::vector<int> IA;
    bool keep_geom = false;
    QapMat4 mat = Identity4();
    bool has_geom = false;   // есть ли валидная геометрия
};

struct h_sobjm {
    int sobj_id = 0;
    QapColor color{0};
    bool need_use_color = false;
    QapMat4 mat = Identity4();
};

struct SceneHost {
    std::unordered_map<int, h_sobj>  sobj_pool;
    std::unordered_map<int, h_dobj>  dobj_pool;
    std::unordered_map<int, h_sobjm> sobjm_pool;

    // глобальный свет
    std::vector<qap_light3f> lights;
    bool use_lights = false;
    float ambient = 0.f;
};
SceneHost g_SceneHost;

// ---- sobj ----
void apply_sobj_update(SceneHost& S, const qap_geom3f_sobj& u) {
    // пустой IA (или VA без IA) = удаление
    if (u.IA.empty() || u.VA.empty()) {
        S.sobj_pool.erase(u.sobj_id);
        return;
    }
    h_sobj& dst = S.sobj_pool[u.sobj_id];  // create or get
    dst.VA = u.VA;                          // замена целиком
    dst.IA = u.IA;
    dst.shared = (u.shared != 0);
}

// ---- dobj ----
void apply_dobj_update(SceneHost& S, const qap_geom3f_dobj& u) {
    const bool new_geom_empty = (u.IA.empty() || u.VA.empty());
    const bool keep = (u.keep_geom != 0);

    auto it = S.dobj_pool.find(u.dobj_id);
    const bool exists = (it != S.dobj_pool.end());

    if (new_geom_empty) {
        if (!keep) {
            //чтобы удалить занулите(0==(&int)весь_элемента_матрицы) матрицу!
            int n=0;auto*p=&u.mat.m[0][0];
            for(int i=0;i<16;i++)if((int&)p[i]){break;}else n++;
            if(n==16){
              S.dobj_pool.erase(it);
              return;
            }
        }
        // keep_geom=1 и пустая геометрия: оставить старую, обновить только mat
        if (!exists) {
            // объекта ещё нет — создать с пустой геометрией? Логичнее пропустить.
            return;
        }
        it->second.mat = u.mat;
        return;
    }

    // геометрия пришла — заменить (независимо от keep_geom)
    h_dobj& dst = S.dobj_pool[u.dobj_id];
    dst.VA = u.VA;
    dst.IA = u.IA;
    dst.keep_geom = keep;
    dst.mat = u.mat;
    dst.has_geom = true;
}

// ---- sobjm ----
void apply_sobjm_update(SceneHost& S, const qap_geom3f_sobjm& u,std::vector<int>& pending_kills) {
    if (u.need_kill == 2) {
        // удалить и не применять
        S.sobjm_pool.erase(u.sobjm_id);
        return;
    }
    // need_kill==0 или 1: применить (создать/обновить)
    h_sobjm& dst = S.sobjm_pool[u.sobjm_id];
    dst.sobj_id = u.sobj_id;
    dst.color = QapColor{(uint32_t)u.color};
    dst.need_use_color = (u.need_use_color != 0);
    dst.mat = u.mat;

    if (u.need_kill == 1) pending_kills.push_back(u.sobjm_id);
}

// трансформация вершины матрицей (row-vector: v * mat)
inline vec3f xform_point(const vec3f& p, const QapMat4& m) {
    // предполагаем row-vector конвенцию:
    // p' = (p.x, p.y, p.z, 1) * m
    auto&g=m;
    return vec3f{
        p.x*g._11 + p.y*g._21 + p.z*g._31 + g._41,
        p.x*g._12 + p.y*g._22 + p.z*g._32 + g._42,
        p.x*g._13 + p.y*g._23 + p.z*g._33 + g._43
    };
}
void apply_vertex_lighting(std::vector<qap_vertex3f>& VA,
                           const std::vector<int>& IA,
                           const std::vector<qap_light3f>& lights,
                           float ambient)
{
    const int vn = (int)VA.size();
    if (vn <= 0) return;
    const int in = (int)IA.size();

    static std::vector<float> N;   // переиспользуем между кадрами
    N.assign((size_t)vn * 3, 0.f);

    // 1. Нормали по треугольникам
    for (int t = 0; t + 2 < in; t += 3) {
        const int i0 = IA[t], i1 = IA[t+1], i2 = IA[t+2];
        const auto& v0 = VA[i0]; const auto& v1 = VA[i1]; const auto& v2 = VA[i2];
        float e1[3] = { v1.pos.x - v0.pos.x, v1.pos.y - v0.pos.y, v1.pos.z - v0.pos.z };
        float e2[3] = { v2.pos.x - v0.pos.x, v2.pos.y - v0.pos.y, v2.pos.z - v0.pos.z };
        float fn[3]; cross3(e1, e2, fn);
        float* n0 = &N[(size_t)i0*3];
        float* n1 = &N[(size_t)i1*3];
        float* n2 = &N[(size_t)i2*3];
        for(int k=0;k<3;k++){ n0[k]+=fn[k]; n1[k]+=fn[k]; n2[k]+=fn[k]; }
    }

    // 2. Цвет
    const int nL = (int)lights.size();
    for (int i = 0; i < vn; ++i) {
        auto& v = VA[i];
        float n[3] = { N[(size_t)i*3+0], N[(size_t)i*3+1], N[(size_t)i*3+2] };
        norm3(n);

        float Lr = ambient, Lg = ambient, Lb = ambient;
        for (int L = 0; L < nL; ++L) {
            const auto& lt = lights[L];
            float d[3] = { lt.pos.x-v.pos.x, lt.pos.y-v.pos.y, lt.pos.z-v.pos.z };
            norm3(d);
            float k = clamp01(dot3(n, d)) * lt.intensity;
            Lr += lt.color.x*k;
            Lg += lt.color.y*k;
            Lb += lt.color.z*k;
        }

        uint32_t c = v.color;
        float br = ((c >> 16) & 0xFF) * (1.f/255.f);
        float bg = ((c >>  8) & 0xFF) * (1.f/255.f);
        float bb = ((c      ) & 0xFF) * (1.f/255.f);
        uint32_t a = (c >> 24) & 0xFF;

        uint32_t r = to_byte(br * Lr);
        uint32_t g = to_byte(bg * Lg);
        uint32_t b = to_byte(bb * Lb);
        v.color = (a << 24) | (r << 16) | (g << 8) | b;
    }
}
/*
struct DrawCall {
    const std::vector<qap_vertex3f>* VA;  // указатель на геометрию (уже трансформированную)
    const std::vector<int>* IA;
    const QapMat4* world_mat;             // матрица для хоста (может быть identity, если уже применена)
};

void build_frame(SceneHost& S,
                 const QapMat4& world,
                 const QapMat4& view,
                 const QapMat4& proj,
                 std::vector<DrawCall>& out_draws)
{
    out_draws.clear();

    // --- 1. sobjm: инстансы shared-геометрии ---
    for (auto& [id, m] : S.sobjm_pool) {
        auto it = S.sobj_pool.find(m.sobj_id);
        if (it == S.sobj_pool.end()) continue;          // нет такого sobj
        const h_sobj& src = it->second;
        if (src.IA.empty()) continue;

        // копия геометрии + применение mat на CPU + опциональная перекраска
        std::vector<qap_vertex3f> VA = src.VA;
        for (auto& v : VA) v.pos = xform_point(v.pos, m.mat);
        if (m.need_use_color) {
            uint32_t col = m.color;
            for (auto& v : VA) v.color = col;
        }
        // свет — после трансформации и перекраски
        if (S.use_lights) apply_vertex_lighting(VA, src.IA, S.lights, S.ambient);

        // сохраняем во временный буфер (нужно владеть до отправки хосту)
        // ... см. ниже про владение ---
    }

    // --- 2. dobj: уникальные меши ---
    for (auto& [id, d] : S.dobj_pool) {
        if (!d.has_geom || d.IA.empty()) continue;

        std::vector<qap_vertex3f> VA = d.VA;
        for (auto& v : VA) v.pos = xform_point(v.pos, d.mat);
        if (S.use_lights) apply_vertex_lighting(VA, d.IA, S.lights, S.ambient);
        // ...
    }

    // --- 3. sobj с shared=0: рисуются напрямую (если ты так задумал) ---
    // По твоему комментарию "всё рисуется всегда, кроме sobj::shared==истина",
    // значит sobj с shared==0 надо рисовать напрямую, как dobj: // чё блин??? 1==рисовать 0==нерисовать!
    for (auto& [id, s] : S.sobj_pool) {
        if (s.shared) continue;         // shared рисуется только через sobjm
        if (s.IA.empty()) continue;
        std::vector<qap_vertex3f> VA = s.VA;
        // mat = identity (у sobj нет своей матрицы)
        if (S.use_lights) apply_vertex_lighting(VA, s.IA, S.lights, S.ambient);
        // ...
    }
}
*/
struct FrameArena {
    std::vector<qap_vertex3f> VA;
    std::vector<int> IA;
    void clear(){ VA.clear(); IA.clear(); }
};

struct DrawCall {
    int va_offset, va_count;
    int ia_offset, ia_count;
};

void build_frame(SceneHost& S, FrameArena& arena, std::vector<DrawCall>& out)
{
    arena.clear();
    out.clear();

    auto push_geom = [&](std::vector<qap_vertex3f> VA,        // by value: можно мутировать
                         const std::vector<int>& IA,
                         const QapMat4& mat,
                         bool recolor, uint32_t col)
    {
        int v0 = (int)arena.VA.size();
        for (auto& v : VA) v.pos = xform_point(v.pos, mat);
        if (recolor) for (auto& v : VA) v.color = col;
        if (S.use_lights) apply_vertex_lighting(VA, IA, S.lights, S.ambient);

        int i0 = (int)arena.IA.size();
        arena.VA.insert(arena.VA.end(), VA.begin(), VA.end());
        // индексы надо сдвинуть на v0 (они локальные для этого меша)
        for (int idx : IA) arena.IA.push_back(idx + v0);

        out.push_back(DrawCall{v0, (int)VA.size(), i0, (int)IA.size()});
    };

    // sobjm
    for (auto& [id, m] : S.sobjm_pool) {
        auto it = S.sobj_pool.find(m.sobj_id);
        if (it == S.sobj_pool.end() || it->second.IA.empty()) continue;
        push_geom(it->second.VA, it->second.IA, m.mat,
                  m.need_use_color, m.color);
    }
    // dobj
    for (auto& [id, d] : S.dobj_pool) {
        if (!d.has_geom || d.IA.empty()) continue;
        push_geom(d.VA, d.IA, d.mat, false, 0);
    }
    // sobj non-shared
    for (auto& [id, s] : S.sobj_pool) {
        if (s.shared || s.IA.empty()) continue;
        push_geom(s.VA, s.IA, Identity4(), false, 0);
    }
}
void on_frame(SceneHost& S,
              const qap_geom3f& updates,
              const QapMat4& world, const QapMat4& view, const QapMat4& proj)
{
    // 1. Применить апдейты
    std::vector<int> pending_kills;
    for (const auto& u : updates.update_sobjs)  apply_sobj_update(S, u);
    for (const auto& u : updates.update_dobjs)  apply_dobj_update(S, u);
    for (const auto& u : updates.update_sobjms) apply_sobjm_update(S, u, pending_kills);

    // глобальный свет
    S.lights = updates.lights;
    S.use_lights = (updates.use_lights != 0);
    S.ambient = updates.ambient;

    // 2. Собрать draw calls
    FrameArena arena;
    std::vector<DrawCall> draws;
    build_frame(S, arena, draws);

    // 3. Отправить в хост (рендер)
    // ... render(arena, draws, world, view, proj) ...

    // 4. Удалить need_kill==1
    for (int id : pending_kills) S.sobjm_pool.erase(id);
}

void PushMesh(QapDev&qDev,vector<qap_vertex3f>&VA,vector<int>&IA){
  auto VPos=qDev.VPos;
  for(int i=0;i<VA.size();i++){
    auto&p=VA[i];
    auto&v=qDev.AddVertexRaw();
    v.x=p.pos.x;
    v.y=p.pos.y;
    v.z=p.pos.z;
    v.color=p.color;
    v.tu=0;v.tv=0;
  }
  for(int i=0;i<IA.size();i++){
    qDev.IBA[qDev.IPos++]=VPos+IA[i];
  }
}

void on_frame_v2(QapDev&qDev,SceneHost& S,const qap_geom3f& updates){
  // на кадр:
  QapDev::BatchScope Scope(qDev);
  // 1. sobjm (инстансы shared-геометрии)
  vector<qap_vertex3f> tmpVA;
  for (auto& [id, m] : S.sobjm_pool) {
      auto it = S.sobj_pool.find(m.sobj_id);
      if (it == S.sobj_pool.end() || it->second.IA.empty()) continue;

      // локальный буфер вершин для трансформации (можно переиспользовать один на кадр)
      tmpVA.assign(it->second.VA.begin(), it->second.VA.end());
      for (auto& v : tmpVA) v.pos = xform_point(v.pos, m.mat);
      if (m.need_use_color) {
          uint32_t col = m.color;
          for (auto& v : tmpVA) v.color = col;
      }
      if (S.use_lights) apply_vertex_lighting(tmpVA, it->second.IA, S.lights, S.ambient);

      // сразу в GPU
      PushMesh(qDev,tmpVA,it->second.IA);   // твой метод, добавляет в VBA/IB
  }

  // 2. dobj
  for (auto& [id, d] : S.dobj_pool) {
      if (!d.has_geom || d.IA.empty()) continue;
      tmpVA.assign(d.VA.begin(), d.VA.end());
      for (auto& v : tmpVA) v.pos = xform_point(v.pos, d.mat);
      if (S.use_lights) apply_vertex_lighting(tmpVA, d.IA, S.lights, S.ambient);
      PushMesh(qDev,tmpVA, d.IA);
  }

  // 3. sobj с shared=0 — напрямую
  for (auto& [id, s] : S.sobj_pool) {
      if (s.shared || s.IA.empty()) continue;
      tmpVA.assign(s.VA.begin(), s.VA.end());
      if (S.use_lights) apply_vertex_lighting(tmpVA, s.IA, S.lights, S.ambient);
      PushMesh(qDev,tmpVA, s.IA);
  }
}

#ifndef CL_ASM_APP

struct TGameVM:IGameVM{
public:
  //#include "cam_code.inl"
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

  void cam_kb_move(const vec2d&mpos,int zDelta,QapKeyboard&kb)
  {
    if(cam.rot)
    {
      auto k=(1.0+(45-10)/75.0);
      real da=0;
      if(kb.Down('Q'))da=-1;
      if(kb.Down('E'))da=+1;
      cam.dir=Vec2dEx(cam.dir.GetAng()+k*(da*Pi/75.0),1);
    }
    if(bool end=true){cam.pos+=kb.get_dir_from_wasd_and_arrows()*(5.0/cam.scale);}else{cam.pos=vec2d_zero;}
    if(kb.Down(VK_ADD))cam.scale*=1.01;
    if(kb.Down(VK_SUBTRACT))cam.scale/=1.01;
    if(kb.Down(VK_DIVIDE))cam.scale=1;
    if(kb.OnDown(VK_MULTIPLY))cam.scale*=0.5;
    if(kb.Down(VK_SHIFT)&&kb.OnDown(VK_DIVIDE))cam.pos=vec2d_zero;
    if(kb.Down(VK_SHIFT)&&kb.OnDown(VK_MULTIPLY))cam.pos=vec2d_zero;
  }
  #define OFFCENTRIC_SCOPE_IMPL()struct{vec2d v;} obj={vec2d(1,0)};t_offcentric_scope scope(qDev,cam.pos,cam.rot?cam.dir.Rot(-obj.v.Ort()).Norm():cam.dir,cam.scale,cam.offcentric);

public:
  #define DEF_PRO_CLASSNAME()TGameVM
  #define DEF_PRO_VARIABLE(ADD)\
  ADD(bool,need_init,true)\
  ADD(t_cam,cam,$)\
  ADD(t_machine,vm,$)\
  ADD(int,zPos,0)\
  ADD(int,text_size,16)\
  ADD(real,time_inp,$)\
  ADD(real,time_sim,$)\
  ADD(real,time_out,$)\
  ADD(bool,vm_debbuger,true)\
  ADD(bool,pause,true)\
  ADD(bool,show_last_output,true)\
  ADD(bool,view_at_eip,true)\
  ADD(bool,cam_kb_enabled,false)\
  ADD(string,last_output,$)\
  ADD(char,mode,'O')\
  ADD(string,fn,"mashkod.txt")\
  ADD(bool,enabled,false)\
  ADD(string,mashkod,$)\
  ADD(t_quad,viewport,$)\
  ADD(bool,show_text,true)\
  //===
  #include "defprovar.inl"
  //===
public:
  ~TGameVM(){on_free();}
  void sys_load(){}
  void sys_save(){}
  void on_init(){need_init=false;set_to_def();sys_load();need_init=false;}
  void on_free(){if(false)sys_save();}
  void try_set_to_def(){if(need_init){need_init=false;set_to_def();}}
  void set_to_def()
  {
    srand(0*time(0));
    //cam.pos=vec2d(1,1)*360;
    cam.pos=vec2d_zero;
    cam.scale=1.0/4.0;
    if(true)
    {
      vm=t_machine();
      #undef reg
      #undef mem
      #undef fmem
      #undef freg
      #undef fptr
      #undef xmm
      vm.mem.resize(1024*1024*(256/4));
      vm.reg.resize(num_of_registers);
      pmem=vm.mem.data();
      preg=vm.reg.data();
      //pfreg=freg;
      pfmem=(float*)pmem;
      vm.reg[err]=1;
      vm.dno=1024*16;
      vm.reg[esp]=vm.dno;
      vm.reg[ebp]=vm.dno;
      
      #ifndef CL_WITHOUT_ASM_APP
        vm.def_app();
      #else
        //QapDebugMsg("fill mashkod here");
        //vm.load_mashkod(fn);
        vm.load_mashkod_from_string(mashkod);
        vm_debbuger=false;
        pause=false;
      #endif
        mode='O';pause=false;vm_debbuger=false;
      //
    }
    srand(0*time(0));
    int gg=1;
  }
public:
  //#include "special_cd_func.inl"
public:
  void inv(bool&flag){flag=!flag;}
  void DoPreMove(const vec2d&mpos,int zDelta,QapKeyboard&kb)override
  {
    try_set_to_def();
    //if(kb.Down[VK_ESCAPE])win.Close();
    if(kb.OnDown(VK_F4)&&kb.Down(VK_CONTROL))need_init=true;
    if(kb.OnDown(VK_F1)&&kb.Down(VK_CONTROL))inv(cam_kb_enabled);
    if(kb.OnDown(VK_F5)&&kb.Down(VK_SHIFT))inv(vm_debbuger);
    if(kb.OnDown(VK_F1)&&kb.Down(VK_SHIFT))inv(show_last_output);
    if(kb.OnDown(VK_F2)&&kb.Down(VK_SHIFT))inv(view_at_eip);
    if(kb.OnUp(VK_PAUSE))inv(pause);
    if(kb.OnDown(VK_INSERT))inv(show_text);
    if(cam_kb_enabled)cam_kb_move(mpos,zDelta,kb);
    //do_cd();
    //for(int i=0;i<arr.size();i++)arr[i].move();
    if(vm_debbuger)move_debugger(mpos,zDelta,kb);
  }
  void DoPreDraw(const vec2d&mpos,int zDelta,QapKeyboard&kb,QapDev&qDev)
  {
    qDev.BindTex(0,nullptr);
    //QapDev::BatchScope Scope(qDev);
    qDev.SetColor(0xff000000);
    //
    //{
    //  OFFCENTRIC_SCOPE_IMPL();
    //  for(int i=0;i<arr.size();i++){
    //    qDev.SetColor(arr[i].vm.reg[encolor]);
    //    qDev.DrawSolidCircle(arr[i].pos,r,8,0);
    //  }
    //  for(int i=0;i<foods.size();i++)qDev.DrawQuad(foods[i].pos,4,4);
    //}
    {
      draw_vm(mpos,zDelta,kb,qDev);
    }
    if(vm_debbuger)draw_debugger(zDelta,kb,qDev);
    //
    //qDev.SetColor(0xff000000);
    //DrawDownedKeys();
  }
  void move_debugger(const vec2d&mpos,int zDelta,QapKeyboard&kb)
  {
    auto&gas=vm.arr2str;
    zPos-=Sign(zDelta)*64;
    if(kb.OnDown(VK_HOME))zPos=0;
    if(!cam_kb_enabled){
      if(kb.OnDown(VK_UP))zPos-=viewport.size.y/16;
      if(kb.OnDown(VK_DOWN))zPos+=viewport.size.y/16;
    }
    if(kb.OnDown(VK_NEXT))zPos+=viewport.size.y-32;
    if(kb.OnDown(VK_PRIOR))zPos-=viewport.size.y-32;
    if(kb.OnDown(VK_HOME))zPos=0;
    if(kb.OnDown(VK_END))zPos=(gas.size())*16-viewport.size.y/2;
    //
    if(kb.OnDown(VK_F10))vm_step(mpos,zDelta,kb,'S');
    if(kb.OnDown(VK_F11)&&!kb.Down(VK_SHIFT))vm_step(mpos,zDelta,kb,'I');
    if(kb.OnDown(VK_F11)&&kb.Down(VK_SHIFT))vm_step(mpos,zDelta,kb,'O');
  }
  void vm_inp(const vec2d&mpos,int zDelta,QapKeyboard&kb)
  {
    QapClock clock;clock.Start();
    auto p=/*cam.pos+*/mpos;
    vm.reg[err]=0;
    vm.reg[eip]=0;
    vm.reg[eax]=p.x;
    vm.reg[ebx]=p.y;
    vm.reg[edx]=0;
    vm.reg[esp]=vm.dno;
    vm.reg[ebp]=vm.dno;
    vm.reg[cmd_counter]=0;
    t_vm_input vm_input;
    vm_input.load(kb);
    vm_input.mpos=vec2i(p.x,p.y);
    vm_input.zDelta=zDelta;
    auto&acc_mpos=gpMouseVM->acc_mpos;
    if(gpMouseVM->raw_input_mode)acc_mpos+=vec2i(p.x,p.y);
    //static vector<vec2i> acc_mpos_log;
    //acc_mpos_log.push_back(acc_mpos);
    vm_input.acc_mpos=acc_mpos;
    auto SM=GetScreenMode();
    vm_input.sm_wh=vec2i(SM.W,SM.H);
    vm_input.viewport=viewport;
    auto str_inp=QapSaveToStr(vm_input);
    const int inp_addr=1024*64;
    vm.reg[ecx]=inp_addr;
    vm.write_to(inp_addr,vm.str2arr(str_inp));
    time_inp=clock.MS();
    time_sim=0;
  }
  void vm_before_step(const vec2d&mpos,int zDelta,QapKeyboard&kb)
  {
    if(vm.reg[err]==1)vm_inp(mpos,zDelta,kb);
  }
  void vm_after_step(const vec2d&mpos,int zDelta,QapKeyboard&kb)
  {
    if(vm.reg[err]==-1)
    {
      auto csstr=join(get_vm_callstack(),"\n");
      int gg=csstr.size();
      QapDebugMsg("callstack:\n"+csstr);
      vm.reg[err]=0;
    }
    if(vm.reg[err]==1)
    {
      int gg=1;
      vm_out();
    }
    if(view_at_eip)
    {
      //x=zPos+i*k+750/2; top=+wh.y/2; low=-wh.y/2;
      int dy=-16;
      int y=750/2+dy*10;
      zPos=-(vm.reg[eip]*dy+y);
    }
  }
  string mk256(){string s;for(int i=0;i<256;i++)s.push_back('0'+i%10);return s;}
  string vm_stdinp="<packet id=\"0\">\nbbb\n</packet>\n";//mk256();
  int vm_stdin_pos=0;
  string vm_stdout="";bool stdin_eof = false;
  void vm_step(const vec2d&mpos,int zDelta,QapKeyboard&kb,char mode='S')// 'O' = out; 'S' = step; 'I' = into;
  {
    if(vm.arr.empty())return;
    this->mode=mode;
    vm_before_step(mpos,zDelta,kb);
    auto&depth=vm.reg[debug_depth];
    auto cur_depth=depth-(mode=='O'?1:0);
    QapClock clock;clock.Start();

    auto mem_get_int = [&](int addr)->int{
        //if(addr < 0 || addr + 4 > (int)vm.mem.size()) return 0;
        //int v = 0;
        //memcpy(&v, pmem + addr, 4);
        return pmem[addr];
    };
    auto mem_set_int = [&](int addr, int v){
        //if(addr < 0 || addr + 4 > (int)vm.mem.size()) return;
        //memcpy(pmem + addr, &v, 4);
      pmem[addr]=v;
    };

    // Читает до n байт, каждый байт -> int (0..255) в память VM.
    // Возвращает фактически прочитанное количество (0 = EOF).
    auto do_sys_read=[&](int start,int n)->int{
        if(n<=0)return 0;
        if(vm_stdin_pos>=vm_stdinp.size())return 0;
        int written=0;
        while(written<n&&vm_stdin_pos<vm_stdinp.size()){
            int ch=vm_stdinp[vm_stdin_pos];
            vm_stdin_pos++;
            mem_set_int(start+written,ch&0xFF);
            written++;
        }
        return written;
        //if(n <= 0) return 0;
        //if(stdin_eof) return 0;
        //int written = 0;
        //while(written < n){
        //    int ch = std::cin.get();
        //    if(ch == EOF){
        //        stdin_eof = true;
        //        break;
        //    }
        //    // ch уже 0..255 (std::cin.get() возвращает unsigned char как int)
        //    mem_set_int(start + written, ch & 0xFF);
        //    written++;
        //}
        //return written;
    };

    // Пишет до n байт, каждый int берётся как (v & 0xFF) -> байт.
    // Возвращает фактически записанное количество.
    auto do_sys_write=[&](int start,int n)->int{
        if(n<=0)return 0;
        if(vm_stdout.size()+n>1024*1024*768)return 0;
        for(int i=0;i<n;++i){
            int v=mem_get_int(start+i);
            vm_stdout.push_back((char)(v&0xFF));
        }
        return n;
        //if(n <= 0) return 0;
        //if(!std::cout.good()) return 0;
        //for(int i = 0; i < n; ++i){
        //    int v = mem_get_int(start + i);
        //    std::cout.put((char)(v & 0xFF));
        //}
        //return n;
    };
    if(mode!='I'&&cur_depth<0){
      for(;;){
        vm.sim_till_err();
        if(vm.reg[err] == 31456){
            int start = vm.reg[eax];
            int n     = vm.reg[ebx];
            vm.reg[eax] = do_sys_read(start, n);
            vm.reg[err] = 0;
        }else
        if(vm.reg[err] == 31457){
            int start = vm.reg[eax];
            int n     = vm.reg[ebx];
            vm.reg[eax] = do_sys_write(start, n);
            vm.reg[err] = 0;
        }else
        if(vm.reg[err] == -2000031456){//share input request
            int start = vm.reg[edi];
            new_vm_inp(start,mpos,zDelta,kb);
            vm.reg[err] = 0;
        }else
        if(vm.reg[err] == vm_exec_request){
            int status=g_vm_exec_callback?g_vm_exec_callback(this,vm,vm.reg[eax],vm.reg[ebx],vm.reg[ecx],vm.reg[edx]):-1;
            vm.reg[eax]=status;
            vm.reg[err]=0;
        }else break;
      }
    }else for(;;){
      vm.sim_n(1);
      if(vm.reg[err] == 31456){
          int start = vm.reg[eax];
          int n     = vm.reg[ebx];
          vm.reg[eax] = do_sys_read(start, n);
          vm.reg[err] = 0;
      }
      if(vm.reg[err] == 31457){
          int start = vm.reg[eax];
          int n     = vm.reg[ebx];
          vm.reg[eax] = do_sys_write(start, n);
          vm.reg[err] = 0;
      }
      if(vm.reg[err] == vm_exec_request){
          int status=g_vm_exec_callback?g_vm_exec_callback(this,vm,vm.reg[eax],vm.reg[ebx],vm.reg[ecx],vm.reg[edx]):-1;
          vm.reg[eax]=status;
          vm.reg[err]=0;
      }
      if(mode=='I'||vm.reg[err]||cur_depth>=depth)break;
    }
    time_sim+=clock.MS();
    vm_after_step(mpos,zDelta,kb);
  }
  void new_vm_inp(int start,const vec2d&mpos,int zDelta,QapKeyboard&kb){
    t_vm_input_new&vm_input=(t_vm_input_new&)pmem[start];
    vm_input.load(kb);
    vm_input.mpos=vec2i(mpos.x,mpos.y);
    vm_input.zDelta=zDelta;
    auto&acc_mpos=gpMouseVM->acc_mpos;
    if(gpMouseVM->raw_input_mode)acc_mpos+=vec2i(mpos.x,mpos.y);
    vm_input.acc_mpos=acc_mpos;
    auto SM=GetScreenMode();
    vm_input.sm_wh=vec2i(SM.W,SM.H);
    vm_input.viewport=viewport;
  }
  void draw_debugger(int zDelta,QapKeyboard&kb,QapDev&qDev,int offset=10)
  {
    if(vm.reg.empty())return;
    auto&gas=vm.arr2str;int first=-1;int last=-1;
    for(int i=0;i<gas.size();i++){
      auto&ex=gas[i];
      auto pos=vec2d(-600,zPos+750/2-offset*16);offset++;
      auto this_is_eip=i==vm.reg[eip];
      if(viewport.clamp(pos)!=pos)continue;
      if(first<0)first=i;last=i;
      string prefix=this_is_eip?"->  ":"";
      auto s=pad_bef(IToS(i),6)+"   "+pad(prefix,4)+ex;
      bool deaded=false;
      qDev.color=deaded?0xff808080:0xff000000;
      TQapGameV2::qap_text::draw(qDev,pos,s,text_size);
    }
    auto draw_scrollbar=[&](int ip,int ys_mode)->void
    {
      if(gas.empty())return;
      auto wh=viewport.size;
      real ap=real(ip)/gas.size();
      real ys=first-last?real(first-last)*wh.y/gas.size():15;
      if(ys_mode>0)ys=ys_mode;
      qDev.DrawQuad(vec2i(-wh.x/2+9,wh.y/2-ap*wh.y),5,ys);
      qDev.color=QapColor::HalfMix(qDev.color,0xff808080);
      qDev.DrawQuad(vec2i(-wh.x/2+9,wh.y/2-ap*wh.y),3,ys-2);
    };
    qDev.color=0xff000000;
    if(gas.size())draw_scrollbar((first+last)/2,-1);
    qDev.color=0xffaa0000;
    draw_scrollbar(vm.reg[eip],8);
    return;
  }
  void vm_out()
  {
    if(vm.reg[err]!=1)return;
    if(g_vm_mode.find("g")!=0){last_output.clear();return;}
    //if(1==total_iters){
    //  fuck_u_debugger();
    //}
      //t_vm_native&vmn=get_vmn(&vm);vm.reg[eax]=vmn.main(p.x,p.y);  
    auto head=vm.reg[eax];
    auto size=vm.reg[ebx];
    last_output=vm.read_str(head,size);
    if(bool need_debug=false)if(!last_output.empty()){
      qap_mesh m;
      QapLoadFromStr(m,last_output);
      qap_geom3f g3f;
      QapLoadFromStr(g3f,last_output);
      int gg=1;
    }
  }
  void draw_vm(const vec2d&mpos,int zDelta,QapKeyboard&kb,QapDev&qDev)
  {
    total_iters=-1;
    if(!pause)
    {
      vm_step(mpos,zDelta,kb,mode);
    }
    if(!vm.reg.size()){
      QapDev::BatchScope Scope(qDev);
      int y=viewport.size.y/2-16;int dy=-16;
      TQapGameV2::qap_text::draw(qDev,vec2d(+viewport.size.x/2-160,y),"vm.reg is empty",text_size);y+=dy;
      return;
    }
    QapClock clock;clock.Start();
    if(!last_output.empty()&&show_last_output){
      if(g_vm_mode=="geom2i")
      {
        OFFCENTRIC_SCOPE_IMPL();
        qap_mesh m;
        QapLoadFromStr(m,last_output);
        QapDev::BatchScope Scope(qDev);
        {
          auto&VA=m.VA;auto&IA=m.IA;
          int base=qDev.VPos;
          for(int i=0;i<VA.size();i++)
          {
            auto&p=VA[i];
            qDev.AddVertex(p.pos,p.color,0,0);
          }
          for(int i=0;i+2<IA.size();i+=3)qDev.AddTris(base+IA[i+0],base+IA[i+1],base+IA[i+2]);
        }
      }else if(g_vm_mode=="geom3f")
      {
        qap_geom3f m;
        QapLoadFromStr(m,last_output);
        if(is_cursor_shown()==bool(m.cursor.hide)){
          ShowCursor(m.cursor.hide?FALSE:TRUE);
        }
        auto&vm_out=m;
        if(vm_out.cursor.setpos){
          auto&pp=qDev.DynRes.pDev->PresParams.pp;
          if(bool is_foreground=GetForegroundWindow()==gpMouseVM->main_hwnd){
            gpMouseVM->Recenter(vm_out.cursor.newpos,pp.BackBufferWidth,pp.BackBufferHeight);
          }
          //POINT p;
          //GetCursorPos(&g_cursor_point);g_need_delta=true;
          //SetCursorPos(vm_out.cursor.newpos.x+pp.BackBufferWidth/2,vm_out.cursor.newpos.y+pp.BackBufferHeight/2);
        }
        gpMouseVM->UpdateRawInputMode(vm_out.cursor.rawinput);
        auto*pDev=qDev.pDev;
        pDev->SetRenderState(D3DRS_LIGHTING,false);
        pDev->SetRenderState(D3DRS_ZENABLE,true);
        pDev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
        qDev.DynRes.pDev->Clear3D(m.ClearColor);
        SetMatrix(qDev,m.OurMatrics);
        {
          QapDev::BatchScope Scope(qDev);
          {
            auto&VA=m.VA;auto&IA=m.IA;
            int base=qDev.VPos;
            for(int i=0;i<VA.size();i++)
            {
              auto&p=VA[i];
              auto&v=qDev.AddVertexRaw();
              v.x=p.pos.x;
              v.y=p.pos.y;
              v.z=p.pos.z;
              v.color=p.color;
              v.tu=0;v.tv=0;
            }
            for(int i=0;i+2<IA.size();i+=3)qDev.AddTris(base+IA[i+0],base+IA[i+1],base+IA[i+2]);
          }
          auto apply_vertex_lighting=[&](const vector<qap_light3f>&lights,float ambient){
            /*struct QapDev::Ver{
              float x,y,z;
              QapColor color;//D3DCOLOR or int or DWORD
              float tu,tv;
            };*/
            QapDev::Ver*VA=qDev.VBA;
            int vn=qDev.VPos;
            int in=qDev.IPos;
            if(vn<=0)return 0;

            // 1) Буфер нормалей (3 float на вершину), обнуляем
            std::vector<float> N((size_t)vn * 3, 0.f);

            // 2) Накапливаем нормали по треугольникам
            //    ПРЕДПОЛОЖЕНИЕ: индексы лежат в qDev.IA (int*). Если у тебя IA - vector_int,
            //    замени IB[t] на IA.at(t) (будет медленнее).
            const int* IA = qDev.IBA; // <-- проверь имя поля у себя
            for(int t = 0; t + 2 < in; t += 3){
                const int i0 = IA[t+0];
                const int i1 = IA[t+1];
                const int i2 = IA[t+2];

                const QapDev::Ver& v0 = VA[i0];
                const QapDev::Ver& v1 = VA[i1];
                const QapDev::Ver& v2 = VA[i2];

                float e1[3] = { v1.x - v0.x, v1.y - v0.y, v1.z - v0.z };
                float e2[3] = { v2.x - v0.x, v2.y - v0.y, v2.z - v0.z };
                float fn[3];
                cross3(e2, e1, fn);           // порядок как в оригинале (e2, e1)

                float* n0 = &N[(size_t)i0 * 3];
                float* n1 = &N[(size_t)i1 * 3];
                float* n2 = &N[(size_t)i2 * 3];
                n0[0] += fn[0]; n0[1] += fn[1]; n0[2] += fn[2];
                n1[0] += fn[0]; n1[1] += fn[1]; n1[2] += fn[2];
                n2[0] += fn[0]; n2[1] += fn[1]; n2[2] += fn[2];
            }

            // 3) Освещаем вершины
            const int nLights = (int)lights.size();
            for(int i = 0; i < vn; ++i){
                QapDev::Ver& v = VA[i];
                float n[3] = { N[(size_t)i*3+0], N[(size_t)i*3+1], N[(size_t)i*3+2] };
                norm3(n);

                // аккумулятор освещённости
                float Lr = ambient, Lg = ambient, Lb = ambient;

                for(int L = 0; L < nLights; ++L){
                    const qap_light3f& lt = lights[L];
                    float d[3] = { lt.pos.x - v.x, lt.pos.y - v.y, lt.pos.z - v.z };
                    norm3(d);
                    float ndl = clamp01(dot3(n, d));
                    float k = ndl * lt.intensity;
                    Lr += lt.color.x * k;
                    Lg += lt.color.y * k;
                    Lb += lt.color.z * k;
                }

                // распаковка цвета (ARGB)
                const uint32_t c = (uint32_t)v.color;
                const float br = ((c >> 16) & 0xFF) * (1.f/255.f);
                const float bg = ((c >>  8) & 0xFF) * (1.f/255.f);
                const float bb = ((c      ) & 0xFF) * (1.f/255.f);
                const uint32_t a = (c >> 24) & 0xFF;

                const uint32_t r = to_byte(br * Lr);
                const uint32_t g = to_byte(bg * Lg);
                const uint32_t b = to_byte(bb * Lb);

                v.color = (QapColor)((a << 24) | (r << 16) | (g << 8) | b);
            }
            return 0;
          };
          if(m.use_lights)apply_vertex_lighting(m.lights,m.ambient);
          g_SceneHost.use_lights=m.use_lights;
          g_SceneHost.lights=m.lights;
          for(auto&ex:m.update_sobjs){
            apply_sobj_update(g_SceneHost,ex);
          }
          for(auto&ex:m.update_dobjs){
            apply_dobj_update(g_SceneHost,ex);
          }
          std::vector<int> pending_kills;
          for(auto&ex:m.update_sobjms){
            apply_sobjm_update(g_SceneHost,ex,pending_kills);
          }
          on_frame_v2(qDev,g_SceneHost,m);
          for(auto&ex:pending_kills){
            g_SceneHost.sobjm_pool.erase(ex);
          }
        }
        {
          QapDev::BatchScope Scope(qDev);
          qDev.DynRes.pDev->Set2D();
          qDev.pDev->SetRenderState(D3DRS_LIGHTING,false);
          qDev.pDev->SetRenderState(D3DRS_ZENABLE,false);
          qDev.pDev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
          {
            auto&VA=m.geom2i.VA;auto&IA=m.geom2i.IA;
            int base=qDev.VPos;
            for(int i=0;i<VA.size();i++)
            {
              auto&p=VA[i];
              qDev.AddVertex(p.pos,p.color,0,0);
            }
            for(int i=0;i+2<IA.size();i+=3)qDev.AddTris(base+IA[i+0],base+IA[i+1],base+IA[i+2]);
          }
        }
        {
          QapDev::BatchScope Scope(qDev);
          NormFontTex.Bind(0);
          qDev.SetBlendMode(qDev.BlendMode);
          qDev.SetAlphaMode(qDev.AlphaMode);
          for(auto&msg:m.msgs){
            qDev.color=msg.color;
            string s;
            for(int i=0;i<msg.text.size();i++)s.push_back(msg.text[i]&0xff);
            DrawNormalText(qDev,NormFont,msg.pos.x,msg.pos.y,s);
          }
        }
        qDev.BindTex(0,0);
      }
    }
    if(!show_text)return;
    QapDev::BatchScope Scope(qDev);
    auto time_out=clock.MS();clock.Stop();clock.Start();
    int vm_ins=vm.reg[cmd_counter];
    int y=viewport.size.y/2-16;int dy=-16;int x=+viewport.size.x/2-220;
    qDev.color=0xff000000;
    TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"vm_ins = "+IToS(vm_ins),text_size);y+=dy;
    TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"time_inp = "+FToS(time_inp)+" ms",text_size);y+=dy;
    TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"time_sim = "+FToS(time_sim)+" ms",text_size);y+=dy;
    TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"time_out = "+FToS(time_out)+" ms",text_size);y+=dy;
    if(false){
      TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"in = "+vm_stdinp,text_size);y+=dy;
      TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"in.pos = "+IToS(vm_stdin_pos),text_size);y+=dy;
      TQapGameV2::qap_text::draw(qDev,vec2d(x,y),"out = "+(vm_stdout.size()<=256?"vm_stdout":vm_stdout.substr(256)),text_size);y+=dy;
    }
    if(this->vm_debbuger)
    {
      auto arr=get_vm_callstack();
      y=viewport.size.y/2-16;
      for(int i=0;i<arr.size();i++){TQapGameV2::qap_text::draw(qDev,vec2d(+viewport.size.x/2-720,y),arr[i],text_size);y+=dy;}
    }
    if(this->vm_debbuger)
    {
      auto arr=get_vm_regs_values();reverse(arr);
      y=-viewport.size.y/2+32;1;
      for(int i=0;i<arr.size();i++){TQapGameV2::qap_text::draw(qDev,vec2d(+viewport.size.x/2-520,y),arr[i],text_size);y-=dy;}
    }
    if(this->vm_debbuger)
    {
      auto arr=get_vm_stack_values();//reverse(arr);
      y=-viewport.size.y/2+32;
      for(int i=0;i<arr.size();i++){TQapGameV2::qap_text::draw(qDev,vec2d(+viewport.size.x/2-210,y),arr[i],text_size);y-=dy;}
    }
  }
  void SetMatrix(QapDev&qDev,const TOurMatrics&our)
  {
    auto*pDev=qDev.pDev;
    pDev->SetTransform(D3DTS_PROJECTION,&our.proj);
    pDev->SetTransform(D3DTS_VIEW,&our.view);
    pDev->SetTransform(D3DTS_WORLD,&our.world);
  }
  vector<string> get_vm_callstack()
  {
    auto&reg=vm.reg;auto&mem=vm.mem;
    vector<string> callstack;
    int ebp_value=reg[ebp];
    int eip_value=reg[eip];
    for(int i=0;i<1000;i++)
    {
      qap_add_back(callstack)=pad_bef(IToS(eip_value),6)+" ;  "+(ebp_value==vm.dno?"dno":vm.ip2str(mem[ebp_value+1]-1));
      if(ebp_value==vm.dno)break;
      eip_value=mem[ebp_value+1];
      ebp_value=mem[ebp_value];
    }
    return callstack;
  }
  vector<string> get_vm_regs_values()
  {
    vector<string> out;
    for(int i=0;i<vm.reg.size();i++){
      qap_add_back(out)=vm.reg2str(i)+" = "+IToS(vm.reg[i]);
    }
    return out;
  }
  vector<string> get_vm_stack_values()
  {
    vector<string> out;
    int ebp_value=vm.reg[ebp];
    int esp_value=vm.reg[esp];
    int offset=0;
    for(int i=5;i;i--)
    {
      qap_add_back(out)="ptr[ebp+"+IToS(i)+"] = "+IToS(vm.mem[ebp_value+i]);
    }
    for(int i=esp_value;i<=ebp_value;i++)
    {
      qap_add_back(out)="ptr[ebp-"+IToS(offset)+"] = "+IToS(vm.mem[ebp_value-offset]);
      offset++;
    }
    return out;
  }
};
#undef OFFCENTRIC_SCOPE_IMPL
int console_main3(int argc,const char*argv[]){
    #ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stdin),  _O_BINARY);
    #endif
    t_machine vm;
    vm.mem.resize(1024*1024*4);
    vm.reg.resize(num_of_registers);
    pmem=vm.mem.data();
    preg=vm.reg.data();
    vm.reg[err]=0;
    vm.dno=1024*16;
    vm.reg[esp]=vm.dno;
    vm.reg[ebp]=vm.dno;
    vm.load_mashkod(argc==2?argv[1]:"mashkod.txt");

    std::ios::sync_with_stdio(false);

    auto mem_get_int = [&](int addr)->int{return pmem[addr];};
    auto mem_set_int = [&](int addr, int v){pmem[addr]=v;};

    bool stdin_eof = false;

    // Читает до n байт, каждый байт -> int (0..255) в память VM.
    // Возвращает фактически прочитанное количество (0 = EOF).
    auto do_sys_read = [&](int start, int n)->int{
        if(n <= 0) return 0;
        if(stdin_eof) return 0;
        int written = 0;
        while(written < n){
            int ch = std::cin.get();
            if(ch == EOF){
                stdin_eof = true;
                break;
            }
            // ch уже 0..255 (std::cin.get() возвращает unsigned char как int)
            mem_set_int(start + written, ch & 0xFF);
            written++;
        }
        return written;
    };
    auto do_sys_write = [&](int start, int n)->int{
      if(n <= 0) return 0;
      if(!std::cout.good()) return 0;
      std::string out;
      out.reserve(n);
      for(int i = 0; i < n; ++i){
        int v = mem_get_int(start + i);
        out.push_back((char)(v & 0xFF));
      }
      std::cout.write(out.data(), out.size());
      return n;
    };
    for(;;);
    int exit_code = 0;
    for(;;){
        vm.sim_till_err();
        if(vm.reg[err] == 31456){
            int start = vm.reg[eax];
            int n     = vm.reg[ebx];
            vm.reg[eax] = do_sys_read(start, n);
            vm.reg[err] = 0;
            continue;
        }
        if(vm.reg[err] == 31457){
            int start = vm.reg[eax];
            int n     = vm.reg[ebx];
            vm.reg[eax] = do_sys_write(start, n);
            vm.reg[err] = 0;
            continue;
        }
        if(vm.reg[err] == vm_exec_request){
            int status=g_vm_exec_callback?g_vm_exec_callback(nullptr,vm,vm.reg[eax],vm.reg[ebx],vm.reg[ecx],vm.reg[edx]):-1;
            vm.reg[eax]=status;
            vm.reg[err]=0;
            continue;
        }
        if(vm.reg[err] == 31458){
          auto&reg=vm.reg;auto&mem=vm.mem;
          vector<string> callstack;
          int ebp_value=reg[ebp];
          int eip_value=reg[eip];
          for(int i=0;i<1000;i++)
          {
            qap_add_back(callstack)=pad_bef(IToS(eip_value),6)+" ;  "+(ebp_value==vm.dno?"dno":vm.ip2str(mem[ebp_value+1]-1));
            std::cout<<callstack.back()<<std::endl;
            if(ebp_value==vm.dno)break;
            eip_value=mem[ebp_value+1];
            ebp_value=mem[ebp_value];
          }
          for(;;);
          vm.reg[err] = 0;
          continue;
        }
        if(vm.reg[err]){
            exit_code = vm.reg[err];
            break;
        }
        //break;
    }
    std::cout.flush();
    return exit_code;
}
#else
int main(){
  t_machine m;
  m.def_app();
  auto str=m.get_mashkod();
  file_put_contents("mashkod.txt",str);
}
#endif/*
int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow)
{
  GlobalEnv global_env(hInstance,hPrevInstance,lpCmdLine,nCmdShow);
  auto cmdline=string(GlobalEnv::Get().lpCmdLine);
  auto last_param=cmdline.empty()?"":split(cmdline," ").back();
  if(last_param=="REGS_AND_CMDS")
  {
    vector<string> out;
    for(int i=0;i<num_of_registers;i++)qap_add_back(out)=t_machine::reg2str(i);
    auto text=join(out,",");
    out.clear();qap_add_back(out)=text;
    for(int i=0;out.back().size();i++)qap_add_back(out)=t_machine::cmd2body(i);
    out.pop_back();
    text=join(out,"\n");
    file_put_contents("regs_and_cmds.txt",text);
    TerminateProcess(GetCurrentProcess(),0);
  }
  if(last_param=="console_by_adler"){
    t_machine vm;
    vm.mem.resize(1024*1024*4);
    vm.reg.resize(num_of_registers);
    pmem=vm.mem.data();
    preg=vm.reg.data();
    vm.reg[err]=0;
    vm.dno=1024*16;
    vm.reg[esp]=vm.dno;
    vm.reg[ebp]=vm.dno;
      
    #ifndef CL_WITHOUT_ASM_APP
      vm.def_app();
    #else
      vm.load_mashkod();
    #endif
    for(;;){
      vm.sim_till_err();
      if(vm.reg[err]==31456){
        auto start=vm.reg[eax];
        auto n=vm.reg[ebx];
        //sys_read impl here with vm.reg[eax]=...;
        vm.reg[err]=0;
      }
      if(vm.reg[err]==31457){
        auto start=vm.reg[eax];
        auto n=vm.reg[ebx];
        //sys_write impl here with vm.reg[eax]=...;
        vm.reg[err]=0;
      }
      if(vm.reg[err]){
        return vm.reg[err];
      }
    }
  }
  if(last_param=="console"){
  }
  main(0,0);
  return 0;
}*/
#endif
//<<<<<=====main