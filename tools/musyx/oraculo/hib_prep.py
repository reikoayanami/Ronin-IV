#!/usr/bin/env python3
# RKO (18/11/26 23:32) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/ sin cambios (lo usa hibconstruir.sh).
# RKO (18/11/26 20:39) — T8.9 (C), SOLO ÁRBOL PRIVADO: los cambios del oráculo híbrido de MusyX sobre una copia del árbol a la que ya se le han aplicado
# tools/pad/hibrido.patch y hibrido_scon4.diff (hib_src). Idempotente sobre una copia recién sincronizada. Lo usa hibconstruir.sh.
#  - el modo normal (SCON4_HYBRID=1): MusyX (0x801DF8D4-0x801FD7E8) deja de estar en hyb_deny: sus stubs se interpretan; lo que tiene C, en C;
#  - el modo «MusyX entero desde el asm» (además HYB_MUSYX_ASM=1): las 26 TU de MusyX se interpretan aunque tengan C: el gancho del intérprete
#    las sigue, gfn_host_of da un trampolín al asm para los punteros a función de MusyX (callbacks de la AI, la DSP y el ARQ), y las entradas
#    con C que llama el C del juego (sndInit, sndSetHooks, sndPushGroup, sndPopGroup y los «prepare»/«update» de reverb y eco) pasan por un
#    --wrap que salta al asm;
#  - las entradas de la API que siguen en shim (mx_asm de os/musyx_shim.c): con SCON4_HYBRID=1, el asm con todos sus argumentos (los de pila
#    también: sndFXStartPara con 2 pares tiene 9);
#  - la espera activa de salInitDsp («while (!salDspInitIsDone)», sin llamadas): en el «beq» del bucle (0x801FC28C, igual en las dos
#    versiones) el intérprete hace gos_espera_activa() si va a saltar, como el C (una por vuelta fallida);
#  - gfn_guest_of de una dirección del DOL (un puntero a función que el asm pasa a una función del port): la misma dirección.
import re, sys
H = sys.argv[1]
def rd(p): return open(f'{H}/{p}', encoding='utf-8').read()
def wr(p, s): open(f'{H}/{p}', 'w', encoding='utf-8').write(s)
def sub(p, a, b, n=1):
    s = rd(p)
    if b in s: return
    assert s.count(a) == n, (p, a[:60], s.count(a))
    wr(p, s.replace(a, b))

WRAP = {'sndInit': 0x801F7BDC, 'sndSetHooks': 0x801FB408, 'sndPushGroup': 0x801F1D28, 'sndPopGroup': 0x801F2074,
        'sndAuxCallbackPrepareDelay': 0x801FD774, 'sndAuxCallbackPrepareReverbHI': 0x801FC588,
        'sndAuxCallbackUpdateSettingsReverbHI': 0x801FC530}
# RKO (19/11/26 07:25) — T8.12 (B): las 8 entradas de snd_synthapi.c, ya con C (antes, shim con mx_asm): con HYB_MUSYX_ASM, al asm (las de 9
# argumentos, sndFXStartPara con 2 pares y sndSetAuxProcessingCallbacks, con los de pila por ARGS16 de hib_pila.py); sin él, a su C.
WRAP.update({'sndFXCtrl': 0x801E6EF4, 'sndFXKeyOff': 0x801E6F54, 'sndFXStartPara': 0x801E6F94, 'sndFXCheck': 0x801E70F8,
             'sndVolume': 0x801E7144, 'sndMasterVolume': 0x801E71A4, 'sndOutputMode': 0x801E7238,
             'sndSetAuxProcessingCallbacks': 0x801E7324})

# CMakeLists: el híbrido en scon4_guest; el --wrap y scon4_os entero en scon4-core
c = rd('port/CMakeLists.txt')
a = 'add_library(scon4_guest STATIC src/guestmem.c src/dolload.c src/sha1.c src/guestfn.c src/boot.c src/coro.c ${SCON4_CORO_S})'
if 'src/hyb.c' not in c:
    assert c.count(a) == 1
    c = c.replace(a, a[:-1] + ' src/hyb.c src/hyb_x86_64.S ../tools/ppcdiff/ppc_interp.c)  # T5.66/T8.9: híbrido, SOLO ÁRBOL PRIVADO')
    a2 = 'target_link_options(scon4-core PRIVATE -rdynamic)\n'
    assert c.count(a2) == 1
    c = c.replace(a2, a2 + 'target_sources(scon4-core PRIVATE src/hyb_wrap.c)  # T8.9 (C): híbrido, SOLO ÁRBOL PRIVADO\n'
                  + ''.join(f'target_link_options(scon4-core PRIVATE -Wl,--wrap={n})\n' for n in WRAP))
    a3 = 'target_link_libraries(scon4-core -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen'
    assert c.count(a3) == 1
    c = c.replace(a3, 'target_link_libraries(scon4-core -Wl,--whole-archive scon4_game scon4_os -Wl,--no-whole-archive -Wl,--whole-archive scon4_gen')
    wr('port/CMakeLists.txt', c)

