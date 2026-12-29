# Recorded evidence — Add SHA-256 test that exercises the high 32 bits of the message length

Question: Should the SHA-256 test harness generate a message of at least 512 MiB in-process so the high half of the 64-bit length field is covered?

## FND-318015 — No runtime test vector reaches a message long enough to exercise the high half of the length field

- Severity: **informational** · Reviews: 2
- Full record: [FND-318015](https://shrincs.review/findings/FND-318015/)

src/sha256.c writes the 64-bit message length as two 32-bit halves. The high half is zero for every message below 536,870,912 bytes and the longest vector the suite reads is 6,400 bytes, so a one-line change to that store passes all fifteen runtime tests.

### What is happening

Shifted right by 29, the byte length is zero for every message below 536,870,912 bytes. The longest message any vector supplies is 6,400 bytes; the longest any call inside the library supplies is 598. Rebuilding with that shift changed from 29 to 30, nothing else, passes all fifteen runtime tests.

### Why it matters

Not for the source, which the proof covers over the whole documented range, and not for the library's own callers, whose preimages are a few hundred bytes. It matters for the one thing the suite is declared to do: guard the compiled binary. At and above 536,870,912 bytes nothing exercises that store in a compiler's output.
