# DISTRHO Mini-Series

A WCLAP port of the [DISTRHO Mini-Series](https://github.com/DISTRHO/Mini-Series) by Filipe Coelho (falkTX): 3 Band EQ, 3 Band Splitter and
Ping Pong Pan, each a bundle of its own. They are based on the LOSER-Dev plugins by Michael Gruhn (2007). Artwork by nieee, as the about
pictures say. LGPL-3.0. It is not an official build. The original has no tags; this is commit b290b09 of January 2026, version 1.0.0 as in
`getVersion()`.

Build: `git submodule update --init dpf`, in `dpf` the same for `dgl/src/pugl-upstream`, then
`scripts/build-port.sh ../mini-series 3-band-eq` (or `3-band-splitter`, `ping-pong-pan`) in `circuit-forge`.

## What works

Tried by script in the kit's test page, in Chromium, WebKit and Firefox: every slider and knob by dragging, the knobs also by wheel and by
Shift and click (default), the about picture, saving and loading the state with the editor open and after reopening, the same with the audio
stopped by the host. The editors were compared with the original's `Screenshot.png` files: 3 Band EQ and 3 Band Splitter differ by at most 1
of 255, Ping Pong Pan in 44 pixels at the marks of the knobs.

`module.wasm` was compared with the original, built natively without `-ffast-math` and with the same maths library, in 16 scenes of 4 s
(random and moving settings) at 22.05, 44.1, 48, 96 and 192 kHz. Apart from the changes below it is the same to the bit.

## What to know

- 3 Band Splitter has three stereo outputs: Low, Mid and High. Low is the main one, as in the original, so a host that plays only the main
  output plays only the low band.
- The about picture opens inside the editor: a web page has no second window. A click or Escape closes it. In Ping Pong Pan, whose editor is
  lower than the picture, 10 empty rows at the top and at the bottom are cut off.
- As in the original: Shift and click sets the crossovers to 440 and 1000 Hz, the defaults hosts are told, but new instances start with 220 and
  2000 Hz. Quick changes of a level are not smoothed.

Not tested: the pages in a native host, touch.

## What was changed

- `plugins/MiniSafety.hpp`, used by all three: input samples that are no finite number count as 0, input and output are limited to 40 dBFS.
  One bad sample stayed in the filters of 3 Band EQ and 3 Band Splitter for good. Their settings together can add 48 dB, so the limit can be
  reached with loud input.
- 3 Band EQ and 3 Band Splitter: with Low-Mid Freq turned to 0 Hz while playing, the filter kept its last value as a constant offset for good.
  It fades within about a second now.
- 3 Band EQ and 3 Band Splitter: a new instance showed 220 Hz for Low-Mid Freq but used 200 Hz until the knob was moved or a session was
  loaded. It uses 220 Hz now.
- `MINI_ABOUT_OVERLAY` in the three `DistrhoUI*.hpp` puts `wclap/AboutOverlay.hpp` in the place of the about window.
- A drag turns the knobs as far at 200 % scaling as at 100 %. By its source, the original needs twice the distance there, because DPF divides
  the mouse position by the scale factor twice (changed in the kit's copy of DPF).

New are this folder, the workflow, and a paragraph in the README. The original's workflow is gone.
