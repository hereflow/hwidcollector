# hwidcollector

Collects hardware identifiers on Windows and returns each one as a FNV-1a hash.
WinAPI only, no external dependencies.

## Build

Open `hwidcollector.sln` in Visual Studio (x64) or run:

```
build.bat
```

Output goes to `build\Release\hwidcollector.exe` and prints the full report with score.

## Structure

```
src/
  main.cpp      demo app
  app/          console output
  hwid/         collectors (firmware, storage, cpu, devices, os, network)
  platform/     registry
  utils/        hash, strings
```

## License

MIT
