// Adds files/vmtext.bin to a program imported from main.dol, at 0x7F004000.
// The game maps this file there at startup with Nintendo's VM library.
// Run as a pre-script during import:
//   analyzeHeadless DIR NAME -import orig/GNOE78/sys/main.dol \
//     -loader GameCubeLoader -loader-autoloadMaps false \
//     -scriptPath tools/ghidra -preScript AddVmtext.java orig/GNOE78/files/vmtext.bin
//@category NicktoonsUnite
import ghidra.app.script.GhidraScript;
import java.io.File;
import java.io.FileInputStream;

public class AddVmtext extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		File file = args.length > 0 ? new File(args[0]) : askFile("vmtext.bin", "Load");
		if (currentProgram.getMemory().getBlock("vmtext") != null) {
			println("vmtext block already present");
			return;
		}
		try (FileInputStream in = new FileInputStream(file)) {
			var block = currentProgram.getMemory().createInitializedBlock("vmtext",
				toAddr(0x7F004000L), in, file.length(), monitor, false);
			block.setRead(true);
			block.setWrite(false);
			block.setExecute(true);
		}
		println("added vmtext.bin at 0x7F004000 (" + file.length() + " bytes)");
	}
}
