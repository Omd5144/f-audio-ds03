// FixFunctions.java — DS03 stock firmware.
// Creates functions at the real Cortex-M vector-table handler addresses
// (auto-analysis missed them: they are reached only via the vector table,
// and several start without a push prologue) and at main 0xfc80.
// Also reports any functions the analyzer created inside the boot prefix (< 0x2000).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;

public class FixFunctions extends GhidraScript {

	private void ensureFunction(long addr, String name) throws Exception {
		FunctionManager fm = currentProgram.getFunctionManager();
		Address a = toAddr(addr);
		Function existing = fm.getFunctionAt(a);
		Function containing = fm.getFunctionContaining(a);
		if (existing != null) {
			println(String.format("0x%08x (%s): already a function %s size=%d", addr, name,
				existing.getName(), existing.getBody().getNumAddresses()));
			return;
		}
		if (containing != null) {
			println(String.format(
				"0x%08x (%s): NO function at entry, but INSIDE existing function %s (entry 0x%08x size=%d) — NOT creating a second one",
				addr, name, containing.getName(), containing.getEntryPoint().getOffset(),
				containing.getBody().getNumAddresses()));
			return;
		}
		disassemble(a);
		Function f = createFunction(a, name);
		if (f == null) {
			println(String.format("0x%08x (%s): createFunction FAILED", addr, name));
		}
		else {
			println(String.format("0x%08x (%s): CREATED function %s size=%d", addr, name,
				f.getName(), f.getBody().getNumAddresses()));
		}
	}

	@Override
	public void run() throws Exception {
		println("== FixFunctions ==");
		// Vector-table handlers (even addresses; vector entries carry the Thumb bit)
		ensureFunction(0x2414, "Reset_Handler");
		ensureFunction(0x243c, "DebugMon_Handler");
		ensureFunction(0x8b70, "NMI_Handler");
		ensureFunction(0x6648, "HardFault_Handler");
		ensureFunction(0x8b58, "MemManage_Handler");
		ensureFunction(0x2960, "BusFault_Handler");
		ensureFunction(0x9e00, "UsageFault_Handler");
		ensureFunction(0x184d0, "SVCall_Handler");
		ensureFunction(0x184e8, "PendSV_Handler");
		ensureFunction(0x18570, "SysTick_Handler");
		// Main / event loop
		ensureFunction(0xfc80, "main");

		// Boot-prefix check: any functions below 0x2000?
		FunctionManager fm = currentProgram.getFunctionManager();
		int below = 0;
		FunctionIterator it = fm.getFunctions(true);
		while (it.hasNext()) {
			Function f = it.next();
			if (f.getEntryPoint().getOffset() < 0x2000) {
				below++;
				if (below <= 10) {
					println("BELOW-0x2000 function: 0x" + String.format("%08x",
						f.getEntryPoint().getOffset()) + " " + f.getName() + " size="
							+ f.getBody().getNumAddresses());
				}
			}
		}
		println("functions with entry < 0x2000: " + below);
		println("total functions now: " + fm.getFunctionCount());
		println("== FixFunctions DONE ==");
	}
}
