# String machine

A WCLAP port of [string-machine](https://github.com/jpcima/string-machine) by Jean Pierre Cimalando. It is not an official build.

It is made from the newest commit, 7050cb1 of February 2022, not from the only release, 0.1.0 of 2019. The README's change log calls
these sources "0.1.1 (dev)", so that is the version here. They sound different from 0.1.0: other ranges, a new envelope, new filters and
the analog chorus.

Build: `git submodule update --init dpf`, in `dpf` the same for `dgl/src/pugl-upstream`, then `scripts/build-port.sh ../string-machine` in
`circuit-forge`. The repository's two chorus effects have no editor and aren't built.

## Licence

GPL-2.0-or-later, as the plugin itself states. The original has no copy of the GPL, so `COPYING` is added here. The LICENSE file is only for parts of
the code.

Some of the engine is written in Faust (`sources/dsp/*.dsp`). The generated code (`gen/dsp`) contains functions of Faust's libraries by Julius O.
Smith III, Bart Brouns and GRAME; `faustlibraries-LICENSE.txt` names each. The licences of most of them allow any licence for generated code.
Not so `maxmsp.lib`, from which the low-pass before the digital chorus and the high shelf are: it was under the plain LGPL 2.1 or later when the code was generated
(31 December 2019 to 14 January 2020), and got the exception for generated code on 30 January 2020. The LGPL lets its code be part of a GPL plugin if the
source and the licence come along: both are here (`faust/maxmsp.lib`, unmodified, `maxmsp-LICENSE.txt` and `LGPL-2.1.txt`).

To change the Faust code, generate `gen/dsp` anew with `make dsp`. That needs [Faust](https://github.com/grame-cncm/faust),
[faustpp](https://github.com/jpcima/faustpp) and the [libraries](https://github.com/grame-cncm/faustlibraries) at 6ef22bf, whose `maxmsp.lib` is the same as
the one here. The original doesn't say which versions of Faust and faustpp it used. Faust 2.95.5 compiles all six files
with these libraries; faustpp wasn't tried. The build doesn't need any of it.

## What works

Tried by script in the kit's test page: every knob, the slider, both buttons, the wheel, the preset list, saving and loading the state with
the editor open and after reopening it, damaged states, and the hidden developer mode (cursor keys up up down down left right left right,
b, a) with its Random button. The picture is the same as the original's, drawn with Cairo, except for shades at a few edges.

`module.wasm` was compared with the original's engine, built natively without `-ffast-math` and with the same maths library: 120 scenes
with random settings, notes, controllers and automation at 44.1 to 192 kHz are identical, or differ by less than -115 dB. The original's own
builds use `-ffast-math`. Rounding then moves the phases of the oscillators, by as much as any other compiler setting does.

## What was added

- **A list of the 19 presets**, above the filters. They are by S. M. "sm7x7", who gave them to the project (see the
  original's README and `presets/`). The original offers them only through the host, which CLAP hosts don't do for DPF
  plugins. The arrows go to the preset before and after. "Presets" is shown when the settings are none of them.

## What was repaired

- Two note-ons on one key and one note-off left a note hanging. The second note-on now ends the first note.
- After a change of sample rate the envelope kept the times of the old one.
- Loading a state or a preset while notes sounded could crash: another polyphony ended the notes from the host's thread, and another chorus
  model cleared the delay lines there. The audio thread does both now, before it plays on.
- "All sound off" left the chorus sounding for 5 ms. When no note is left it now clears everything that sounds or runs on, so that a reset by the host equals a
  new instance.
- The output ends at 40 dBFS, which only extreme settings reach. Some hosts take more for a fault and silence it.

## What doesn't work, as in the original

- Velocity, sustain pedal and aftertouch have no effect. Volume, expression, pan and pitch bend do.
- Notes start and end on a grid of 64 samples.
- Changing the polyphony cuts all notes. It has no control in the editor, only in the host.
- With the chorus on, chords get loud: up to +10 dB over full scale with 32 voices at the default level.
- 32 voices with the analog chorus are heavy at 192 kHz.

Not tested: the page in a native host, touch.

## What was changed

- DPF is updated from f24e531 to 461ea6d, which the kit needs.
- The editor's drawing code is written for Cairo. `cairo/` has the few functions of it that are used, drawn with DPF's NanoVG. The
  text goes through NanoVG too (`FontEngine`). All widgets are drawn in one NanoVG frame, which `PictureEnd` ends.
- The values that the plugin reports (chorus phases, detuning, levels) change 30 times a second, not with every block: slow pages
  couldn't keep up with them.
- `PresetMenu`, and the repairs above, most of them in `StringSynth.cpp`.
- A CLAP id, features and the window's size in `DistrhoPluginInfo.h`.
- `OscillatorBlepRect.cpp`, which nothing uses, isn't built. The original's `.travis.yml` is gone.
