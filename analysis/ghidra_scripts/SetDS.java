// Pre-analysis script: tell Ghidra that DS = DGROUP (0x1db6) across the whole code segment.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.mem.*;
import java.math.BigInteger;

public class SetDS extends GhidraScript {
    @Override
    public void run() throws Exception {
        Register ds = currentProgram.getRegister("DS");
        MemoryBlock code = currentProgram.getMemory().getBlock("CODE_0");
        currentProgram.getProgramContext().setValue(ds, code.getStart(), code.getEnd(),
                BigInteger.valueOf(0x1db6));
        println("DS set for " + code.getStart() + "-" + code.getEnd());
    }
}
