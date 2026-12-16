# Changelog

## 1.3.4
- New: M-One's sounds in the MPC's own PRESET menu, sorted into the same categories as the Browse page (Piano, Keys, Organ,
  Bass ... Drums, Other, Combi). M-One makes these MPC preset files itself, on your MPC, from the sounds you have: the factory
  programs and combinations from your own ROMs, and every program and combination of every bank in `Content/Banks`. Nothing
  from the ROMs ships with the plugin. It runs once in the background the first time M-One loads, and again whenever you add
  or change ROMs or banks; restart the MPC afterwards and the PRESET menu lists them. The on-screen Browse page works as before.

## 1.3.3
- New: the project now remembers your sound. Save a project, reopen it, and M-One comes back on the same Factory/Library source,
  author and bank (found by name, so adding or removing banks later doesn't move it), mode, program or combi, volume, the
  quick-edit knobs and the FX page. Before, a reopened project always came back on the default sound. Projects saved with
  an older version open as before.
- The installer is the same as 1.3.2 (your own banks are kept on upgrade).

## 1.3.2
- Fix: updating with `install.sh` deleted your own banks (`Content/Banks/<author>/*.m1b`, e.g. made with `tools/syx2m1b.py`), so the
  Library went back to showing only the Preview bank. Your own bank files are now kept on every upgrade (the installer says
  "kept N of your own bank file(s)"), and `uninstall.sh` keeps them too. The shipped Preview bank still updates. 1.3.0 and 1.3.1
  did delete them: if that happened to you, put your banks back once and they will stay.
- The plugin itself is the same as 1.3.1 (voice fix included). Only the installer changed.

## 1.3.1
- Fix: chords dropping layers and then whole notes once all 16 voices were busy (most noticeable on Double programs
  such as Universe, played from a keyboard). A stolen voice was being put back at the front of the queue, so the very
  next note or layer stole it straight back. Stolen voices now stay at the back. Nothing else changed: same sounds,
  same pages and layout.

## 1.3.0
- Force: 8 Q-Links follow the page. Play: tap Quick Edit or Sound (Volume, Sound Select, Reverb, Delay) to pick what they
  control; Browse: one Preset knob; FX: tap Effect 1 or Effect 2. Sound picks are slowed so the knob doesn't race.
- Force: changing sounds no longer flashes the Q-Link screens over to the FX page.
- Effects you switch off stay off when you change sounds; FX Q-Links move every effect setting (small ranges too).
- Installs the Akai SDK way: unzip into `VST2 Plugins` on your drive (one folder for 32- and 64-bit units).
- Reads your M1 ROMs from `Content/ROMs` when it starts (no ROM data in the plugin any more), so it can be released as a
  normal download. Same sound as 1.2.0: every table and all 200 factory sounds render bit-identically.
- Without ROMs: silent, display says NO M1 ROMS; settings are still kept.
- New Library bank **Fullban / Preview**: ten original programs.
