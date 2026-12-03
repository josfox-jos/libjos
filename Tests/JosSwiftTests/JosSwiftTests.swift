import XCTest
import Foundation
@testable import JosSwift
final class JosSwiftTests: XCTestCase {
    func testGolden() throws {
        let result = try XCTUnwrap(Jos.sealAtom(name:"polyglot-hello",objective:"Verify cross-language parity"))
        XCTAssertEqual(result.artID,"art_45ac00c1e435f7374bb364a0aca4eb34bb19ea164b40769b4991e745dbb4bca9")
    }
    func testUnicodeAndNul() throws {
        let objective = "a\0🦊\"\\\n"
        let result = try XCTUnwrap(Jos.sealAtom(name:"FOXTANA",objective:objective))
        let doc = try XCTUnwrap(JSONSerialization.jsonObject(with:Data(result.json.utf8)) as? [String:Any])
        let actual = try XCTUnwrap((doc["intention"] as? [String:Any])?["objective"] as? String)
        XCTAssertEqual(Array(actual.utf8),Array(objective.utf8))
    }
    func testLargeValidAndInvalid() throws {
        XCTAssertNotNil(Jos.sealAtom(name:"max",objective:String(repeating:"\u{1}",count:1000)))
        XCTAssertNil(Jos.sealAtom(name:"",objective:"x"))
        XCTAssertNil(Jos.sealAtom(name:"x",objective:String(repeating:"a",count:1001)))
    }
}
