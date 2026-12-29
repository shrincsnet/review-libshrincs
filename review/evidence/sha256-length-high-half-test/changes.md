# Changes and sources — Add SHA-256 test that exercises the high 32 bits of the message length

src/sha256.c writes the 64-bit message length as two 32-bit halves. Every current test message is under 536,870,912 bytes, so the high half is always zero and a faulty change to that store would still pass all fifteen runtime tests. A harness-generated long message closes the gap without adding an oversized vector file.

| File | Reason | Findings |
| --- | --- | --- |
| `test/sha256/sha256.c` | Adds a test that hashes 2^29 + 3 zero bytes and compares against a small independent reference SHA-256, so the high half of the length field is exercised. | [FND-318015](https://shrincs.review/findings/FND-318015/) |