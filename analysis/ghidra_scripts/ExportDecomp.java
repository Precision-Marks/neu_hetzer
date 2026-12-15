// Export decompiled C for all functions, plus memory map and defined strings.
// Usage (headless): -postScript ExportDecomp.java <outdir>
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.data.*;
import java.io.*;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir = new File(args.length > 0 ? args[0] : "out");
        outDir.mkdirs();

        // Memory map
        try (PrintWriter pw = new PrintWriter(new File(outDir, "memmap.txt"))) {
            for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
                pw.printf("%s %s-%s size=0x%x%n", b.getName(), b.getStart(), b.getEnd(), b.getSize());
            }
        }

        // Defined strings
        try (PrintWriter pw = new PrintWriter(new File(outDir, "strings.txt"))) {
            for (Data d : currentProgram.getListing().getDefinedData(true)) {
                if (d.hasStringValue()) {
                    pw.printf("%s %s%n", d.getAddress(), d.getDefaultValueRepresentation());
                }
            }
        }

        // Decompile all functions
        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        try (PrintWriter all = new PrintWriter(new File(outDir, "decomp_all.c"));
             PrintWriter game = new PrintWriter(new File(outDir, "game.c"));
             PrintWriter idx = new PrintWriter(new File(outDir, "functions.txt"))) {
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                long size = f.getBody().getNumAddresses();
                int calls = f.getCalledFunctions(monitor).size();
                int callers = f.getCallingFunctions(monitor).size();
                idx.printf("%s %s size=%d calls=%d callers=%d%n", f.getEntryPoint(), f.getName(), size, calls, callers);
                DecompileResults r = ifc.decompileFunction(f, 60, monitor);
                all.printf("%n// ===== %s @ %s (size=%d) =====%n", f.getName(), f.getEntryPoint(), size);
                String body = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC()
                        : "// decompile failed: " + (r == null ? "null" : r.getErrorMessage());
                all.println(body);
                // Game code lives in 1000:01a5-1000:4c93 (BGI driver and Turbo C RTL follow).
                long off = f.getEntryPoint().getOffset() & 0xffff;
                if (off >= 0x1a5 && off < 0x4c94) {
                    game.printf("%n// ===== %s @ %s (size=%d) =====%n", f.getName(), f.getEntryPoint(), size);
                    game.println(body);
                }
            }
        }
        ifc.dispose();
    }
}
