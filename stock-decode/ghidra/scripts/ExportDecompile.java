// ExportDecompile.java — DS03 stock firmware.
// Decompiles EVERY function in the program to one .c file per function,
// and writes a function list (address, name, size, signature).
// Usage (headless postScript): ExportDecompile.java <decompile_out_dir> <function_list_path>
// Requires the Decompiler to be available (bundled with Ghidra 12.2).
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.Iterator;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;
import ghidra.util.task.ConsoleTaskMonitor;

public class ExportDecompile extends GhidraScript {

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		String outDirPath = args.length > 0 ? args[0]
				: "/home/hatch/workspace/ds03-stock-decode/ghidra/decompile";
		String listPath = args.length > 1 ? args[1]
				: "/home/hatch/workspace/ds03-stock-decode/ghidra/functions_ghidra.txt";

		File outDir = new File(outDirPath);
		outDir.mkdirs();

		FunctionManager fm = currentProgram.getFunctionManager();
		int total = fm.getFunctionCount();
		println("ExportDecompile: " + total + " functions in program " + currentProgram.getName());
		println("ExportDecompile: language=" + currentProgram.getLanguageID() + " compiler="
				+ currentProgram.getCompilerSpec().getCompilerSpecID());

		DecompInterface decomp = new DecompInterface();
		decomp.openProgram(currentProgram);

		PrintWriter list = new PrintWriter(new FileWriter(listPath));
		list.println("# Ghidra function list — DS03 stock V9.76E (DS03_FIRMWARE.BIN, base 0x0)");
		list.println("# language=" + currentProgram.getLanguageID() + " compiler="
				+ currentProgram.getCompilerSpec().getCompilerSpecID());
		list.println("# columns: entry_address  name  size_bytes  signature");
		list.println("# total_functions=" + total);

		int ok = 0, failed = 0, timedOut = 0;
		PrintWriter failures = new PrintWriter(
			new FileWriter(new File(outDir, "_DECOMPILE_FAILURES.txt")));
		failures.println("# functions that failed to decompile (address name reason)");

		FunctionIterator it = fm.getFunctions(true);
		while (it.hasNext()) {
			Function f = it.next();
			String addrStr = f.getEntryPoint().toString(); // e.g. 0000b040
			long addrVal = f.getEntryPoint().getOffset();
			String name = f.getName();
			long size = f.getBody().getNumAddresses();
			String sig = "";
			try {
				sig = f.getSignature().toString();
			}
			catch (Exception e) {
				sig = "<signature-error: " + e.getMessage() + ">";
			}
			list.println(String.format("0x%08x  %s  %d  %s", addrVal, name, size, sig));

			String fileName = String.format("fun_%08x.c", addrVal);
			File outFile = new File(outDir, fileName);
			DecompileResults res = decomp.decompileFunction(f, 60, ConsoleTaskMonitor.DUMMY);
			if (res == null || res.getDecompiledFunction() == null
					|| res.getDecompiledFunction().getC() == null) {
				failed++;
				String reason = (res == null) ? "null results"
						: (res.getErrorMessage() != null ? res.getErrorMessage() : "no C output");
				if (res != null && res.decompileCompleted() == false) {
					timedOut++;
				}
				failures.println(String.format("0x%08x  %s  %s", addrVal, name, reason));
				PrintWriter pw = new PrintWriter(new FileWriter(outFile));
				pw.println("/* DECOMPILE FAILED for " + name + " at 0x" + String.format("%08x", addrVal)
						+ " : " + reason + " */");
				pw.close();
				continue;
			}
			String cCode = res.getDecompiledFunction().getC();
			PrintWriter pw = new PrintWriter(new FileWriter(outFile));
			pw.println("/* Ghidra decompile — DS03 stock V9.76E, base 0x0");
			pw.println(" * Function: " + name + "  entry: 0x" + String.format("%08x", addrVal));
			pw.println(" * Size: " + size + " bytes   Signature: " + sig);
			pw.println(" */");
			pw.println(cCode);
			pw.close();
			ok++;
		}
		list.close();
		failures.close();
		decomp.dispose();

		println("ExportDecompile: DONE total=" + total + " ok=" + ok + " failed=" + failed
				+ " timeouts=" + timedOut);
		println("ExportDecompile: decompile dir=" + outDirPath);
		println("ExportDecompile: function list=" + listPath);
	}
}
