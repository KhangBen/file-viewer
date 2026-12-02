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
cmake --build build
```

## Run Application

On macOS:

```bash
./build/FileViewer.app/Contents/MacOS/FileViewer
```

## Development Tools

Generate simulated server logs:

```bash
python3 tools/log_generator.py
```

## Project Status

Currently ongoing. 