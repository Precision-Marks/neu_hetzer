// Apply names from a text file before decompiling.
// File format (one per line, '#' comments):
//   f <hexoff> <name> [signature-comment...]   function at 1000:<hexoff>
//   g <hexoff> <name> [type]                    global at 1db6:<hexoff>  (type: b,w,dw,or array e.g. w[16])
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import java.io.*;
import java.nio.file.*;

public class ApplyNames extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        SymbolTable st = currentProgram.getSymbolTable();
        int nf = 0, ng = 0;
        for (String line : Files.readAllLines(Paths.get(args[0]))) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            String[] t = line.split("\\s+", 4);
            if (t.length < 3) continue;
            long off = Long.parseLong(t[1], 16);
            if (t[0].equals("f")) {
                Address a = toAddr(String.format("1000:%04x", off));
                Function f = getFunctionAt(a);
                if (f == null) f = createFunction(a, t[2]);
                if (f != null) {
                    f.setName(t[2], SourceType.USER_DEFINED);
                    if (t.length > 3) f.setComment(t[3]);
                    nf++;
                }
            } else if (t[0].equals("g")) {
                Address a = toAddr(String.format("1db6:%04x", off));
                st.createLabel(a, t[2], SourceType.USER_DEFINED).setPrimary();
                if (t.length > 3) {
                    DataType dt = parseType(t[3]);
                    if (dt != null) {
                        try {
                            clearListing(a, a.add(dt.getLength() - 1));
                            createData(a, dt);
                        } catch (Exception e) { println("type fail " + line + ": " + e); }
                    }
                }
                ng++;
            }
        }
        println("applied functions=" + nf + " globals=" + ng);
    }

    private DataType parseType(String s) {
        int n = 1;
        String base = s;
        int b = s.indexOf('[');
        if (b >= 0) { base = s.substring(0, b); n = Integer.parseInt(s.substring(b + 1, s.indexOf(']'))); }
        DataType dt;
        switch (base) {
            case "b": dt = SignedByteDataType.dataType; break;
            case "ub": dt = ByteDataType.dataType; break;
            case "w": dt = ShortDataType.dataType; break;
            case "uw": dt = WordDataType.dataType; break;
            case "dw": dt = LongDataType.dataType; break;
            default: return null;
        }
        return n > 1 ? new ArrayDataType(dt, n, dt.getLength()) : dt;
    }
}
