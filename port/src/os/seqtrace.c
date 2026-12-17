/* RKO (27/09/26 10:20) — T5.19: traza de la VM SEQ en el port (solo depuración). Con SCON4_SEQ_TRACE=1 cada opcode
 * despachado escribe en stderr: frame de la VM, hilo, desplazamiento en el script, grupo y la palabra del opcode con
 * las 3 siguientes (el tamaño lo decide el opcode). SCON4_SEQ_TRACE=N limita a N líneas. Es el «volcado del bytecode»
 * que se ejecuta de verdad: así se ve qué opcodes hay que portar.
 * RKO (07/11/26 12:29) — T7.12b (A): las direcciones de consola de los punteros, con gmem_guest (antes (uint32_t)(uintptr_t): identidad). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "guestmem.h"

static long trace_left = -1;  /* -1: sin leer el entorno */

static uint32_t be32(uint32_t a) {
    const uint8_t* p = gmem_host(a);
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

/* RKO (21/10/26 18:37) — T5.71: el r7 que ve un manejador al entrar. SEQ_Exec no toca r7 entre despachos y SEQ_CmdSEQ2 (grupo
 * 01) lo carga con la palabra de su instrucción (lwz r7, 0x0(r5) en 0x800A56B4); el gancho «Random Select» de SCON4
 * (seq_opcode_group_3C 0x16) lo mira para saber si llega justo detrás de un b, bnz o bl. Se modelaba solo ese caso: la
 * palabra de la instrucción anterior de la cadena si era del grupo 01, y 0 si no (corregido en T5.71 s2, abajo).
 * Estado del host solo dentro de una cadena de instrucciones: no hace falta guardarlo en una instantánea (ya no vale desde
 * T5.71 s2: ver abajo). */
/* RKO (21/10/26 19:37) — T5.71 s2: el modelo de T5.71 s1 se quedaba corto. Contrastado con la cueva interpretada (modo híbrido con
 * la VM en asm y el r7 encadenado de un manejador al siguiente), r7 no lo pone «el manejador anterior» sino el último que lo
 * escribió: los que no lo tocan lo dejan pasar. En la selección de SCON4 el cursor encima de «Random Select» hace b (01/32) →
 * 3B/01 → 3B/01 → 3C/16: la consola ve r7 = 0x01320000 y sortea un personaje en cada frame, y el modelo viejo daba 0x28 (los
 * dos 3B/01 en medio); también bl → 3C/00 → 3C/15 → 3C/16. Ahora: grupo 01 → r7 = la palabra (para lo que mira el gancho es
 * exacto: las únicas palabras que valen 0x01320000/0x013C0000/0x01340000 son b, bl y bnz sin operandos, que salen con r7 =
 * palabra); otro manejador → r7 igual si ningún camino de su caso (subopcode) escribe r7, y 0 si alguno puede. La tabla
 * seq_r7_w sale de un análisis estático del DOL de SG4JDA (tools/r7tab.py: sigue cada caso desde el árbol de cmpwi
 * o la tabla de salto del subopcode hasta los blr, con los callees de forma transitiva; una llamada indirecta sin resolver
 * cuenta como escritura; conservador: un camino que no se tome también cuenta). Solo la usa el gancho, bajo SCON4(). Queda
 * fuera el primer despacho de cada bucle de SEQ_Exec/Msg/Exit (en la consola, r7 = lo que deje el llamador). */
/* RKO (21/10/26 20:44) — T5.71 s2 (revisión): con este modelo seq_r7_cur cruza cadenas y frames (los manejadores que no
 * escriben r7 lo dejan pasar y ningún bucle lo pone a 0 al empezar), así que ya no es estado de una sola cadena: una
 * instantánea (rollback, ADR 005) tendría que guardarlo. En la consola tampoco se conserva siempre: en la tarea de la
 * selección, TCGSEQ_Task llama a TCG_UpdateCellData (escribe r7 en su bucle de celdas) después de SEQ_Exec, así que de un
 * frame al siguiente r7 cambia; en cambio, de SEQ_Msg a SEQ_Exec en la misma llamada pasa intacto (set_lpCTD no lo toca).
 * Solo importa para un 3C/16 con 0x6DAD que abra cadena: en las sondas contrastadas con la VM en asm (casillas 38 y 1,
 * １人から４人, y la casilla 38 con otro arranque y con la plantilla de SCON4) el hash sale igual frame a frame. */
static const uint32_t seq_r7_w[101][8] = {
    {0x0000011Cu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 00 SEQ_CmdSEQ1__FP6_SEQ_TP6SREG_TPUi M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 01 SEQ_CmdSEQ2__FP6_SEQ_TP6SREG_TPUi W */
    {0x0000D0FFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 02 SEQ_CmdTSK__FP6_SEQ_TP6SREG_TPUi M */
    {0x00000007u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 03 SEQ_CmdREG__FP6_SEQ_TP6SREG_TPUi M */
    {0x00FFFF9Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 04 SEQ_CmdI__FP6_SEQ_TP6SREG_TPUi M */
    {0x007FFF9Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 05 SEQ_CmdIC__FP6_SEQ_TP6SREG_TPUi M */
    {0x007FFF9Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 06 SEQ_CmdIS__FP6_SEQ_TP6SREG_TPUi M */
    {0x003FFF9Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 07 SEQ_CmdIL__FP6_SEQ_TP6SREG_TPUi M */
    {0x0003FFFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 08 SEQ_CmdF__FP6_SEQ_TP6SREG_TPUi M */
    {0x000013F3u, 0x00000040u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 09 SEQ_CmdP__FP6_SEQ_TP6SREG_TPUi M */
    {0x0000001Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0A SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi M */
    {0x083FFBFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0B SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi M */
    {0x000002BFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0C SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi M */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0D SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi T */
    {0x0000017Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0E SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi M */
    {0x003BDFFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 0F SEQ_CmdFILE__FP6_SEQ_TP6SREG_TPUi M */
    {0x3BFFFFFFu, 0x10000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 10 seq_opcode_group_10 M */
    {0x0000007Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 11 SEQ_CmdOBJ__FP6_SEQ_TP6SREG_TPUi M */
    {0x7FBFFF3Fu, 0x0000003Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 12 seq_opcode_group_12 M */
    {0x00FF7FBFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 13 seq_opcode_group_13 M */
    {0x01FF7FFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 14 seq_opcode_group_14 M */
    {0x00000FF7u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 15 SEQ_CmdPAUSE__FP6_SEQ_TP6SREG_TPUi M */
    {0x000CDFFBu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 16 seq_opcode_group_16 M */
    {0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 17 seq_opcode_group_17 M */
    {0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 18 seq_opcode_group_18 M */
    {0x0000007Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 19 SEQ_CmdPRT__FP6_SEQ_TP6SREG_TPUi M */
    {0xDFF00007u, 0x0003FF03u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1A seq_opcode_group_1A M */
    {0x00000007u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1B seq_opcode_group_1B M */
    {0x00000005u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1C seq_opcode_group_1C M */
    {0x00F004BFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1D seq_opcode_group_1D M */
    {0x000000FFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1E seq_opcode_group_1E M */
    {0x00000FFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 1F seq_opcode_group_1F M */
    {0xFF2BDFFFu, 0xF3B07FFEu, 0x00000007u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 20 seq_opcode_group_20 M */
    {0xFFEF0FB1u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 21 seq_opcode_group_21 M */
    {0x38780FFDu, 0x000002D0u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 22 seq_opcode_group_22 M */
    {0x000FFFEFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 23 seq_opcode_group_23 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 24 seq_opcode_group_24 W */
    {0x000012C7u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 25 seq_opcode_group_25 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 26 seq_opcode_group_26 W */
    {0x1D1E333Fu, 0x00067200u, 0x00000000u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 27 seq_opcode_group_27 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 28 seq_opcode_group_28 W */
    {0x0000003Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 29 seq_opcode_group_29 M */
    {0xFFFDFF8Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2A seq_opcode_group_2A M */
    {0x0000001Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2B seq_opcode_group_2B M */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2C seq_opcode_group_2C T */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2D seq_opcode_group_2D T */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2E seq_opcode_group_2E T */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 2F seq_opcode_group_2F T */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 30 seq_opcode_group_30 T */
    {0x6FFF4CEFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 31 seq_opcode_group_31 M */
    {0x02218A87u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 32 seq_opcode_group_32 M */
    {0x5FE14243u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 33 seq_opcode_group_33 M */
    {0x00002C00u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 34 seq_opcode_group_34 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 35 0x0 W */
    {0x00005FFFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 36 seq_opcode_group_36 M */
    {0x00064C01u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000005u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 37 seq_opcode_group_37 M */
    {0x000003DFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x0000000Fu, 0x00000000u, 0x00000000u, 0x00000000u}, /* 38 seq_opcode_group_38 M */
    {0x0403800Eu, 0x00000010u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 39 seq_opcode_group_39 M */
    {0x000007FFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3A seq_opcode_group_3A M */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3B seq_opcode_group_3B T */
    {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3C seq_opcode_group_3C T */
    {0x00006C07u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3D seq_opcode_group_3D M */
    {0x000000A0u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3E seq_opcode_group_3E M */
    {0x00000101u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 3F seq_opcode_group_3F M */
    {0xD982F80Fu, 0x00000015u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 40 seq_opcode_group_40 M */
    {0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 41 seq_opcode_group_41 M */
    {0x000001CFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 42 seq_opcode_group_42 M */
    {0x0000003Bu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 43 seq_opcode_group_43 M */
    {0x00000009u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 44 seq_opcode_group_44 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 45 0x0 W */
    {0x0000067Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 46 seq_opcode_group_46 M */
    {0x000000CFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 47 seq_opcode_group_47 M */
    {0x00080000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 48 seq_opcode_group_48 M */
    {0x000006E4u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 49 seq_opcode_group_49 M */
    {0x00000005u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 4A seq_opcode_group_4A M */
    {0x0007E1F1u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 4B seq_opcode_group_4B M */
    {0x00000040u, 0x00001740u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 4C seq_opcode_group_4C M */
    {0x0000000Fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 4D seq_opcode_group_4D M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 4E 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 4F 0x0 W */
    {0x00002320u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u}, /* 50 seq_opcode_group_50 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 51 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 52 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 53 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 54 0x0 W */
    {0x000200EFu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000003u, 0x00000001u, 0x00000000u, 0x00000000u}, /* 55 seq_opcode_group_55 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 56 seq_opcode_group_56 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 57 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 58 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 59 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5A 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5B seq_opcode_group_5B W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5C seq_opcode_group_5C W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5D 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5E 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 5F 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 60 0x0 W */
    {0xC11504F3u, 0x30191560u, 0x30010CC0u, 0x00008000u, 0x800740EDu, 0x00007C00u, 0x00007300u, 0x00010000u}, /* 61 seq_opcode_group_61 M */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 62 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 63 0x0 W */
    {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu}, /* 64 0x0 W */
};
static uint32_t seq_r7_cur;
uint32_t seq_r7_prev;

/* RKO (17/11/26 14:44) — T8.7 (C): el reinicio en caliente (port/src/core/reinicio.c) deja el modelo del r7 como al arrancar */
void gos_seqtrace_reinicio(void) { seq_r7_cur = seq_r7_prev = 0; }

void seq_trace(const void* seq, const void* r, const void* pc) {
    uint32_t w = be32(gmem_guest(pc));
    uint32_t grp = w >> 24, sub = (w >> 16) & 0xFF;
    seq_r7_prev = seq_r7_cur;
    if (grp == 0x01)
        seq_r7_cur = w;
    else if (grp >= 101 || ((seq_r7_w[grp][sub >> 5] >> (sub & 31)) & 1u))
        seq_r7_cur = 0;
    if (trace_left < 0) {
        const char* e = getenv("SCON4_SEQ_TRACE");
        trace_left = e ? (atol(e) > 1 ? atol(e) : 1000000000L) : 0;
    }
    if (trace_left == 0) return;
    trace_left--;
    uint32_t s = gmem_guest(seq), a = gmem_guest(pc);
    uint32_t reg = be32(s + 0x14), script = be32(s + 0x24);
    uint32_t frame = be32(reg + 0x1C), tid = be32(reg + 0x04);
    fprintf(stderr, "SEQ f=%u t=%08X regs=%08X +%05X  %02X | %08X %08X %08X %08X\n", frame, tid,
            gmem_guest(r), a - script, be32(a) >> 24, be32(a), be32(a + 4), be32(a + 8), be32(a + 12));
}

/* RKO (27/09/26 09:35) — T5.20: subopcode sin portar dentro de un grupo que el port solo tiene en parte (el DOL usa el
 * asm original del grupo entero). Avisa una vez por (grupo, subopcode) con «SEQ-UNIMPL» (lo recoge tools/frontier.sh)
 * y devuelve NULL: el hilo cede en ese opcode, como con un stub UNIMPL. */
extern unsigned int gunimpl_any_hits;   /* guestfn.c */

void* seq_unimpl_case(const char* fn, const void* pc) {
    static uint32_t seen[64];
    static int nseen;
    uint32_t w = be32(gmem_guest(pc)), key = w >> 16;
    gunimpl_any_hits++;
    for (int i = 0; i < nseen; i++)
        if (seen[i] == key) return NULL;
    if (nseen < 64) seen[nseen++] = key;
    fprintf(stderr, "SEQ-UNIMPL %s subopcode %02X (%08X %08X %08X)\n", fn, (w >> 16) & 0xFF, w,
            be32(gmem_guest(pc) + 4), be32(gmem_guest(pc) + 8));
    return NULL;
}

/* RKO (11/12/26 06:40) — T9.18b (B): opcode fuera de la tabla de la VM (byte alto ≥ 101) o con entrada nula (seq_cmd_de en
 * seq.h). Caso conocido: sg4_modo_3mc_score, el relevo del 3MC (entrada 0xCC) en el guion de Tayuya de SCON4 (chr/tay/0000.seq)
 * arranca un hilo en relleno 0xCC; la consola también cae ahí (Dolphin, T7.15). Qué hace la consola (leído del DOL, igual en G4NJDA y
 * SG4JDA): lbl_802103A0[0xCC] = 0x800CF25C = get_song+0x3DC, sin su prólogo: sprintf(sp+8, "m%03d", r31 de SEQ_Exec) y
 * sprintf(sp+0x14, "audio/bgm/%s.trk") sobre el marco del llamador, fn_800CDD8C (abrir la pista: en Dolphin «DVDOpen(): file
 * 'audio/bgm/m480.trk' was not found»), y el epílogo de get_song (lwz r0,0x124(r1); addi r1,r1,0x120; blr) vuelve a una dirección
 * de la pila ajena: «Unhandled Exception 3» (ISI). Es decir, la consola se cuelga en ese relevo. Comportamiento del port, definido: avisa
 * «SEQ-FUERA» por stderr (el registro de la app) una vez por pc (hasta 64) y
 *   - en el bucle de hilos (SG_TID = n < 0x10000) termina ese hilo: ST_PC = 0 y devuelve NULL (SEQ_Exec lo cuenta como muerto);
 *   - en un manejador (hook, evento, mensaje, fin: SG_TID = 0xFFFx....) devuelve NULL: se corta el manejador y el hilo sigue.
 * Cuenta en gunimpl_any_hits como un SEQ-UNIMPL (seq_handler_check restaura el SP si hiciera falta). */
struct _SEQ_T;
struct SREG_T;
unsigned int* seq_op_fuera(struct _SEQ_T* seq, struct SREG_T* r, unsigned int* pc);

unsigned int* seq_op_fuera(struct _SEQ_T* seq, struct SREG_T* r, unsigned int* pc) {
    static uint32_t seen[64];
    static int nseen;
    uint32_t a = gmem_guest(pc), w = be32(a);
    uint32_t s = gmem_guest(seq), reg = be32(s + 0x14), script = be32(s + 0x24);
    uint32_t tid = be32(reg + 0x04);
    int hilo = tid < 0x10000u;
    gunimpl_any_hits++;
    if (hilo) {
        uint8_t* p = (uint8_t*)r + 0x16 * 4;   /* ST_PC (seq.h), big-endian */
        p[0] = p[1] = p[2] = p[3] = 0;
    }
    for (int i = 0; i < nseen; i++)
        if (seen[i] == a) return NULL;
    if (nseen < 64) seen[nseen++] = a;
    fprintf(stderr, "SEQ-FUERA: opcode %02X fuera de la tabla de la VM (%08X %08X) en seq %08X +%05X, t=%08X f=%u: %s\n",
            (unsigned)(w >> 24), (unsigned)w, (unsigned)be32(a + 4), (unsigned)s, (unsigned)(a - script), (unsigned)tid,
            (unsigned)be32(reg + 0x1C), hilo ? "hilo terminado" : "manejador cortado");
    return NULL;
}

/* RKO (02/10/26 20:20) — T5.49: manejador cortado por un SEQ-UNIMPL o un stub con la pila descuadrada → restaurar el SP (seq.h) */
void seq_handler_check(const void* seq, void* r, const void* pc0, int32_t sp0, unsigned int hits0) {
    static uint32_t seen[64];
    static int nseen;
    uint32_t key = gmem_guest(pc0);
    uint8_t* spp = (uint8_t*)r + 0x17 * 4;   /* ST_SP (seq.h), big-endian */
    int32_t sp = (int32_t)be32(gmem_guest(spp));
    if (gunimpl_any_hits == hits0 || sp == sp0) return;
    spp[0] = (uint8_t)((uint32_t)sp0 >> 24), spp[1] = (uint8_t)((uint32_t)sp0 >> 16);
    spp[2] = (uint8_t)((uint32_t)sp0 >> 8), spp[3] = (uint8_t)sp0;
    for (int i = 0; i < nseen; i++)
        if (seen[i] == key) return;
    if (nseen < 64) seen[nseen++] = key;
    fprintf(stderr, "SEQ-UNIMPL: manejador %08X de seq %08X cortado con la pila descuadrada (%d B); SP restaurado\n",
            key, gmem_guest(seq), (int)(sp0 - sp));
}
