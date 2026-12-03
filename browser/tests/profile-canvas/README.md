# Experimental profile canvas v1

Baseline: upstream v158.0.1-beta.41 (c3ad3bf2). Opt in with a nonzero
`profileCanvas:seed` uint32, stored once alongside the persistent profile.
The new name avoids reusing upstream's removed and inert `canvas:seed`.

This fork deliberately diverges from upstream's canvas policy. The header is
copied to camoucfg by the normal additions step; profile-canvas.patch hooks
CanvasRenderingContext2D export buffers and pixel reads, including the shared
OffscreenCanvas 2D implementation. It has no content-visible JavaScript setter.
Disable only EfficientCanvasRandomization through Firefox's baseline override
when exact PNG signatures must persist. Other RFP modes must remain off for this
experiment: placeholder or pixel-randomized readback is incompatible with it.

Scope: opaque Canvas 2D pixels only. Alpha/premultiplied pixels are preserved;
this is not WebGL/WebGPU protection. Sparse or transparent-only canvases can
collide. A finite seed does not guarantee uniqueness on every possible drawing.
Keep engine, font bundle, renderer and algorithm version pinned. Changing them
may change the signature. Coordinate-based perturbation is observable and is
not proof of an undetectable or unlinked identity.

Validation gates:
1. Compile algorithm.cpp with ASan/UBSan: repeatability, distinct seeds, crop
   parity, RGBA/BGRA parity, idempotence and preserved alpha.
2. Apply the patch to the pinned Gecko source.
3. Compile/package the full browser, then run restarts.py on the patched binary.
4. Before release, add browser-level checks for toBlob, workers/OffscreenCanvas,
   overlapping reads and putImageData round trips; verify application rendering.

A passed standalone algorithm test is not a passed browser test. No verified
patched binary is available yet. No GitHub Actions workflows were modified.
