// InspectPrefix.java — DS03 stock firmware.
// Prints disassembly at each sub-0x2000 function entry (suspected spurious
// functions inside the 0x0000-0x1FFF boot prefix) and the dwords at 0x400
// (expected i.MX RT IVT location) so the operator can judge code vs data.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;

public class InspectPrefix extends GhidraScript {

	@Override
	public void run() throws Exception {
		println("== InspectPrefix ==");
		Memory mem = currentProgram.getMemory();
		println("--- dwords at 0x400 (candidate IVT) ---");
		for (int i = 0; i < 8; i++) {
			Address a = toAddr(0x400 + i * 4);
			println(String.format("  0x%04x: 0x%08x", 0x400 + i * 4, mem.getInt(a)));
		}
		println("--- dwords at 0x000 (FCB head) ---");
		for (int i = 0; i < 4; i++) {
			Address a = toAddr(i * 4);
			println(String.format("  0x%04x: 0x%08x", i * 4, mem.getInt(a)));
		}
		Listing listing = currentProgram.getListing();
		FunctionManager fm = currentProgram.getFunctionManager();
		FunctionIterator it = fm.getFunctions(true);
		int n = 0;
		while (it.hasNext()) {
			Function f = it.next();
			if (f.getEntryPoint().getOffset() >= 0x2000) {
				continue;
			}
			n++;
			println(String.format("--- FUN at 0x%08x size=%d ---", f.getEntryPoint().getOffset(),
				f.getBody().getNumAddresses()));
			Address a = f.getEntryPoint();
			for (int i = 0; i < 6; i++) {
				Instruction ins = listing.getInstructionAt(a);
				if (ins == null) {
					println("  " + a + ": <no instruction>");
					break;
				}
				println("  " + ins.toString());
				Instruction nx = ins.getNext();
				if (nx == null) {
					break;
				}
				a = nx.getAddress();
			}
		}
		println("sub-0x2000 functions inspected: " + n);
		println("== InspectPrefix DONE ==");
	}
}