# los --wrap: con HYB_MUSYX_ASM al asm, si no a la función del port
w = ['/* T8.9 (C), SOLO ÁRBOL PRIVADO: las entradas de MusyX con C que llama el C del juego; con HYB_MUSYX_ASM=1, su asm (hyb.c) */',
     'extern int hyb_musyx_asm_on;']
for n, ad in WRAP.items():
    w.append(f'__attribute__((naked)) void __wrap_{n}(void) {{ __asm__("cmpl $0, hyb_musyx_asm_on(%rip)\\n\\tjne 1f\\n\\tjmp __real_{n}\\n'
             f'1:\\tmovl $0x{ad:08X}, %r11d\\n\\tjmp hyb_stub_entry"); }}')
wr('port/src/hyb_wrap.c', '\n'.join(w) + '\n')

# gen_guest.py: trampolines al asm de todas las funciones de MusyX
sub('tools/gen_guest.py', '    fn += ["};", f"const unsigned gfn_count = {len(funcs)};", ""]\n',
    '    fn += ["};", f"const unsigned gfn_count = {len(funcs)};", ""]\n'
    '    # T8.9 (C), SOLO ÁRBOL PRIVADO: trampolines «MusyX entero desde el asm» (hyb.c, hyb_asm_redirect)\n'
    '    mus = [s for s in funcs if 0x801DF8D4 <= s["addr"] < 0x801FD7E8]\n'
    '    fn += [f"__attribute__((naked)) static void hybasm_{s[\'c\']}(void) {{ __asm__(\\"movl $0x{s[\'addr\']:08X}, %r11d\\\\n\\\\tjmp hyb_stub_entry\\"); }}" for s in mus]\n'
    '    fn += ["const struct { unsigned a; void* f; } hyb_asm_tab[] = {"] + [f"    {{0x{s[\'addr\']:08X}u, (void*)hybasm_{s[\'c\']}}}," for s in mus] + ["};", f"const unsigned hyb_asm_n = {len(mus)};", ""]\n')

# hyb_deny.h: MusyX fuera
sub('port/src/hyb_deny.h', '    {0x801D975Cu, 0x801FD7E8u},\n',
    '    {0x801D975Cu, 0x801DF8D4u},  /* T8.9 (C): MusyX (0x801DF8D4-0x801FD7E8) ya no: sus stubs se interpretan */\n')

# ppc_interp: gancho de pc
sub('tools/ppcdiff/ppc_interp.c', '        insn = ld32(pc);\n',
    '        insn = ld32(pc);\n        if (pc == ppc_pc_gancho_dir && ppc_pc_gancho) ppc_pc_gancho(c); /* T8.9 (C), SOLO ÁRBOL PRIVADO */\n')
sub('tools/ppcdiff/ppc_interp.c', 'PpcResult ppc_run(PpcCpu* c, PpcCallHook hook, void* user, uint64_t max_steps) {\n',
    '/* T8.9 (C), SOLO ÁRBOL PRIVADO: una dirección vigilada (hyb.c: la espera activa de salInitDsp) */\n'
    'uint32_t ppc_pc_gancho_dir = 0xFFFFFFFFu;\nvoid (*ppc_pc_gancho)(PpcCpu* c);\n'
    'PpcResult ppc_run(PpcCpu* c, PpcCallHook hook, void* user, uint64_t max_steps) {\n')

# guestfn.c: trampolines y direcciones del DOL
sub('port/src/guestfn.c', 'void* gfn_host_of(uint32_t guest) {\n    if (!guest) return NULL;\n',
    'void* hyb_asm_redirect(uint32_t guest); /* T8.9 (C), SOLO ÁRBOL PRIVADO: hyb.c */\n'
    'void* gfn_host_of(uint32_t guest) {\n    if (!guest) return NULL;\n    {\n        void* t = hyb_asm_redirect(guest);\n        if (t) return t;\n    }\n')
sub('port/src/guestfn.c', 'uint32_t gfn_guest_of(void* host) {\n    if (!host) return 0;\n',
    'uint32_t gfn_guest_of(void* host) {\n    if (!host) return 0;\n'
    '    /* T8.9 (C), SOLO ÁRBOL PRIVADO: un puntero a función que pasa el asm interpretado ya es su dirección del DOL */\n'
    '    if ((uintptr_t)host >= 0x80003100u && (uintptr_t)host < 0x81800000u && gfn_by_guest((uint32_t)(uintptr_t)host)) return (uint32_t)(uintptr_t)host;\n')

# musyx_shim.c: mx_asm → el intérprete
sub('port/src/os/musyx_shim.c', '    (void)n, (void)a;\n    return (u32)gunimpl_hit(addr, name, caller);\n',
    '    u32 hyb_mx_asm(u32 addr, const char* name, void* caller, u32 n, const u32* a); /* T8.9 (C), SOLO ÁRBOL PRIVADO: hyb.c */\n'
    '    return hyb_mx_asm(addr, name, caller, n, a);\n')

