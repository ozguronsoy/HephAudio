# Examples

Each file in this folder is a small program. To build and run one, pass its name (without ``.cpp``) as ``EXAMPLE_NAME``:

```
cmake -S examples -B build/examples -DEXAMPLE_NAME=play_file
cmake --build build/examples --config Release
cmake --install build/examples --config Release
./build/examples/bin/play_file
```

The examples that play a file use the files in [assets](../assets) by default. Pass a file path to play your own file instead, for example ``build/examples/bin/play_file path/to/file.mp3``.

| Example | Description |
| --- | --- |
| ``events`` | Shows how events call their handlers. |
| ``exceptions`` | Shows how to handle errors. |
| ``play_file`` | Plays an audio file, with volume and looping. |
| ``stream`` | Plays a file while decoding it, useful for long files. |
| ``playlist`` | Plays the given files one after another. |
| ``sine_wave`` | Plays a generated sine wave. |
| ``record`` | Records 5 seconds from the default input device, then plays it back. |
| ``enumerate_devices`` | Lists the audio devices, and selects the output device to use. |
| ``effects`` | Slows down a file, applies a high-pass filter and normalizes it before playing it. |
| ``realtime_effects`` | Applies a tremolo effect while playing. |
