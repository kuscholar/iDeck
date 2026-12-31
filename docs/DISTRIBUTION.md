# iDeck licensing and distribution scope

## Beta 1 · Build 810

The [published assets](https://github.com/kuscholar/iDeck/releases/tag/v0.2.0-beta.1) include the native source kit, runtime sources, pinned inputs, Wine relinking steps, component inventory, credits, notices and checksums. See the [source index](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/SOURCE-ACCESS.md), [build guide](BUILDING.md) and [record of changes](../app/NativeSteam/PROVENANCE.md). The IPA contains the Windows runtime and compatibility bridge. Setup obtains the Steam client separately from Valve.

The [Proton notices](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/Runtime-Proton.txt) include the BSD text and the [lsteamclient directory agreement](https://github.com/kuscholar/iDeck/releases/download/v0.2.0-beta.1/LICENSE.lsteamclient). Check component terms for the particular files and use being distributed. iDeck cannot extend the rights granted by third parties.

## Earlier distribution records

Review date: 2026-10-25. This is an engineering license inventory and release gate,
not a guarantee of legal clearance for every combination or jurisdiction.

The [2026-10-25 IPA audit](IPA_RELEASE_AUDIT.md) records actual converter-license,
historical runtime provenance, source archival, relinking and signing checks.
It supersedes an earlier blanket claim that the converter had no identified
redistribution basis. Build 54's component review and supplied materials are
recorded in [release/LICENSING_REVIEW.md](release/LICENSING_REVIEW.md); no lawyer
opinion or universal clearance is claimed.

## This public repository

This is a **source snapshot**, with exact origin/revisions in PROVENANCE.json.
Existing source, component license texts, notices and attribution are retained.
Compiled runtime/app payloads are ignored and not committed; the private local
copy may contain such resources for development. See PUBLIC_SOURCE_EXCLUSIONS.json.
No previous Git history containing compiled/proprietary payloads is imported;
upstream history is explicitly linked rather than claimed as new authorship.
Source archives for GNU/FFmpeg dependencies remain with their checksums/scripts.

Our modifications date from2026-10-22 through2026-10-24, including the iDeck
launcher, Steam experiments, controller handling, diagnostics and branding.
Original/new iDeck work is GPL-3.0-or-later plus the Madeira Converter Exception
version1 for our own contributions. Other authors' grants are not expanded.
Retain COPYRIGHT headers, COPYING, LICENSE, LICENSE-EXCEPTION, LICENSES,
THIRD-PARTY-NOTICES and all submodule notices when redistributing.

## Exact component rules

- Wine pin is the **madeira-lgpl** branch, LGPL-2.1-or-later, not the historical
  GPL-converted branch. `wine/LICENSE-MADEIRA.md` and file-level notices control.
  Top-level native Wine-derived source keeps its original file notices.
- FEX/DXMT upstream MIT terms remain; Madeira-authored changes have their fork's
  GPL/additional-permission terms. DXMT's D3D9/DXSO LGPL portions stay LGPL.
- StikJIT is MPL-2.0; preserve notices and provide corresponding covered source
  for any distributed version/modifications. idevice is MIT; retain its notice
  and the complete Rust dependency notices pinned in Cargo.lock.
- GnuTLS, GMP, Nettle, FFmpeg and other static dependencies require exact
  source/build options and applicable relinking rights for binary distribution.
- The inherited SwiftSteam permission provenance is retained verbatim in
  docs/STEAM_SIGNIN.md. This audit does not invent a new grant or eliminate
  upstream permission uncertainty.

## Before publishing an IPA or runtime package

Source publication alone does not fulfill binary obligations. For the Build 54
alpha the following requirements were addressed by the companion source/relink
assets, regenerated notices, source-built StikJIT and recorded component review.
Future packages must repeat the relevant checks for their actual inputs:

1. Resolve the upstream notice's open assembled-work/Apple exception questions.
   An exception applies only to code whose holder granted it, not all dependencies.
2. Provide the exact corresponding source, nested dependency pins, patches and
   build scripts for every shipped covered binary, including generated outputs.
   Build and document a usable relink/re-sign path or required object material
   for LGPL components; source links alone are not an automatic substitute.
3. Obtain Apple Metal Shader Converter under Apple's own agreement. Do not assume
   GPL, our exception, or the upstream repository grants Apple's redistribution
   permission. The converter binary is excluded here. Preserve headers' own terms.
4. Audit StikJIT, Wine Mono, FFmpeg and transitive dependencies against the actual
   resulting package and attach their required source/notices as appropriate.
5. Never bundle Steam/CEF/Valve files, Microsoft redistributables or games merely
   because they are on the development phone. Obtain/distribute only under their
   applicable owner terms; this repo grants no rights to them. Do not publish
   authentication data or patched proprietary binaries.
6. Use your own authorized Apple developer identity and device pairing. Do not
   ship development credentials, profiles, private entitlements or pairing files.

The inherited THIRD-PARTY-NOTICES and LICENSE-EXCEPTION explicitly identify open
binary-distribution issues. Those issues are not silently marked solved here.

## References

- GNU GPLv3 sections4–6 and7: https://www.gnu.org/licenses/gpl-3.0.html
- LGPL2.1 section6: https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html
- MPL2.0: https://www.mozilla.org/en-US/MPL/2.0/
- Component-specific copies are included in LICENSES and pinned submodules.


## Build145 open Steam64 support components

Alpha.6 adds source-built chrome_elf.dll, standalone crashpad_handler.exe and
our config_guard.exe, with exact hashes, complete shipped notices and a separate
support-source companion. These open-source components are distinct from Valve's
proprietary Steam/client/libcef tree, which is never bundled and is acquired by
the user from the pinned official HTTPS packages. The exact distribution scope,
source layout and test limitations are in release/BUILD145_RESULTS.md. The
component's original BSD/Apache/MIT terms are retained; our GPL/exception notices
apply only where granted. A focused Chromium source snapshot is not represented
as the full browser checkout or an offline whole-runtime rebuild.

## Alpha 7 Build 791

The [Build 791 rebuild guide](release/REBUILD.md#alpha-7-build-791) lists
the source, relink and signing steps. The Alpha 6 Steam64 support-source
archive is reused byte for byte. Its embedded release metadata identifies
the original build. The Alpha 7 source archive includes the updated
Wine integration, app and helper, control utility, DXMT patch and staging
recipe. Apply that patch to the pinned DXMT sources for ARM64EC D3D11.
The relink kit covers the main arm64 library. The license and audit
companion includes component notices and the public IPA inventory.

Keep release signing separate from test identities. Do not distribute
device logs, test containers, account caches or game data. Verify both
bundle IDs and versions, the nested signatures and the published hashes.
See [device validation](release/ALPHA7_VALIDATION.md) for the scope of
the separate test installation.
