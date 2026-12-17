// RKO (26/09/26 10:20) — Importa build/<VER>/ghidra_symbols.txt (tools/symbols2dolmap.py) en el programa abierto:
// "nombre 0xDIRECCIÓN f|l|o tamaño" → f crea/renombra función, l/o crea etiqueta. Idempotente.
// Uso en Ghidra: Script Manager → Script Directories → añadir <repo>/tools/ghidra → ejecutar ImportScon4Symbols.
//@category scon4-decomp
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;

import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;

public class ImportScon4Symbols extends GhidraScript {
    @Override
    public void run() throws Exception {
        File f = askFile("ghidra_symbols.txt de scon4-decomp", "Importar");
        int funcs = 0, labels = 0, failed = 0;
        try (BufferedReader r = new BufferedReader(new FileReader(f))) {
            String line;
            while ((line = r.readLine()) != null && !monitor.isCancelled()) {
                String[] p = line.trim().split("\\s+");
                if (p.length < 3) {
                    continue;
                }
                Address a = toAddr(Long.decode(p[1]));
                if (currentProgram.getMemory().getBlock(a) == null) {
                    failed++;
                    continue;
                }
                try {
                    if (p[2].equals("f")) {
                        Function fn = getFunctionAt(a);
                        if (fn == null) {
                            new CreateFunctionCmd(a).applyTo(currentProgram, monitor);
                            fn = getFunctionAt(a);
                        }
                        if (fn != null) {
                            fn.setName(p[0], SourceType.IMPORTED);
                            funcs++;
                        } else {
                            createLabel(a, p[0], true, SourceType.IMPORTED);
                            failed++;
                        }
                    } else {
                        Symbol s = getSymbolAt(a);
                        if (s == null || !s.getName().equals(p[0])) {
                            createLabel(a, p[0], false, SourceType.IMPORTED);
                        }
                        labels++;
                    }
                } catch (Exception e) {
                    failed++;
                    printerr("0x" + p[1] + " " + p[0] + ": " + e.getMessage());
                }
            }
        }
        println(String.format("scon4-decomp: %d funciones, %d etiquetas, %d fallos", funcs, labels, failed));
    }
}
