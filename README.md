# raft-consensus-state-machine

## Badges, Executive Overview & Problem Statement

![GitHub](https://img.shields.io/github/license/alibaba/raft-consensus-state-machine.svg)
![GitHub release (latest by date)](https://img.shields.io/github/v/release/alibaba/raft-consensus-state-machine?style=flat-square)

### Executive Overview
`raft-consensus-state-machine` is an enterprise-grade, C++ implementation of the Raft consensus algorithm. It provides a scalable and fault-tolerant solution for maintaining a single, shared state across multiple nodes in a distributed system.

### Problem Statement
In distributed systems, ensuring data consistency and availability under failure scenarios is crucial. The Raft consensus algorithm addresses these challenges by providing a simple yet powerful model for achieving high availability and strong consistency. This project aims to provide an efficient, reliable, and highly customizable implementation of the Raft algorithm in C++.

## ASCII Architecture / Flow Diagram

```plaintext
+--------------------------------------------------+
|               Application Layer                   |
+------------------------+-----------------------+
                        |
                        v
+----------------------+    +-----------------------+
|   Client Requests     |    |  Network Communication  |
+----------------------+    +-----------------------+
                        ^
                        |
+----------------------+    +-----------------------+
| State Machine        |    |  Raft Consensus Engine  |
+----------------------+    +-----------------------+
                        |
                        v
+----------------------+    +-----------------------+
|   Persistent Storage  |    |   Log Processing       |
+----------------------+    +-----------------------+
```

## Algorithmic & Design Decisions

### Concurrency Model
The concurrency model for `raft-consensus-state-machine` leverages modern C++ features such as thread pools and atomic operations to ensure safe concurrent access to shared state. The Raft algorithm itself is implemented using a state machine that transitions between different states (e.g., Follower, Candidate, Leader) based on the Raft protocol.

### Data Structures
The core data structures include:
- `RaftLog`: A log of entries with metadata for each entry.
- `StateMachine`: The state machine that processes commands from the leader.
- `Snapshot`: Periodic snapshots to reduce the size of logs and improve performance.

### Trade-offs
- **Performance vs. Complexity**: We balance between implementing a highly performant system and keeping the codebase maintainable.
- **Customizability vs. Standardization**: While providing standard Raft functionality, we also offer hooks for custom state machines and log entry types to enable more advanced use cases.

## Installation & Build Instructions

### Prerequisites
- C++17 compiler (g++, clang++)
- CMake 3.10 or higher
- Make

### Building the Project
```sh
git clone https://github.com/alibaba/raft-consensus-state-machine.git
cd raft-consensus-state-machine
mkdir build && cd build
cmake ..
make
```

## CLI Command Recipes

### Running the Raft Consensus Engine
```sh
./bin/raft-consensus-engine --config <path_to_config_file>
```

- **--config**: Path to a JSON configuration file specifying node IDs, election timeouts, heartbeat intervals, etc.

### Running Unit Tests & Benchmarks
```sh
make test
make benchmark
```

## Test Coverage & Benchmark Results

### Test Coverage
The project includes extensive unit tests and integration tests. The current coverage is tracked using `lcov` and visualized with `genhtml`. To generate the report:

```sh
make test_coverage_report
```

This will produce a detailed HTML report in `build/coverage`.

### Benchmark Results
Benchmarks are run using the Google Benchmark framework. Results are logged to `benchmarks/benchmark_results.txt`. Example results might look like this:

```plaintext
benchmark name: AppendEntries
Time (mean ± σ):        123us ±   5us    [User: 98μs, System: 24μs]
```

These benchmarks provide insights into the performance of various Raft operations under different loads.

---

This README provides a comprehensive overview and instructions for `raft-consensus-state-machine`. For further details or contributions, please refer to our [CONTRIBUTING.md](./CONTRIBUTING.md) file.