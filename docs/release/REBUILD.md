# Alpha source and relink companion assets

> For [Beta 1 · Build 811](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1), use the [native build guide](../BUILDING.md) and [runtime source index](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SOURCE-ACCESS.md). The recipes below are for Alpha releases.

## Alpha 7 Build 791

Use the [seven release assets](https://github.com/kuscholar/iDeck/releases/tag/v0.1.3-alpha.7).
With all files in a clean directory run `shasum -a 256 -c SHA256SUMS`.
Check all six entries. The inventory describes the public IPA before
you sign it. Development certificates and profiles are supplied by the
recipient.

1. Extract the source companion. Follow `README-REBUILD.md` and
   `SOURCE_MANIFEST.json` to restore pinned inputs. The separate Steam64
   support-source archive is unchanged from Alpha 6, including its original
   provenance labels. Alpha 7 supplies [locked Rust sources](../../build/stikjit-source/README.md)
   without the Cargo vendor directories. A fresh Rust build needs network
   access or a prepared local cache. Follow [Steam64 staging](../STEAM64_SETUP.md#engineering-and-release-packaging).
2. Use the tagged iDeck source with the supplied Wine and DXMT revisions
   and unchanged FEX131 overlay. Rebuild Wine Unix and server components
   with the iDeck changes. Build the [ARM64EC D3D11 upload patch](../../build/dxmt-ios/README.md#steam64-arm64ec-texture-uploads)
   separately and stage its output in `arm64ec-windows/d3d11.dll`.
   Include `ideck-control.exe` from `build/ideck-control/bundle.sh`.
3. Follow [Building](../BUILDING.md). For an Xcode build pass
   `CURRENT_PROJECT_VERSION=791` for both targets. Use coherent app and
   helper identifiers. The public IPA retains the Alpha 6 identifiers.
   The default Xcode identifier differs, so check your signed identity
   before updating.
4. To relink the main library, extract the relink companion in a
   separate directory. Inspect `INPUTS.json` and `link-args.json`.
   Replace any rebuilt libraries with compatible arm64 iOS archives and
   run `python3 relink.py` with Xcode and the iPhoneOS SDK selected.
   Copy the output into a disposable copy of `Payload/Madeira.app`,
   preserve the matching helper and [re-sign](../INSTALL_IPA_ALPHA8.md#modify-and-re-sign-on-macos).
   The kit contains 37 inputs, including one combined Swift object.

Build 791 reuses unchanged Alpha 6 runtime resources. Its main library
was relinked and all 30 Mach-O `__TEXT` sections matched the tested
build. Repeating the link from the extracted kit changed only the
`__stubs` and `__objc_stubs` sections. The linker exchanged two adjacent
`_objc_msgSend` entries with identical bindings. The license and audit
bundle includes both comparisons. A clean, offline
rebuild of all dependencies has not been demonstrated. See
[validation and limitations](ALPHA7_VALIDATION.md).

## Historical packaging notes

The following sections document earlier releases. Use their inputs only
when rebuilding the corresponding older versions.

## Source package

`iDeck-0.1.3-alpha.3-source.tar.gz` contains the release's Git source snapshot,
pinned current component source archives, additional historical Wine/DXMT sources
for the original i386 farm, pinned LLVM source, and exported StikJIT/idevice
source with locked vendored Rust dependencies. `SOURCE_MANIFEST.json` records
archive roles, revisions and hashes. StikJIT's old opaque static archive is
intentionally omitted from the exported source tree because the new build
generates its replacement from source.

Extract the iDeck source archive first. Extract current component archives into
that checkout in parent-before-child order, preserving the prefixes recorded in
the manifest. Historical component archives are separate source references for
the i386 binaries and must not overwrite the current checkout's submodules.
Alternatively, use a recursive Git clone of the exact release tag.

See `build/stikjit-source/README.md` to rebuild the framework from the exported
source trees. The source archive's idevice `.cargo/config.toml` uses the included
vendor directory; the checksummed source manifest intentionally excludes that
local build configuration. The archive's `README-REBUILD.md` gives its layout.
The same StikJIT component was rebuilt with networking disabled during preparation.

The Apple SDK, Swift/Rust toolchains and signing identity are installed by the
recipient. The entire Wine/FEX/DXMT runtime has not been freshly rebuilt from
scratch on another machine in this release; do not mistake the verified component
rebuild or supplied sources for that broader test.

## Relink package

`iDeck-0.1.3-alpha.3-relink.tar.gz` contains 103 exact inputs from Build 67's
main-library link, a hash manifest, portable link arguments and `relink.py`.
To replace an LGPL library, build its source for the matching iOS arm64 target
using its supplied recipe, replace the appropriate archive in `libraries/`, then:

```sh
python3 relink.py
```

The output is `Madeira.debug.dylib`. Extract the IPA with `ditto -x -k`, replace
that file in `Payload/Madeira.app`, and use your own main/helper profiles with
`tools/resign-app.py`. Retain the helper and re-sign nested code. No maintainer
key, provisioning profile or login cache is needed or supplied.

The portable link command was run successfully. A modified static-library symbol
was also linked and verified during preparation. This is local evidence; Build 67 was installed and the user confirmed Steam file recovery restored use.
This does not validate all gameplay or another-account sideloading. Build 55 checklist observation is recorded separately. See [IPA installation](../INSTALL_IPA_ALPHA8.md).

## Rebuild the application shell

After staging the documented runtime resources (available in the IPA) and native
archives (in the relink companion), the actual Build 67 invocation was:

```sh
LLVM_MINGW=/path/to/llvm-mingw-20260421-ucrt-macos-universal \
xcodebuild -project app/Madeira.xcodeproj -scheme Madeira \
  -configuration Debug -destination 'generic/platform=iOS' \
  -derivedDataPath /new/private/build \
  CODE_SIGNING_ALLOWED=NO CURRENT_PROJECT_VERSION=67 \
  IPHONEOS_DEPLOYMENT_TARGET=26.0 \
  MADEIRA_BUNDLE_IDENTIFIER=com.kuschqin.madeira.steamui \
  LD_GENERATE_MAP_FILE=YES build
```

This preserves the existing test app ID; use coherent main/helper identifiers
when signing for your own account. See `docs/BUILDING.md` for the remaining
source-build dependencies and generated Wine/FEX headers. No full clean-machine
application rebuild claim is made.

To package a prepared unsigned Xcode product without profiles/certificates:

```sh
python3 tools/package-ipa.py /path/to/Madeira.app output.ipa \
  --entitlements app/Madeira/Madeira.entitlements
```

The packaging tool validates nested ad-hoc signatures and excludes provisioning
profiles/local Mono. It inventories the resulting archive and prefix members.
Signing requests do not grant privileges: recipient profiles must actually allow
the permissions required by the debugging/JIT workflow.


## Alpha.6 / Build145

Use the matching alpha.6 source, **Steam64 support-source**, relink and license
companions rather than the historical alpha.3 filenames above. The main source
manifest pins the release tag and retains the existing FEX-local131 overlay.
The support-source archive documents readable focused Chromium, complete CEF
and the actual standalone Crashpad/MinGW source plus exact recipes and notices.
The relink archive has 105 inputs; its command was executed and all 30 TEXT section
hashes matched Build145. No full clean-machine/offline rebuild is claimed.
Follow [Build145 materials](BUILD145_RESULTS.md#source-and-relink-materials)
and [Steam64 staging](../STEAM64_SETUP.md) for the additional resource directory.
