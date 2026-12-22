# Music Player

A desktop MP3 player for Windows with playlists, a parametric equaliser and a live spectrum, written in C++ with JUCE.

![Music Player](docs/screenshot.png)

## Features

- **Playlists:** create, rename, delete, reorder, and add MP3 files from a dialog or by drag and drop
- **Track details:** edit titles and artists. They are stored in the app's library, the MP3 files are never changed
- **Playback:** seek, volume, next, previous, shuffle, repeat playlist and repeat song
- **Equaliser:** low cut, four peak bands you can drag on the graph, high cut, bypass and five presets
- **Live spectrum** drawn behind the equaliser curve
- **Session restore:** playlists, volume, equaliser, playback modes and last track come back at the next start

## Open in Visual Studio

You need Windows and Visual Studio with the "Desktop development with C++" workload, which includes CMake. JUCE does not have to be installed.

1. In the Visual Studio start window, choose **Clone a repository**, paste `https://github.com/Brezeanu-Calin/Music-Player.git` and press **Clone**. If you already have the project on disk, choose **Open a local folder** and pick the folder that contains `CMakeLists.txt`.
2. Wait for `CMake generation finished` in the **Output** window. The first time takes a few minutes and needs an internet connection, because CMake downloads JUCE. If nothing starts, open `CMakeLists.txt` and press **Ctrl+S**.
3. In the **Select Startup Item** list next to the green arrow, choose **Music Player.exe**.
4. Press **F5** to build and run. The first build is the slowest, because it also compiles JUCE.

To run the unit tests, choose **MusicPlayerTests.exe** in the same list.

If CMake reports an error, use **Project > Delete Cache and Reconfigure**.

The app starts with an empty playlist, so bring your own MP3 files.

## How to use it

| To do this | Do this |
|---|---|
| Add songs | Press **+ Add MP3**, or drag MP3 files onto the track list |
| Play a song | Double-click it |
| Play or pause | Press the round button or the space bar |
| Edit, move or remove a song | Right-click it |
| Rename or delete a playlist | Right-click it |
| Shape the sound | Pick a preset, turn a knob, or drag points 1 to 4 on the graph |
| Make a band narrower or wider | Turn the mouse wheel over its point |
| Reset a knob | Double-click it |
| Enter an exact value | Click the number under a knob and type, for example `1.5k` |

A greyed-out song means its file was moved or deleted. The player skips it.

## Technical details

| | |
|---|---|
| Language | C++ |
| Framework | JUCE 9.0.7, downloaded by CMake at a fixed version |
| Build | CMake 3.22 or newer, Visual Studio, 64-bit |
| Tests | 18 unit tests with `juce::UnitTest` |
| Saved data | `%APPDATA%\Music Player`: `library.json` for playlists, `Music Player.settings` for the session |

### Structure

| Folder | Responsibility | Main classes |
|---|---|---|
| `Source/audio` | playback, filters, spectrum | `PlayerEngine`, `Equaliser`, `SpectrumAnalyser` |
| `Source/library` | tracks, playlists, play order, saving | `Library`, `LibraryStore`, `PlayQueue` |
| `Source/ui` | everything on screen | `MainComponent`, `PlaylistView`, `EqualiserView`, `NeonLookAndFeel` |
| `Tests` | library, play queue and equaliser | |

The library, play queue and filter code does not depend on the interface, so it is tested without opening a window. Views do not change data themselves: they report what the user did through callbacks, and `MainComponent` decides what happens.

### Signal path

```
MP3 file -> AudioTransportSource -> Equaliser -> SpectrumAnalyser -> volume -> sound card
```

Each stage is a `juce::AudioSource` that pulls samples from the one before it. Volume comes last, so turning it down does not shrink the spectrum.

### Audio thread

The sound card asks for a new block of samples every few milliseconds, and a late answer is heard as a click. The audio code in this project therefore does not allocate memory, take locks or read from disk inside the callback:

- a background thread reads the MP3 file 32768 samples ahead
- equaliser values travel from the interface through `std::atomic` variables, and filters are recalculated only when something changed
- samples reach the spectrum through a lock-free FIFO, `juce::AbstractFifo`. If the interface is late, the drawing loses samples and the sound does not

### Equaliser

- Eight second-order filters (biquads) in series for each channel: two for the low cut, four peak bands and two for the high cut
- The cuts are fourth-order Butterworth filters, 24 dB per octave
- The output is lowered by the highest band gain, which leaves headroom for boosted bands
- The curve on screen is calculated from the same coefficients that process the sound

### Spectrum

- 4096-point FFT with a Hann window, redrawn 30 times per second
- 72 bars on a logarithmic frequency scale, from 20 Hz to 20 kHz

### Shuffle

The play order is shuffled once and then followed to the end, so every track plays once before any repeats. A new round never starts with the track that just ended.

## Build from the command line

This makes an optimised Release build. In "Developer PowerShell for Visual Studio", with Git installed:

```
git clone https://github.com/Brezeanu-Calin/Music-Player.git
cd Music-Player
cmake -S . -B out/release -A x64
cmake --build out/release --config Release
```

Run the tests, then the app:

```
out\release\MusicPlayerTests_artefacts\Release\MusicPlayerTests.exe
& "out\release\MusicPlayer_artefacts\Release\Music Player.exe"
```

## Limitations

- Windows only, MP3 files only
- Titles and artists are not read from the MP3 file's tags. The title starts as the file name

## Credits and learning resources

- [Learn Modern C++ by Building an Audio Plugin](https://www.youtube.com/watch?v=i_Iq4_Kd7Rc), a freeCodeCamp course. My first equaliser came from this course, and the one in this app grew out of that project
- [JUCE tutorials](https://juce.com/learn/tutorials/) and [JUCE documentation](https://docs.juce.com/)

## License

[AGPLv3](LICENSE). JUCE is used under the same license.
