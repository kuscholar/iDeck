# Native Steam · Rust packages

DroidDeck's `unlock` 0.1.0 uses [GPL-3.0-only](DroidDeck-LICENSE.txt).
This index covers the 134 registry packages in its locked
`aarch64-apple-ios` dependency tree, including build dependencies and
procedural macros. A dependency can contribute to the build without
appearing in the final executable. Each archive's SHA-256 matched the
corresponding entry in the [upstream lockfile](https://github.com/Droid-Deck/DroidDeck-iOS/blob/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb/unlock/Cargo.lock).

Names come from the package manifests. A dagger (†) identifies credits
taken from copyright notices or, where no author is named, the project's
contributors. The license column preserves Cargo's declarations including
alternatives. File-specific notices also apply.

## Finding the texts

For example, `1/R001` means entry R001 in part 1. The five files collect
257 license, copying and copyright files, grouping 117 distinct texts by
the SHA-256 of each original. Each heading lists the package paths that
supplied the text. Line endings and trailing whitespace are normalized.

[Part 1](Rust-Licenses-1.txt) · [Part 2](Rust-Licenses-2.txt) ·
[Part 3](Rust-Licenses-3.txt) · [Part 4](Rust-Licenses-4.txt) ·
[Part 5](Rust-Licenses-5.txt) · [Additional credits and texts](Rust-Supplements.txt)

Three packages declared licenses without including standalone texts.

- **idevice 0.1.68**. The [MIT text](idevice-MIT.txt) matches the
  [license at the crate's source revision](https://github.com/jkcoxson/idevice/blob/d32c8189c51c2789496b0768039419c3705498c3/LICENSE.txt).
- **ns-keyed-archive 0.1.5**. The [published source](https://github.com/jkcoxson/ns_keyed_archive/blob/f8cec65e865cb48301d33b2244bec45a2f3d2bc2/Cargo.toml)
  declares MIT or Apache-2.0. The same project's later
  [MIT file](https://github.com/jkcoxson/ns_keyed_archive/blob/1814f8c12537f5c89e96b579e855c1ee86fbf22b/LICENSE-MIT)
  appears in the supplement. Its [Apache file](https://github.com/jkcoxson/ns_keyed_archive/blob/1814f8c12537f5c89e96b579e855c1ee86fbf22b/LICENSE-APACHE)
  matches [Apache-2.0.txt](Apache-2.0.txt).
- **plist-macro 0.1.6**. Jackson Coxson's
  [manifest](https://github.com/jkcoxson/plist_macro/blob/d1d48559ddc8e9bd263f36180bbe1d4f2a3d55e5/Cargo.toml)
  and [README](https://github.com/jkcoxson/plist_macro/blob/d1d48559ddc8e9bd263f36180bbe1d4f2a3d55e5/README.md)
  specify MIT. That revision contains no standalone license or separate
  copyright statement. The supplement provides the MIT grant and disclaimer
  from the [SPDX reference text](https://github.com/spdx/license-list-data/blob/v3.26.0/text/MIT.txt).
  No copyright year or holder has been inferred.

## Package index

| Crate and version | Authors or credits | Declared license | Texts |
|---|---|---|---|
| [aead 0.5.2](https://crates.io/crates/aead/0.5.2) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R001, 1/R002 |
| [aes 0.8.4](https://crates.io/crates/aes/0.8.4) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R004 |
| [async-stream 0.3.6](https://crates.io/crates/async-stream/0.3.6) | Carl Lerche | MIT | 1/R005 |
| [async-stream-impl 0.3.6](https://crates.io/crates/async-stream-impl/0.3.6) | Carl Lerche | MIT | 1/R005 |
| [autocfg 1.5.2](https://crates.io/crates/autocfg/1.5.2) | Josh Stone | Apache-2.0 OR MIT | 1/R006, 1/R007 |
| [base64 0.21.7](https://crates.io/crates/base64/0.21.7) | Alice Maz, Marshall Pierce | MIT OR Apache-2.0 | 1/R006, 1/R008 |
| [base64 0.22.1](https://crates.io/crates/base64/0.22.1) | Marshall Pierce | MIT OR Apache-2.0 | 1/R006, 1/R008 |
| [base64 0.23.1](https://crates.io/crates/base64/0.23.1) | Marshall Pierce | MIT OR Apache-2.0 | 1/R006, 1/R009 |
| [base64ct 1.8.3](https://crates.io/crates/base64ct/1.8.3) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R010 |
| [block-buffer 0.10.4](https://crates.io/crates/block-buffer/0.10.4) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R011 |
| [block-padding 0.3.3](https://crates.io/crates/block-padding/0.3.3) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R011 |
| [bytes 1.12.2](https://crates.io/crates/bytes/1.12.2) | Carl Lerche, Sean McArthur | MIT | 1/R012 |
| [cbc 0.1.2](https://crates.io/crates/cbc/0.1.2) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R013 |
| [cc 1.15.0](https://crates.io/crates/cc/1.15.0) | † Alex Crichton | MIT OR Apache-2.0 | 1/R006, 1/R014 |
| [cfg-if 1.0.5](https://crates.io/crates/cfg-if/1.0.5) | Alex Crichton | MIT OR Apache-2.0 | 1/R006, 1/R014 |
| [chacha20 0.10.2](https://crates.io/crates/chacha20/0.10.2) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R015 |
| [chacha20 0.9.1](https://crates.io/crates/chacha20/0.9.1) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R016 |
| [chacha20poly1305 0.10.1](https://crates.io/crates/chacha20poly1305/0.10.1) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R017 |
| [cipher 0.4.4](https://crates.io/crates/cipher/0.4.4) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R018 |
| [const-oid 0.9.6](https://crates.io/crates/const-oid/0.9.6) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R019 |
| [cpufeatures 0.2.17](https://crates.io/crates/cpufeatures/0.2.17) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R020 |
| [crypto-common 0.1.7](https://crates.io/crates/crypto-common/0.1.7) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R021 |
| [curve25519-dalek 4.1.3](https://crates.io/crates/curve25519-dalek/4.1.3) | Isis Lovecruft, Henry de Valence | BSD-3-Clause | 1/R022 |
| [der 0.7.10](https://crates.io/crates/der/0.7.10) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R023 |
| [deranged 0.5.9](https://crates.io/crates/deranged/0.5.9) | Jacob Pratt | MIT OR Apache-2.0 | 1/R024, 1/R025 |
| [digest 0.10.7](https://crates.io/crates/digest/0.10.7) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R026 |
| [ed25519 2.2.3](https://crates.io/crates/ed25519/2.2.3) | RustCrypto Developers | Apache-2.0 OR MIT | 2/R027, 2/R028 |
| [ed25519-dalek 2.2.0](https://crates.io/crates/ed25519-dalek/2.2.0) | isis lovecruft, Tony Arcieri, Michael Rosenberg | BSD-3-Clause | 2/R029 |
| [equivalent 1.0.3](https://crates.io/crates/equivalent/1.0.3) | † indexmap-rs contributors | Apache-2.0 OR MIT | 1/R006, 2/R030 |
| [find-msvc-tools 0.1.18](https://crates.io/crates/find-msvc-tools/0.1.18) | † Alex Crichton | MIT OR Apache-2.0 | 1/R006, 1/R014 |
| [futures 0.3.34](https://crates.io/crates/futures/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-channel 0.3.34](https://crates.io/crates/futures-channel/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-core 0.3.34](https://crates.io/crates/futures-core/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-executor 0.3.34](https://crates.io/crates/futures-executor/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-io 0.3.34](https://crates.io/crates/futures-io/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-macro 0.3.34](https://crates.io/crates/futures-macro/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-sink 0.3.34](https://crates.io/crates/futures-sink/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-task 0.3.34](https://crates.io/crates/futures-task/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [futures-util 0.3.34](https://crates.io/crates/futures-util/0.3.34) | † Alex Crichton, The Tokio Authors | MIT OR Apache-2.0 | 2/R031, 2/R032 |
| [generic-array 0.14.7](https://crates.io/crates/generic-array/0.14.7) | Bartłomiej Kamiński, Aaron Trent | MIT | 2/R033 |
| [getrandom 0.2.17](https://crates.io/crates/getrandom/0.2.17) | The Rand Project Developers | MIT OR Apache-2.0 | 2/R034, 2/R035 |
| [getrandom 0.3.4](https://crates.io/crates/getrandom/0.3.4) | The Rand Project Developers | MIT OR Apache-2.0 | 2/R034, 2/R036 |
| [getrandom 0.4.4](https://crates.io/crates/getrandom/0.4.4) | The Rand Project Developers | MIT OR Apache-2.0 | 2/R034, 2/R037 |
| [hashbrown 0.17.2](https://crates.io/crates/hashbrown/0.17.2) | † Amanieu d’Antras | MIT OR Apache-2.0 | 1/R006, 2/R038 |
| [hkdf 0.12.4](https://crates.io/crates/hkdf/0.12.4) | RustCrypto Developers | MIT OR Apache-2.0 | 2/R039, 2/R040 |
| [hmac 0.12.1](https://crates.io/crates/hmac/0.12.1) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R026 |
| [idevice 0.1.68](https://crates.io/crates/idevice/0.1.68) | Jackson Coxson | MIT | [MIT](idevice-MIT.txt) |
| [idevice-srp 0.6.0](https://crates.io/crates/idevice-srp/0.6.0) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 1/R026 |
| [indexmap 2.15.0](https://crates.io/crates/indexmap/2.15.0) | † indexmap-rs contributors | Apache-2.0 OR MIT | 1/R006, 2/R041 |
| [inout 0.1.4](https://crates.io/crates/inout/0.1.4) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 2/R042 |
| [itoa 1.0.19](https://crates.io/crates/itoa/1.0.19) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [jktcp 0.1.8](https://crates.io/crates/jktcp/0.1.8) | Jackson Coxson | MIT | 2/R045 |
| [lazy_static 1.5.1](https://crates.io/crates/lazy_static/1.5.1) | Marvin Löbel | MIT OR Apache-2.0 | 1/R006, 2/R044 |
| [libc 0.2.192](https://crates.io/crates/libc/0.2.192) | † The Rust Project Developers | MIT OR Apache-2.0 | 2/R043, 2/R046 |
| [libm 0.2.16](https://crates.io/crates/libm/0.2.16) | Alex Crichton, Amanieu d'Antras, Jorge Aparicio, Trevor Gross | MIT | 3/R047 |
| [md-5 0.10.6](https://crates.io/crates/md-5/0.10.6) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 3/R048 |
| [memchr 2.8.4](https://crates.io/crates/memchr/2.8.4) | Andrew Gallant, bluss | Unlicense OR MIT | 3/R049, 3/R050, 3/R051 |
| [mio 1.2.6](https://crates.io/crates/mio/1.2.6) | Carl Lerche, Thomas de Zeeuw, Tokio Contributors | MIT | 3/R052 |
| [ns-keyed-archive 0.1.5](https://crates.io/crates/ns-keyed-archive/0.1.5) | Jackson Coxson | MIT OR Apache-2.0 | [MIT](Rust-Supplements.txt), [Apache](Apache-2.0.txt) |
| [nskeyedarchiver_converter 0.1.3](https://crates.io/crates/nskeyedarchiver_converter/0.1.3) | Michael Wright | MIT OR Apache-2.0 | 3/R053, 3/R054 |
| [num-bigint 0.4.8](https://crates.io/crates/num-bigint/0.4.8) | The Rust Project Developers | MIT OR Apache-2.0 | 1/R006, 3/R055 |
| [num-bigint-dig 0.8.6](https://crates.io/crates/num-bigint-dig/0.8.6) | dignifiedquire, The Rust Project Developers | MIT/Apache-2.0 | 1/R006, 3/R055 |
| [num-conv 0.2.2](https://crates.io/crates/num-conv/0.2.2) | Jacob Pratt | MIT OR Apache-2.0 | 3/R056, 3/R057 |
| [num-integer 0.1.47](https://crates.io/crates/num-integer/0.1.47) | The Rust Project Developers | MIT OR Apache-2.0 | 1/R006, 3/R055 |
| [num-iter 0.1.46](https://crates.io/crates/num-iter/0.1.46) | The Rust Project Developers | MIT OR Apache-2.0 | 1/R006, 3/R055 |
| [num-traits 0.2.19](https://crates.io/crates/num-traits/0.2.19) | The Rust Project Developers | MIT OR Apache-2.0 | 1/R006, 3/R055 |
| [once_cell 1.21.4](https://crates.io/crates/once_cell/1.21.4) | Aleksey Kladov | MIT OR Apache-2.0 | 1/R006, 2/R044 |
| [opaque-debug 0.3.1](https://crates.io/crates/opaque-debug/0.3.1) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 3/R058 |
| [pem-rfc7468 0.7.0](https://crates.io/crates/pem-rfc7468/0.7.0) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 3/R059 |
| [pin-project-lite 0.2.19](https://crates.io/crates/pin-project-lite/0.2.19) | † pin-project-lite contributors | Apache-2.0 OR MIT | 3/R056, 2/R044 |
| [pkcs1 0.7.5](https://crates.io/crates/pkcs1/0.7.5) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 3/R060 |
| [pkcs8 0.10.2](https://crates.io/crates/pkcs8/0.10.2) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 1/R023 |
| [plist 1.11.0](https://crates.io/crates/plist/1.11.0) | Ed Barnard | MIT | 3/R061 |
| [plist-macro 0.1.6](https://crates.io/crates/plist-macro/0.1.6) | Jackson Coxson | MIT | [MIT reference](Rust-Supplements.txt) |
| [poly1305 0.8.0](https://crates.io/crates/poly1305/0.8.0) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 3/R062 |
| [powerfmt 0.2.1](https://crates.io/crates/powerfmt/0.2.1) | Jacob Pratt | MIT OR Apache-2.0 | 3/R063, 3/R064 |
| [ppv-lite86 0.2.21](https://crates.io/crates/ppv-lite86/0.2.21) | The CryptoCorrosion Contributors | MIT OR Apache-2.0 | 3/R065, 3/R066 |
| [proc-macro2 1.0.107](https://crates.io/crates/proc-macro2/1.0.107) | David Tolnay, Alex Crichton | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [quick-xml 0.42.0](https://crates.io/crates/quick-xml/0.42.0) | † Johann Tuffe | MIT | 3/R067 |
| [quote 1.0.47](https://crates.io/crates/quote/1.0.47) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [rand 0.10.5](https://crates.io/crates/rand/0.10.5) | The Rand Project Developers, The Rust Project Developers | MIT OR Apache-2.0 | 3/R068, 4/R069, 4/R070 |
| [rand 0.8.8](https://crates.io/crates/rand/0.8.8) | The Rand Project Developers, The Rust Project Developers | MIT OR Apache-2.0 | 4/R071, 4/R069, 4/R070 |
| [rand 0.9.5](https://crates.io/crates/rand/0.9.5) | The Rand Project Developers, The Rust Project Developers | MIT OR Apache-2.0 | 4/R071, 4/R069, 4/R070 |
| [rand_chacha 0.3.1](https://crates.io/crates/rand_chacha/0.3.1) | The Rand Project Developers, The Rust Project Developers, The CryptoCorrosion Contributors | MIT OR Apache-2.0 | 4/R071, 2/R034, 4/R070 |
| [rand_chacha 0.9.0](https://crates.io/crates/rand_chacha/0.9.0) | The Rand Project Developers, The Rust Project Developers, The CryptoCorrosion Contributors | MIT OR Apache-2.0 | 4/R071, 4/R069, 4/R070 |
| [rand_core 0.10.1](https://crates.io/crates/rand_core/0.10.1) | The Rand Project Developers | MIT OR Apache-2.0 | 4/R072, 4/R073, 4/R074 |
| [rand_core 0.6.4](https://crates.io/crates/rand_core/0.6.4) | The Rand Project Developers, The Rust Project Developers | MIT OR Apache-2.0 | 4/R071, 4/R073, 4/R070 |
| [rand_core 0.9.5](https://crates.io/crates/rand_core/0.9.5) | The Rand Project Developers, The Rust Project Developers | MIT OR Apache-2.0 | 4/R071, 4/R073, 4/R070 |
| [ring 0.17.14](https://crates.io/crates/ring/0.17.14) | † Brian Smith and contributors | Apache-2.0 AND ISC | 4/R075, 4/R076, 4/R077, 1/R006, 4/R078, 4/R079 |
| [rsa 0.9.10](https://crates.io/crates/rsa/0.9.10) | RustCrypto Developers, dignifiedquire | MIT OR Apache-2.0 | 4/R080, 4/R081 |
| [rustc_version 0.4.1](https://crates.io/crates/rustc_version/0.4.1) | † The Rust Project Developers | MIT OR Apache-2.0 | 1/R006, 4/R082 |
| [rustls 0.23.49](https://crates.io/crates/rustls/0.23.49) | † Joseph Birr-Pixton and contributors | Apache-2.0 OR ISC OR MIT | 1/R006, 4/R083, 4/R084 |
| [rustls-pki-types 1.16.0](https://crates.io/crates/rustls-pki-types/1.16.0) | † Dirkjan Ochtman | MIT OR Apache-2.0 | 4/R085, 4/R086 |
| [rustls-webpki 0.103.17](https://crates.io/crates/rustls-webpki/0.103.17) | † Brian Smith | ISC | 4/R087 |
| [semver 1.0.28](https://crates.io/crates/semver/1.0.28) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [serde 1.0.230](https://crates.io/crates/serde/1.0.230) | Erick Tryzelaar, David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [serde_core 1.0.230](https://crates.io/crates/serde_core/1.0.230) | Erick Tryzelaar, David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [serde_derive 1.0.230](https://crates.io/crates/serde_derive/1.0.230) | Erick Tryzelaar, David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [serde_json 1.0.157](https://crates.io/crates/serde_json/1.0.157) | † serde_json contributors | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [sha1 0.10.7](https://crates.io/crates/sha1/0.10.7) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 3/R048 |
| [sha2 0.10.9](https://crates.io/crates/sha2/0.10.9) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 3/R048 |
| [shlex 2.0.1](https://crates.io/crates/shlex/2.0.1) | comex, Fenhl, Adrian Taylor, Alex Touchet, Daniel Parks, Garrett Berg | MIT OR Apache-2.0 | 4/R088, 4/R089 |
| [signature 2.2.0](https://crates.io/crates/signature/2.2.0) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 2/R028 |
| [siphasher 1.0.5](https://crates.io/crates/siphasher/1.0.5) | Frank Denis | MIT OR Apache-2.0 | 4/R090, 5/R091, 5/R092 |
| [slab 0.4.12](https://crates.io/crates/slab/0.4.12) | Carl Lerche | MIT | 5/R093 |
| [smallvec 1.16.7](https://crates.io/crates/smallvec/1.16.7) | The Servo Project Developers | MIT OR Apache-2.0 | 1/R006, 5/R094 |
| [socket2 0.6.7](https://crates.io/crates/socket2/0.6.7) | Alex Crichton, Thomas de Zeeuw | MIT OR Apache-2.0 | 1/R006, 1/R014 |
| [spin 0.9.9](https://crates.io/crates/spin/0.9.9) | Mathijs van de Nes, John Ericson, Joshua Barretto | MIT | 5/R095 |
| [spki 0.7.3](https://crates.io/crates/spki/0.7.3) | RustCrypto Developers | Apache-2.0 OR MIT | 1/R003, 3/R060 |
| [subtle 2.6.1](https://crates.io/crates/subtle/2.6.1) | Isis Lovecruft, Henry de Valence | BSD-3-Clause | 5/R096 |
| [syn 2.0.119](https://crates.io/crates/syn/2.0.119) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [syn 3.0.10](https://crates.io/crates/syn/3.0.10) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [thiserror 2.0.24](https://crates.io/crates/thiserror/2.0.24) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [thiserror-impl 2.0.24](https://crates.io/crates/thiserror-impl/2.0.24) | David Tolnay | MIT OR Apache-2.0 | 2/R043, 2/R044 |
| [time 0.3.55](https://crates.io/crates/time/0.3.55) | Jacob Pratt, Time contributors | MIT OR Apache-2.0 | 3/R056, 5/R097 |
| [time-core 0.1.9](https://crates.io/crates/time-core/0.1.9) | Jacob Pratt, Time contributors | MIT OR Apache-2.0 | 3/R056, 5/R097 |
| [tokio 1.55.0](https://crates.io/crates/tokio/1.55.0) | Tokio Contributors | MIT | 5/R098 |
| [tokio-macros 2.7.2](https://crates.io/crates/tokio-macros/2.7.2) | Tokio Contributors | MIT | 5/R099 |
| [tokio-rustls 0.26.6](https://crates.io/crates/tokio-rustls/0.26.6) | † quininer kel | MIT OR Apache-2.0 | 5/R100, 5/R101 |
| [tracing 0.1.45](https://crates.io/crates/tracing/0.1.45) | Eliza Weisman, Tokio Contributors | MIT | 5/R102 |
| [tracing-attributes 0.1.32](https://crates.io/crates/tracing-attributes/0.1.32) | Tokio Contributors, Eliza Weisman, David Barsky | MIT | 5/R102 |
| [tracing-core 0.1.37](https://crates.io/crates/tracing-core/0.1.37) | Tokio Contributors | MIT | 5/R102, 5/R103 |
| [typenum 1.20.1](https://crates.io/crates/typenum/1.20.1) | † Paho Lurie-Gregg | MIT OR Apache-2.0 | 5/R104, 5/R105, 5/R106 |
| [unicode-ident 1.0.27](https://crates.io/crates/unicode-ident/1.0.27) | David Tolnay | (MIT OR Apache-2.0) AND Unicode-3.0 | 2/R043, 2/R044, 5/R107 |
| [universal-hash 0.5.1](https://crates.io/crates/universal-hash/0.5.1) | RustCrypto Developers | MIT OR Apache-2.0 | 1/R003, 5/R108 |
| [untrusted 0.9.0](https://crates.io/crates/untrusted/0.9.0) | Brian Smith | ISC | 5/R109 |
| [uuid 1.30.0](https://crates.io/crates/uuid/1.30.0) | † The Rust Project Developers, Ashley Mannix, Christopher Armstrong, Dylan DPC, Hunar Roop Kahlon | Apache-2.0 OR MIT | 1/R006, 5/R110 |
| [version_check 0.9.5](https://crates.io/crates/version_check/0.9.5) | Sergio Benitez | MIT/Apache-2.0 | 1/R006, 5/R111 |
| [webpki-roots 1.0.12](https://crates.io/crates/webpki-roots/1.0.12) | † webpki-roots contributors, Mozilla root program | CDLA-Permissive-2.0 | 5/R112 |
| [x25519-dalek 2.0.1](https://crates.io/crates/x25519-dalek/2.0.1) | Isis Lovecruft, DebugSteven, Henry de Valence | BSD-3-Clause | 5/R113 |
| [zerocopy 0.8.66](https://crates.io/crates/zerocopy/0.8.66) | † The Fuchsia Authors | BSD-2-Clause OR Apache-2.0 OR MIT | 5/R114, 5/R115, 5/R116 |
| [zeroize 1.9.2](https://crates.io/crates/zeroize/1.9.2) | The RustCrypto Project Developers | Apache-2.0 OR MIT | 5/R091, 5/R117 |
| [zeroize_derive 1.5.0](https://crates.io/crates/zeroize_derive/1.5.0) | The RustCrypto Project Developers | Apache-2.0 OR MIT | 5/R091, 1/R015 |
| [zmij 1.0.23](https://crates.io/crates/zmij/1.0.23) | David Tolnay | MIT | 2/R044 |