# hyb.c: el modo asm entero, mx_asm y la espera de salInitDsp
sub('port/src/hyb.c', '        name = g->name;\n',
    '        name = g->name;\n'
    '        if (hyb_musyx_asm_on && t >= 0x801DF8D4u && t < 0x801FD7E8u && !gfn_is_unimpl(g)) { count_fn(g); return PPC_CALL_FOLLOW; } /* T8.9 (C) */\n')
h = rd('port/src/hyb.c')
if 'hyb_mx_asm' not in h:
    h = h.replace('static int hook(PpcCpu* c, uint32_t t, int tail, void* user);\n',
                  'static int hook(PpcCpu* c, uint32_t t, int tail, void* user);\nint hyb_musyx_asm_on; /* T8.9 (C): HYB_MUSYX_ASM=1 */\n', 1)
    h += r'''
/* ===================================================================== T8.9 (C), SOLO ÁRBOL PRIVADO: el oráculo de MusyX ==== */
extern uint32_t ppc_pc_gancho_dir;
extern void (*ppc_pc_gancho)(PpcCpu* c);
void gos_espera_activa(void);
#define SALINITDSP_BEQ 0x801FC28Cu   /* «beq .L_801FC284» del bucle de salInitDsp (G4NJDA y SG4JDA) */
static void hyb_espera_dsp(PpcCpu* c) {
    static int visto;
    const uint8_t* q = gmem_host(SALINITDSP_BEQ);
    if (((uint32_t)q[0] << 24 | q[1] << 16 | q[2] << 8 | q[3]) != 0x4182FFF8u) {
        if (!visto++) fprintf(stderr, "HYB: 0x%08X no es el beq de salInitDsp: sin espera activa\n", SALINITDSP_BEQ);
        return;
    }
    if (c->cr & 0x20000000u) gos_espera_activa(); /* cr0.eq: salDspInitIsDone == 0, vuelve al bucle */
}
__attribute__((constructor)) static void hyb_t89_ini(void) {
    const char* e = getenv("HYB_MUSYX_ASM");
    hyb_musyx_asm_on = e && *e && *e != '0' && hyb_on();
    ppc_pc_gancho_dir = SALINITDSP_BEQ;
    ppc_pc_gancho = hyb_espera_dsp;
    if (hyb_musyx_asm_on) fprintf(stderr, "HYB: MusyX entero desde el asm (HYB_MUSYX_ASM)\n");
}
extern const struct { unsigned a; void* f; } hyb_asm_tab[];
extern const unsigned hyb_asm_n;
void* hyb_asm_redirect(uint32_t a);
void* hyb_asm_redirect(uint32_t a) {
    unsigned lo = 0, hi = hyb_asm_n;
    if (!hyb_musyx_asm_on || a < 0x801DF8D4u || a >= 0x801FD7E8u) return NULL;
    while (lo < hi) {
        unsigned m = (lo + hi) / 2;
        if (hyb_asm_tab[m].a < a) lo = m + 1;
        else hi = m;
    }
    return lo < hyb_asm_n && hyb_asm_tab[lo].a == a ? hyb_asm_tab[lo].f : NULL;
}
/* las entradas de la API en shim con gos_musyx() == 1 (os/musyx_shim.c, mx_asm): el asm con a[0..n) (r3-r10 y el resto en la pila del
 * llamador, desde 8(r1), como el EABI) */
uint32_t hyb_mx_asm(uint32_t addr, const char* name, void* caller, uint32_t n, const uint32_t* a);
uint32_t hyb_mx_asm(uint32_t addr, const char* name, void* caller, uint32_t n, const uint32_t* a) {
    const GuestFn* g = gfn_by_guest(addr);
    PpcCpu c;
    PpcResult r;
    int s;
    if (!hyb_on() || !g) return (uint32_t)gunimpl_hit(addr, name, caller);
    count_fn(g);
    memset(&c, 0, sizeof c);
    s = slot_get();
    c.r[1] = slot_lo[s] + CORO_STACK_SIZE - 0x1000;
    for (uint32_t k = 0; k < n; k++) {
        if (k < 8) {
            c.r[3 + k] = a[k];
        } else {
            uint8_t* p = gmem_host(c.r[1] + 8 + 4 * (k - 8));
            p[0] = (uint8_t)(a[k] >> 24), p[1] = (uint8_t)(a[k] >> 16), p[2] = (uint8_t)(a[k] >> 8), p[3] = (uint8_t)a[k];
        }
    }
    c.r[2] = 0x8027FCA0u, c.r[13] = 0x8027E920u, c.lr = PPC_RET_MAGIC, c.pc = addr;
    r = ppc_run(&c, hook, NULL, 400000000ull);
    slot_busy[s] = 0;
    if (r.st != PPC_OK) {
        report_fail(g->name, &r);
        gunimpl_any_hits++;
        return 0;
    }
    return c.r[3];
}
'''
    wr('port/src/hyb.c', h)
print('hib_prep ok')
