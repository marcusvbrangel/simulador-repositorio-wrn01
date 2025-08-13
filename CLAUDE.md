# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a Qt-based reservoir simulation application that calculates production decline curves and displays interactive charts. The application is built using CMake and supports both Qt5 and Qt6.

## Build System and Commands

**Build Configuration:**
- Uses CMake with minimum version 3.10
- C++17 standard required
- Automatic MOC/UIC enabled for Qt

**Build Commands:**
```bash
# Configure and build (from project root)
mkdir -p build && cd build
cmake ..
make

# Alternative: use existing build directory
cd build
make

# Run the application
./meu_projeto_qt
```

**Clean Build:**
```bash
rm -rf build
mkdir build && cd build
cmake ..
make
```

## Architecture

**Main Components:**
- `src/main.cpp` - Application entry point
- `src/janela.h/cpp` - Main window (QMainWindow) with menu and button to open the form
- `src/formwindow.h/cpp` - Reservoir simulation form with input fields, calculation logic, and Qt Charts integration

**Qt Dependencies:**
- Qt Widgets (UI components)
- Qt Charts (for production decline graphs)
- Automatic Qt5/Qt6 compatibility layer in formwindow.h (lines 14-23)

**Key Features:**
- Reservoir properties input form (porosity, permeability, area, thickness, etc.)
- Exponential production decline simulation over 10 years
- Interactive line charts using Qt Charts
- Results displayed in both table and graphical format

**File Structure:**
```
src/
├── main.cpp          # Application entry point
├── janela.h/cpp      # Main window class
└── formwindow.h/cpp  # Simulation form and chart display
```

**Important Notes:**
- The project uses Qt namespace compatibility macros to work with both Qt5 and Qt6
- Charts are implemented using QLineSeries and QValueAxis
- MOC files are automatically generated in build directories
- Memory management uses Qt's parent-child system with WA_DeleteOnClose attribute