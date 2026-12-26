---
2026.12.26 17:12:36.998
// Ѕазовые формы скал€рного SSE2 (reg = XMM0..7, mem = [base + disp32])
#define SSE2_BIN_RM(CMD, MN, OP) \
  CMD(OP(xmm[dst], xmm[src]))   \
  CMD(OP(xmm[dst], mem[src]))
/* SSE2_BIN_RM */

#define SSE2_MOV_BIDIR(CMD, MN, OP_LOAD, OP_STORE) \
  CMD(OP_LOAD (xmm[dst], xmm[src]))   \
  CMD(OP_LOAD (xmm[dst], mem[src]))   \
  CMD(OP_STORE(mem[dst], xmm[src]))
/* SSE2_MOV_BIDIR */

#define SSE2_CVT_I2F(CMD, MN, OP) \
  CMD(OP(xmm[dst], reg32[src]))   \
  CMD(OP(xmm[dst], mem32[src]))
/* SSE2_CVT_I2F */

#define SSE2_CVT_F2I(CMD, MN, OP) \
  CMD(OP(reg32[dst], xmm[src]))   \
  CMD(OP(mem32[dst], xmm[src]))
/* SSE2_CVT_F2I */

#define SSE2_CMP_SS(CMD, MN, OP, CC) \
  CMD(OP(xmm[dst], xmm[src], CC))   \
  CMD(OP(xmm[dst], mem[src], CC))
/* SSE2_CMP_SS */
---
2026.12.26 17:12:38.901
// јрифметика (разрушающа€ dst, как в x86)
#define SSE2_ALU_LIST(CMD, F) \
  F(CMD, addss,  f3_0f_58) \
  F(CMD, subss,  f3_0f_5c) \
  F(CMD, mulss,  f3_0f_59) \
  F(CMD, divss,  f3_0f_5e) \
  F(CMD, sqrtss, f3_0f_51) \
  F(CMD, minss,  f3_0f_5d) \
  F(CMD, maxss,  f3_0f_5f)
/* SSE2_ALU_LIST */

// —равнени€ через cmpss (предикат CC: 0=eq, 1=lt, 2=le, 3=unord, 4=neq, 5=nlt, 6=nle, 7=ord)
#define SSE2_CMP_LIST(CMD, F) \
  F(CMD, cmpeqss,  0) \
  F(CMD, cmpltss,  1) \
  F(CMD, cmpless,  2) \
  F(CMD, cmpunord, 3) \
  F(CMD, cmpneqss, 4) \
  F(CMD, cmpnltss, 5) \
  F(CMD, cmpnless, 6) \
  F(CMD, cmpordss, 7)
/* SSE2_CMP_LIST */

#define SSE2_CMDS(CMD) \
  SSE2_MOV_BIDIR(CMD, movss,   movss_ld,   movss_st) \
  SSE2_ALU_LIST(CMD, SSE2_BIN_RM) \
  SSE2_CVT_I2F(CMD, cvtsi2ss,  f3_0f_2a) \
  SSE2_CVT_F2I(CMD, cvttss2si, f3_0f_2c) \
  SSE2_CVT_F2I(CMD, cvtss2si,  f3_0f_2d) \
  CMD(ucomiss(xmm[a], xmm[b])) \
  CMD(ucomiss(xmm[a], mem[b]))
/* SSE2_CMDS */
---
2026.12.26 17:12:45.881
struct t_x86_sse2_emit {
  std::vector<uint8_t> code;

  void emit_u8(uint8_t b) { code.push_back(b); }
  void emit_i32(int32_t v) {
    const auto* p = reinterpret_cast<const uint8_t*>(&v);
    code.insert(code.end(), p, p + 4);
  }

  // mod=3 (reg-reg), mod=0/1/2 (mem). ƒл€ простоты: disp32 -> mod=0, rm=5 (в 32-bit это [disp32])
  void emit_modrm_disp32(uint8_t reg, int32_t disp32) {
    emit_u8(static_cast<uint8_t>((0u << 6) | ((reg & 7u) << 3) | 5u));
    emit_i32(disp32);
  }
  void emit_modrm_reg(uint8_t reg, uint8_t rm) {
    emit_u8(static_cast<uint8_t>((3u << 6) | ((reg & 7u) << 3) | (rm & 7u)));
  }

