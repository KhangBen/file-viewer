# File Viewer

A GUI-based file viewing and log monitoring application
developed using C++ and Qt.

## Overview

File Viewer provides developers with tools to monitor,
inspect, filter, and analyze text and log files in real time.

## Features
- [ ] File selection
- [ ] Automatic file loading
- [ ] Real-time file tailing
- [ ] Regular expressions filtering and highlighting
- [ ] Text capture

## Build Instructions

From the project root:

```bash
cmake -S . -B build
```
```bash
cmake --build build
```

## Run Application

On macOS:

```bash
open build/FileViewer.app
```

for debugging use:
```bash
./build/FileViewer.app/Contents/MacOS/FileViewer
```


## Development Tools

Generate simulated server logs:

Single File Log Generator:
```bash
python3 scripts/log_generator.py single
```

Directory Mode Log Generator:
```bash
python3 scripts/log_generator.py directory
```

## Project Status

Currently ongoing. 