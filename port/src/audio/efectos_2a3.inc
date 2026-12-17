/* RKO (20/11/26 07:00) — T8.17 (B): GENERADO por tools/musyx/tabla_2a3.py (no editar a mano). Tabla propia del remuestreo 2 → 3 de los
 * efectos (32 029 → 48 043 Hz): [fase 0-2][tap 0-32], Q15, cada fase suma 32768; el tap i de la fase p multiplica la entrada
 * k0 − i. Prototipo de 97 taps a 3·32 029 Hz, Kaiser β = 7.0, corte 0.92 de la Nyquist de la entrada; retardo 24 salidas. */
#define AU_FX_2A3_TAPS 33
static const int16_t au_fx_2a3_tabla[3][33] = {
    { /* fase 0 */
             3,     -8,     11,     -7,    -13,     61,   -150,    293,   -498,    764,  -1083,
          1435,  -1793,   2122,  -2388,   2561,  30148,   2561,  -2388,   2122,  -1793,   1435,
         -1083,    764,   -498,    293,   -150,     61,    -13,     -7,     11,     -8,      3,
    },
    { /* fase 1 */
             6,    -17,     37,    -62,     89,   -106,     96,    -36,   -103,    354,   -752,
          1344,  -2207,   3534,  -6008,  14581,  25656,  -4997,   1855,   -564,    -79,    391,
          -504,    496,   -423,    322,   -222,    137,    -75,     35,    -13,      3,      0,
    },
    { /* fase 2 */
             3,    -13,     35,    -75,    137,   -222,    322,   -423,    496,   -504,    391,
           -79,   -564,   1855,  -4997,  25656,  14581,  -6008,   3534,  -2207,   1344,   -752,
           354,   -103,    -36,     96,   -106,     89,    -62,     37,    -17,      6,      0,
    },
};