  // F3 0F <op> /r
  void ss_rr(uint8_t op, uint8_t dst_xmm, uint8_t src_xmm) {
    emit_u8(0xF3); emit_u8(0x0F); emit_u8(op);
    emit_modrm_reg(dst_xmm, src_xmm);
  }
  void ss_rm_disp32(uint8_t op, uint8_t dst_xmm, int32_t disp32) {
    emit_u8(0xF3); emit_u8(0x0F); emit_u8(op);
    emit_modrm_disp32(dst_xmm, disp32);
  }
  // Store xmm -> [disp32]: 0F 11 /r (movss m32, xmm)
  void movss_store_disp32(int32_t disp32, uint8_t src_xmm) {
    emit_u8(0x0F); emit_u8(0x11);
    emit_modrm_disp32(src_xmm, disp32);
  }

  //  онверсии с GPR32
  void cvtsi2ss_rr(uint8_t dst_xmm, uint8_t src_gpr) {
    emit_u8(0xF3); emit_u8(0x0F); emit_u8(0x2A);
    emit_modrm_reg(dst_xmm, src_gpr);
  }
  void cvttss2si_rr(uint8_t dst_gpr, uint8_t src_xmm) {
    emit_u8(0xF3); emit_u8(0x0F); emit_u8(0x2C);
    emit_modrm_reg(dst_gpr, src_xmm);
  }

  // —равнение с флагами EFLAGS (без F3): 0F 2E /r
  void ucomiss_rr(uint8_t a_xmm, uint8_t b_xmm) {
    emit_u8(0x0F); emit_u8(0x2E);
    emit_modrm_reg(a_xmm, b_xmm);
  }
};
---
2026.12.26 17:12:52.960
---
2026.12.26 17:17:04.523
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

float* pfmem = nullptr; // алиас на те же 32-битные слоты, что и pmem
float* pfreg = nullptr; // массив из num_of_fregisters float (младший lane XMM0..7)
---
2026.12.26 17:17:06.090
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

// ”нарные (в VM Ч как вызовы/хвост SSE2, без раздувани€ CMD_LIKE_ADD)
#define FLOAT_UNARY_LIST(F) \
  F(f_sqrt, ::sqrtf) \
  F(f_exp,  ::expf) \
  F(f_log,  ::logf) \
  F(f_sin,  ::sinf) \
  F(f_cos,  ::cosf) \
  F(f_abs,  ::fabsf)
/* FLOAT_UNARY_LIST */

#define F(CMD, FN) __forceinline void CMD(float& dest, float a) { dest = FN(a); }
FLOAT_UNARY_LIST(F)
#undef F
#define F(CMD, FN) __forceinline void CMD(const float&, float) { QapNoWay(); }
FLOAT_UNARY_LIST(F)
#undef F
#undef FLOAT_UNARY_LIST

// явные конверсии между int-слотами и float-слотами
__forceinline void f_mov(float& dest, float src) { dest = src; }
__forceinline void f_mov(const float&, float)    { QapNoWay(); }
__forceinline void f_inv(float& dest)            { dest = -dest; }
__forceinline void f_i2f(float& dest, int src)   { dest = static_cast<float>(src); }
__forceinline void f_f2i(int&   dest, float src) { dest = static_cast<int>(src); } // аналог cvttss2si
---
2026.12.26 17:17:14.041
struct t_fraw_const {
  __forceinline float operator[](int bits) const { return bits2f(bits); }
};
struct t_fptr_proxy {
  float* mem;
  __forceinline float& operator[](int addr) const { return mem[addr]; }
};

static string cmd2body(int id) {
  int cur_id = 0;
  #define F(BODY) if (id == cur_id++) return #BODY;
  CMDS(F)
  FLOAT_CMDS(F)
  #undef F
  return "";
}

static string freg2str(int id) {
  int cur_id = 0;
  #define F(REG) if (id == cur_id++) return #REG;
  DEF_PRO_FREGISTERS(F)
  #undef F
  return "[... error in freg2str ...]";
}

void new_exec(const t_cmd& cmd) {
  static const t_raw_const  raw;
  static const t_fraw_const fraw;
  #define reg  preg
  #define mem  pmem
  #define freg pfreg
  #define fmem pfmem
  auto& dest = cmd.dest;
  auto& src  = cmd.a;
  auto& a    = cmd.a;
  auto& b    = cmd.b;
  const int base_counter = __COUNTER__ + 1;
  switch (cmd.id) {
    #define ptr(REG)  pmem[reg[REG]]
    #define fptr(REG) pfmem[freg[REG]]
    #define F(BODY) case __COUNTER__ - base_counter: { BODY; break; }
    CMDS(F)
    FLOAT_CMDS(F)
    #undef F
    #undef fptr
    #undef ptr
  }
  #undef fmem
  #undef freg
  #undef mem
  #undef reg
}
---
2026.12.26 17:18:06.839
