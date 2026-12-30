# Darkly Pets

![Default pet](kdecoration/pet.svg)

This KDecoration3 plugin shares Darkly settings. Keep stock Darkly installed. On restored windows the pet sits just above the upper-right corner, on a transparent layer in KWin’s window shadow. On maximized, vertically maximized or top-tiled windows it moves inside, immediately left of the right-hand buttons. The settings preview uses the inside position. Narrow title bars can omit the inside pet. True fullscreen and applications that draw their own frame have no standard decoration.

Left-click the visible artwork to make that pet crouch, hop and land in 380 ms. Transparent pixels do not trigger a hop. Outside clicks use KWin’s native pointer filter. The filter checks stacking order and ignores modified clicks. The animation uses the same artwork throughout, so a single PNG works.

## Test after a build

Use `cmake -B build-addon -DPET_TESTS=ON`, `cmake --build build-addon` and `ctest --test-dir build-addon --output-on-failure` for offscreen checks. After installing, sign out and back in to load the new library. Test with two overlapping Dolphin windows. Click each pet, then click an empty corner of its image. Verify the other window stays still, normal clicks pass through the transparent area, and the window controls work after maximizing and restoring. Check that moving or resizing a window keeps its pet anchored.

## Give your desktop a pet

Ask your agent to create a single transparent 512 × 256 PNG with a clear silhouette, bold outline, minimal padding and no lettering. Save it as `$XDG_DATA_HOME/darkly-pets/pet.png` (normally `~/.local/share/darkly-pets/pet.png`). Back up an existing file first. Only use trusted artwork. The plugin accepts PNGs up to 2048 pixels per side and preserves proportions. Sign out and back in to reload. Rename the file and sign in again to restore the bundled pet.

For a fork, replace kdecoration/pet.svg with self-contained vector artwork in the same canvas and rebuild. Keep the generic filename. No code changes are required.
