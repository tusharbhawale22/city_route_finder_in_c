# City Route Finder

A simple **City Route Finder** project that calculates the shortest route between cities using **Dijkstra's algorithm** on an **adjacency matrix** graph representation.

## Project Structure

- `main.c` — Standard-library-only C console application (`stdio.h`, `stdlib.h`, `string.h`, `limits.h`).
- `index.html` — Standalone interactive web UI (runs in-browser with HTML, CSS, and JavaScript).

---

## 1. C Console Application (`main.c`)

### Features
- **Hardcoded Road Network:** Stores 7 cities (`Pune`, `Mumbai`, `Nashik`, `Surat`, `Vadodara`, `Ahmedabad`, and `Port Blair` as a disconnected city to demonstrate the unreachable-route case) in a `7 x 7` adjacency matrix.
- **Dijkstra's Algorithm:** Computes the shortest total distance (in km) and reconstructs the city-by-city route.
- **Console Menu:**
  1. Show all cities
  2. Find shortest route
  3. Exit
- **Input Validation:** Handles non-numeric input, invalid menu choices, out-of-range city numbers, and disconnected cities (`No route exists`).

### Compile and Run

**Linux / macOS / Git Bash:**
```bash
gcc main.c -o route && ./route
```

**Windows (PowerShell):**
```powershell
gcc main.c -o route.exe
.\route.exe
```

**Windows (Command Prompt):**
```cmd
gcc main.c -o route.exe && route.exe
```

### Example Output
```text
=== City Route Finder ===
1. Show all cities
2. Find shortest route
3. Exit
Enter your choice (1-3): 2

Available Cities:
  1. Pune
  2. Mumbai
  3. Nashik
  4. Surat
  5. Vadodara
  6. Ahmedabad
  7. Port Blair

Select source city number: 1
Select destination city number: 4

Shortest Route: Pune -> Mumbai -> Surat, Total: 420 km
```

---

## 2. Interactive Web UI (`index.html`)

A self-contained visual interface that lets you explore the graph in any modern browser.

### Features
- **Summary Cards:** Displays Total Cities, Total Roads, and Algorithm (`1` — Dijkstra).
- **City & Road Management:** Preloaded with 5 cities (`Pune`, `Mumbai`, `Satara`, `Nashik`, `Kolhapur`) and 5 roads, with forms to add cities and connect or update roads.
- **Graph Visualization:** Renders the road network as an SVG graph and highlights the computed shortest path with a dashed line.
- **Shortest Route Finder:** Computes and displays the shortest route and total distance between any selected source and destination city.

### How to Open
Double-click `index.html` (or open it in any web browser). No build tools or backend server are required.

> **Note:** `index.html` runs independently in the browser using JavaScript for demonstration purposes; `main.c` is the standalone C implementation.
