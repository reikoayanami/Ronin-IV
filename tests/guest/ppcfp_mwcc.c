/* RKO (26/09/26 17:15) — T4.5: lado MWCC de ppcfp.h: cada macro debe generar su instrucción de Gekko
 * (tools/check_ppcfp_mwcc.py mira el código de cada función). */
#include "guest/ppcfp.h"

f32 t_fmadds(f32 a, f32 c, f32 b) { return PPC_FMADDS(a, c, b); }
f32 t_fmsubs(f32 a, f32 c, f32 b) { return PPC_FMSUBS(a, c, b); }
f32 t_fnmadds(f32 a, f32 c, f32 b) { return PPC_FNMADDS(a, c, b); }
f32 t_fnmsubs(f32 a, f32 c, f32 b) { return PPC_FNMSUBS(a, c, b); }
f64 t_fmadd(f64 a, f64 c, f64 b) { return PPC_FMADD(a, c, b); }
f64 t_fmsub(f64 a, f64 c, f64 b) { return PPC_FMSUB(a, c, b); }
f32 t_fmuls(f32 a, f32 c) { return PPC_FMULS(a, c); }
f32 t_fres(f32 x) { return PPC_FRES(x); }
f64 t_frsqrte(f64 x) { return PPC_FRSQRTE(x); }
f64 t_fsel(f64 a, f64 b, f64 c) { return PPC_FSEL(a, b, c); }
s32 t_fctiwz(f64 x) { return PPC_FCTIWZ(x); }
u32 t_fp2u(f64 x) { return PPC_FP2U(x); }
