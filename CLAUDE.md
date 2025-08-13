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
./simulador_reservatorio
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
- `src/janela.h/cpp` - Main window (QMainWindow) with "Abrir Formulário" button positioned top-left
- `src/formwindow.h/cpp` - Reservoir simulation form with input fields, calculation logic, and Qt Charts integration

**Qt Dependencies:**
- Qt Widgets (UI components)
- Qt Charts (for production decline graphs)
- Automatic Qt5/Qt6 compatibility layer in formwindow.h (lines 14-23)

**Key Features:**
- Reservoir properties input form with 8 parameters (porosity, permeability, area, thickness, etc.)
- Exponential production decline simulation over 10 years
- Interactive line charts using Qt Charts with complete year display (0-10 years)
- Results displayed in both table and graphical format
- Three action buttons: Simular, Limpar, Sair with consistent styling
- Scrollable interface with vertical scrollbar support
- Compact UI elements with standardized widths (150px buttons, 120px input fields)

**File Structure:**
```
src/
├── main.cpp          # Application entry point
├── janela.h/cpp      # Main window class
└── formwindow.h/cpp  # Simulation form and chart display
```

**Important Notes:**
- The project uses Qt namespace compatibility macros to work with both Qt5 and Qt6
- Charts are implemented using QLineSeries and QValueAxis with complete year range display
- MOC files are automatically generated in build directories
- Memory management uses Qt's parent-child system with WA_DeleteOnClose attribute
- No testing frameworks included - build system optimized for simplicity
- UI elements have standardized sizes for consistency (buttons: 150px, inputs: 120px)

## UI Layout Details

**Main Window (janela.cpp):**
- Window title: "Simulador de Reservatório"
- Size: 1100x900 pixels
- "Abrir Formulário" button: 144px width, positioned top-left

**Form Window (formwindow.cpp):**
- OOIP description at top with styled background
- 8 input fields with 120px maximum width each
- Three action buttons (150px width each) in horizontal layout:
  - Simular: Executes production decline calculation
  - Limpar: Resets all fields and clears results/chart
  - Sair: Closes the form window
- Results area with minimum 150px height
- Chart area with minimum 400px height and complete year axis (0-10)
- Vertical scrollbar support via QScrollArea

**Build Configuration:**
- CMake with testing frameworks disabled (BUILD_TESTING=OFF)
- Qt6 Charts, Widgets, Core dependencies
- Executable name: simulador_reservatorio