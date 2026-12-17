## Changes in v0.2.6

Fixes for the findings in #19:

- Web navigation no longer drops to one frame every two seconds with pages that never answer the end of a view transaction.
- With two controllers mapped to 2D outputs, the one in use keeps scroll, pan, zoom and arrow output; the other no longer takes over mid-motion or mixes its state in.
- An event-stream monitor in the frontmost app no longer pauses 2D output. This includes Axial's own window while it shows the live preview.
- Scroll and pan are much slower at full deflection: about 30 lines and 1500 pixels per second, down from about 2,190 and 10,900. Raise the axis gain in the profile if you want them faster.

## Installation

Universal macOS installer for Apple Silicon and Intel Macs, targeting macOS 13 or later.

Install through Homebrew after the release workflow's Homebrew job completes:

```sh
brew tap consi/homebrew https://github.com/consi/homebrew
brew install --cask consi/homebrew/axial
open /Applications/Axial.app
```

Uninstall the 3Dconnexion driver first. Quit Axial and CAD applications before upgrading. Installation requires administrator access. Grant Axial Accessibility permission for keyboard shortcuts.

Binaries are ad-hoc signed; the installer is not Developer ID signed or notarized. macOS may require approval in Privacy & Security. No system-wide Gatekeeper bypass is required or recommended.

CI builds on macOS 15 and 26 (ARM and Intel), and macOS 27 (ARM preview). macOS 13 and 14 and native Intel macOS 27 are not runtime-tested; GitHub no longer provides macOS 14 runners. Hardware HID and CAD application testing remains manual.

Verify the downloaded installer with `shasum -a 256 -c SHA256SUMS`.
