import Foundation
import CLibJos

public enum Jos {
    public static let version = "0.1.0"
    public static func sealAtom(name: String, objective: String) -> (json: String, artID: String)? {
        let n = Array(name.utf8)
        let o = Array(objective.utf8)
        return n.withUnsafeBufferPointer { nb in
            o.withUnsafeBufferPointer { ob in
                var required = 0
                var art = [CChar](repeating: 0, count: 69)
                let query = jos_seal_atom_utf8(nb.baseAddress, nb.count, ob.baseAddress, ob.count,
                                              nil, 0, &required, &art)
                guard query == JOS_E_BUFFER_TOO_SMALL, required > 0 else { return nil }
                var json = [CChar](repeating: 0, count: required)
                let rc = json.withUnsafeMutableBufferPointer { buffer in
                    jos_seal_atom_utf8(nb.baseAddress, nb.count, ob.baseAddress, ob.count,
                                      buffer.baseAddress, buffer.count, &required, &art)
                }
                guard rc == JOS_OK,
                      let text = json.withUnsafeBufferPointer({ String(validatingUTF8: $0.baseAddress!) }),
                      let id = art.withUnsafeBufferPointer({ String(validatingUTF8: $0.baseAddress!) })
                else { return nil }
                return (text, id)
            }
        }
    }
}
