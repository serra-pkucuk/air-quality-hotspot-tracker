# Air Quality Sensor Network & Hotspot Tracker

**CSE 211 — Data Structures | Yeditepe University | Team project**

A C++17 academic project exploring how sensor readings can be loaded, analyzed for potential air-pollution hotspots, and prioritized for alerts. The demo connects sensor locations, aggregates time-stamped measurements, identifies hotspots, and produces risk-based alerts.

## Technology

- **Language:** C++17
- **Build:** GNU Make, g++
- **Data format:** JSON (`nlohmann/json`)
- **Concepts:** graphs, hash tables, priority queues, file I/O, algorithm integration, and testing

## Architecture

| Component | Responsibility |
| --- | --- |
| `DataLoader` | Read sensor locations and measurements from JSON files |
| Sensor graph and hash map | Represent sensor connectivity and support sensor lookups |
| `HotspotDetector` | Analyze sensor measurements against a configurable threshold |
| `AlertManager` | Assign alert priorities using pollution severity, affected population, duration, and trend |
| Priority queue | Surface high-priority alerts |
| Integration test | Exercise the data-loading, hotspot-detection, and alert workflow |

## Repository structure

```text
.
├── data/                  # Sample sensor data
├── include/core/          # Alert management interface
├── include/utils/         # Data-loading interface
├── src/core/              # Alert management implementation
├── src/utils/             # Data-loading implementation
├── src/main.cpp           # Application entry point
├── tests/integration/     # End-to-end test source
└── Makefile
```

## Build and run

On Linux with `g++`, GNU Make, `curl` and `shasum` (libdigest-sha-perl). The first build downloads and verifies nlohmann/json 3.11.3. Timestamp parsing uses `timegm`.

```bash
make deps
make
make run
make test
```

The program also accepts an input path and threshold:

```bash
./build/bin/main data/input_sample.json 100
```

## How to interpret the demo

The original snapshot lacked the graph, hash index, queue and detector. This standalone reconstruction uses C++17 standard containers and a new scoring convention. It does not reproduce the missing team algorithms. Scores are synthetic and should never be used as an official AQI or for health decisions.

- Each reading uses a UTC timestamp (`YYYY-MM-DDTHH:MM`) and at least one nonnegative demo value from `pm25`, `ozone` or `no2`. The score is their maximum, assuming comparable synthetic units.
- The latest reading per sensor must strictly exceed the threshold. Active sensors within the Euclidean adjacency distance form connected regions. Without a distance, sensors remain separate.
- Priority is twice the region peak plus summed nearby population plus one point per complete ten minutes of the longest current above-threshold streak. A rise in any member’s last two readings multiplies priority by 1.5. There is no expiry for stale readings.
- With the sample and threshold 100, S1 and S2 form one region with peak 160 and priority 8320. Threshold 160 gives no regions.

## Team and contributions

This was developed as a team assignment. Responsibilities documented by the project:

| Contributor | Area |
| --- | --- |
| Ceyda Şenay | Data structures |
| Hatice Aygan | Time series and memory management |
| Merve Naz Dikme | Algorithms and core logic |
| Irmak Zehra Emri | Interface and visualization |
| **Serra Pehlivanküçük** | **File I/O, testing, and integration** |

My contribution focused on integrating data-loading and testing workflows with the rest of the system. The project was a collaborative academic exercise; credit for the other areas belongs to the respective team members.
