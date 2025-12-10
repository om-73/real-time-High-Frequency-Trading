# HFT GUI Simulator

A High-Frequency Trading (HFT) GUI simulation application built with C++ and Qt. This application visualizes real-time market data, matches trades using an internal engine, and simulates high-frequency order flows.

## Features

- **Real-time Visualization**:
    - **Price Chart**: Dynamic line chart displaying the latest price movements.
    - **Trade Feed**: Scrolling table showing recently executed trades (Price, Quantity, Time).
- **Simulation Engine**:
    - **Generator**: Multithreaded component that generates randomized Buy/Sell orders to simulate market activity.
    - **Matcher**: Dedicated matching engine running in a separate thread to execute trades when Buy/Sell prices overlap.
- **Interactive Controls**:
    - **Manual Trading**: Interface to manually submit Limit Buy orders with custom Price and Quantity.
    - **Simulation Control**: Toggle button to Stop and Start the simulation infrastructure (generating and matching) on the fly.
- **Responsive Design**: The application window is fully resizable and starts in full-screen mode to maximize data visibility.

## Prerequisites

- **C++ Compiler**: Supporting C++17 or later.
- **Qt 5**: Required for the GUI and Charts modules.
- **CMake**: Build system.

## Build Instructions

1.  **Clone the repository** (if applicable) or navigate to the project directory.

2.  **Create a build directory**:
    ```bash
    mkdir build
    cd build
    ```

3.  **Configure the project**:
    ```bash
    cmake ..
    ```

4.  **Build**:
    ```bash
    make
    ```

## Usage

1.  **Run the application**:
    ```bash
    ./hft_gui
    ```

2.  **Interface Overview**:
    - **Left Panel**: Real-time price chart.
    - **Right Panel**: List of recent trades.
    - **Bottom Controls**:
        - **Price/Qty Inputs**: Enter values for a new Buy order.
        - **Buy Button**: Submit the manual order to the book.
        - **Stop/Start Trading**: Pause or resume the simulation.

## Project Structure

- `src/main.cpp`: Entry point, initializes app, window, and threads.
- `src/gui_main.cpp`: Implementation of the main GUI window.
- `src/orderbook.cpp`: Thread-safe order book data structure.
- `src/generators.cpp`: Market data simulation logic.
- `src/matcher.cpp`: Order matching engine logic.
