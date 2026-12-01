// VerifyImport.java — DS03 stock firmware import verification.
// Prints: language, memory blocks, vector-table words at 0x2000,
// disassembly of the first instructions at known function entries,
// whether Ghidra created functions there, and the TMode context value.
// Usage: VerifyImport.java (no args; writes to stdout / script log).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressFactory;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.lang.Register;
import ghidra.program.model.lang.RegisterValue;

public class VerifyImport extends GhidraScript {

	private void dumpInstrs(long addr, int n) {
		Listing listing = currentProgram.getListing();
		Address a = toAddr(addr);
		println(String.format("--- instructions at 0x%08x ---", addr));
		for (int i = 0; i < n; i++) {
			Instruction ins = listing.getInstructionAt(a);
			if (ins == null) {
				println("  " + a + ": <no instruction — undefined/data>");
				break;
			}
			println("  " + ins.toString());
			Instruction next = ins.getNext();
			if (next == null) {
				break;
			}
			a = next.getAddress();
		}
	}

	private void checkFunction(long addr) {
		FunctionManager fm = currentProgram.getFunctionManager();
		Address a = toAddr(addr);
		Function f = fm.getFunctionAt(a);
		// also try the Thumb (odd) entry the vector table points at
		Function fThumb = fm.getFunctionAt(toAddr(addr | 1));
		println(String.format("func 0x%08x: even=%s thumb=%s", addr,
			(f == null ? "NONE" : f.getName() + " size=" + f.getBody().getNumAddresses()),
			(fThumb == null ? "NONE"
					: fThumb.getName() + " size=" + fThumb.getBody().getNumAddresses())));
		Register tmode = currentProgram.getProgramContext().getRegister("TMode");
		if (tmode != null) {
			try {
				RegisterValue rv = currentProgram.getProgramContext().getRegisterValue(tmode, a);
				println("  TMode at 0x" + String.format("%08x", addr) + " = "
						+ (rv == null ? "UNSET" : rv.toString()));
			}
			catch (Exception e) {
				println("  TMode read error: " + e.getMessage());
			}
		}
		else {
			println("  TMode register not present in this language");
		}
	}

	@Override
	public void run() throws Exception {
		println("== VerifyImport ==");
		println("program: " + currentProgram.getName());
		println("language: " + currentProgram.getLanguageID());
		println("compiler: " + currentProgram.getCompilerSpec().getCompilerSpecID());
		println("min address: " + currentProgram.getMinAddress() + " max: "
				+ currentProgram.getMaxAddress());

		Memory mem = currentProgram.getMemory();
		for (MemoryBlock b : mem.getBlocks()) {
			println("block: " + b.getName() + " start=" + b.getStart() + " end=" + b.getEnd()
					+ " size=" + b.getSize() + " r=" + b.isRead() + " w=" + b.isWrite() + " x="
					+ b.isExecute() + " init=" + b.isInitialized());
		}

		// Vector table at file offset 0x2000 (16 words)
		println("--- vector table at 0x2000 ---");
		String[] names = { "SP", "Reset", "NMI", "HardFault", "MemManage", "BusFault",
			"UsageFault", "Rsvd7", "Rsvd8", "Rsvd9", "Rsvd10", "SVCall", "Debug", "Rsvd13",
			"PendSV", "SysTick" };
		AddressFactory af = currentProgram.getAddressFactory();
		for (int i = 0; i < 16; i++) {
			Address a = af.getDefaultAddressSpace().getAddress(0x2000 + i * 4);
			int word = mem.getInt(a);
			println(String.format("  [%2d] %-10s 0x%08x", i, names[i], word));
		}

		long[] addrs = { 0x2415, 0xb040, 0xfc80, 0xd258, 0xc520, 0xaaa0, 0xaba0, 0xd6c0,
			0x1b7d6, 0x16d54, 0x1b940, 0x19a0c, 0xd238, 0xf6f8, 0xbf80, 0xc4d8, 0xaa10 };
		for (long a : addrs) {
			checkFunction(a);
			dumpInstrs(a & ~1L, 4);
		}

		FunctionManager fm = currentProgram.getFunctionManager();
		println("total functions: " + fm.getFunctionCount());
		println("== VerifyImport DONE ==");
	}
}
