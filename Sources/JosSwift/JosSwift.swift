import Foundation
import CLibJos

public enum Jos {
    public static let version = "0.1.0"
    public static func sealAtom(name: String, objective: String) -> (json: String, artID: String)? {
        var jsonBuf = [CChar](repeating: 0, count: 4096)
        var artBuf = [CChar](repeating: 0, count: 69)
        let rc = name.withCString { nPtr in
            objective.withCString { oPtr in
                jos_seal_atom_buf(nPtr, oPtr, &jsonBuf, jsonBuf.count, &artBuf)
            }
        }
        guard rc > 0 else { return nil }
        return (String(cString: jsonBuf), String(cString: artBuf))
    }
}
