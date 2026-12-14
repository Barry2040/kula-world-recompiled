// Counts functions: auto-named (FUN_) vs. named (PsyQ signatures etc.), writes list to functions.tsv
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;

public class FuncStats extends GhidraScript {
    @Override
    public void run() throws Exception {
        int total = 0, named = 0;
        long namedBytes = 0, allBytes = 0;
        File out = new File(getScriptArgs()[0]);
        try (PrintWriter w = new PrintWriter(out)) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                long size = f.getBody().getNumAddresses();
                total++; allBytes += size;
                boolean isNamed = !f.getName().startsWith("FUN_");
                if (isNamed) { named++; namedBytes += size; }
                w.printf("%s\t%d\t%s%n", f.getEntryPoint(), size, f.getName());
            }
        }
        println(String.format("FUNCS total=%d named=%d (%d of %d bytes)", total, named, namedBytes, allBytes));
    }
}
