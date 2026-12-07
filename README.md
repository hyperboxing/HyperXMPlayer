  HyperXMPlayer is a native Windows player and visualizer for FastTracker II Extended Module (.xm) music. It presents XM
  modules through an FT2-inspired interface designed for modern widescreen displays.
  
  NOW WITH MP4 EXPORT!

  Unlike tracker interfaces that require horizontal scrolling, HyperXMPlayer dynamically arranges every module channel within
  the available display area. Modules containing between 2 and 32 channels can be viewed simultaneously, with synchronized
  pattern data and per-channel oscilloscopes.

  The program is intended for listening, analyzing, and presenting XM music. It is particularly suitable for XM music
  competitions at demoparties, where organizers, judges, musicians, and audiences benefit from seeing the structure of each
  entry while it plays.

<img width="1920" height="1080" alt="2026-08-07 17_25_33" src="https://github.com/user-attachments/assets/a0a2b5d4-9f9c-4fd8-8fb9-401a225a6ee7" />
<img width="1920" height="1080" alt="2026-08-07 17_25_16" src="https://github.com/user-attachments/assets/839eaddb-45d6-42c1-bf93-5e65e470dcf0" />
<img width="1920" height="1080" alt="2026-08-07 17_24_39" src="https://github.com/user-attachments/assets/ebf6e0cd-d2c5-49d4-939b-4606527d2a57" />

  ## Download

  Download `HyperXMPlayer-Windows-x64.zip` from the [latest release](https://github.com/hyperboxing/HyperXMPlayer/releases/latest).
  Extract the ZIP and keep `ffmpeg.exe` beside `HyperXMPlayer.exe` for MP4 export.

  ## Demoparty and competition use

  HyperXMPlayer provides a clear fullscreen presentation suitable for projection or capture during an XM competition.

  While an entry plays, the audience and judges can follow:

  - Current song position, pattern and row
  - Notes, instruments, volumes and effects
  - Every module channel simultaneously
  - Per-channel waveform activity
  - Sample and instrument information
  - Spectrum and stereo level activity
  - Playback speed and BPM
  - The internal structure and progression of the module

  This makes HyperXMPlayer useful for competition playback, judging sessions, live screenings, entry previews and general
  demoscene music events.

  ## Features

  - Native Win32 application written in C
  - FastTracker II Extended Module (.xm) playback
  - FT2-compatible replay behavior
  - Dynamic display for modules containing 2–32 channels
  - Multiple synchronized channel groups for larger modules
  - Read-only tracker pattern display
  - Adaptive proportional font sizing for low-channel modules
  - Fixed and aligned note, instrument, volume and effect fields
  - Per-channel oscilloscopes
  - Spectrum analyzer
  - Stereo VU meter
  - Instrument and sample list
  - Play, pause, resume, stop and restart controls
  - Previous and next order navigation
  - Song-position seeking
  - Repeat-song and repeat-pattern modes
  - Independent master volume control
  - Optional master-output volume boost
  - Drag-and-drop XM loading
  - Fullscreen presentation
  - DPI-aware native Windows rendering
  - Local operation without telemetry or network features
  - Automatic volume normalization with peak headroom
  - Offline MP4 export at 1920 ? 1080 and 30 FPS with synchronized tracker visuals

  ## Player-only design

  HyperXMPlayer is a player and visualizer, not a tracker or module editor. Pattern data, instruments and samples are
  displayed as read-only information.

  The program does not:

  - Edit patterns
  - Modify instruments or samples
  - Record notes
  - Save or rewrite XM files
  - Modify loaded competition entries

  This makes it suitable for safely reviewing and presenting original XM files without changing their contents.

  ## Playback and attribution

  HyperXMPlayer uses selected and adapted source from the FT2-Clone project for XM replay, mixing and tracker-style visual
  elements. The playback source is included locally with the project.

  See LICENSE, LICENSES.txt and THIRD_PARTY_NOTICES.txt for complete copyright, license and attribution information.
