# monitoring-system

**A modular, multi-user Linux system monitoring and process management tool written in C.**

monitoring-system is an open-source system monitoring application designed to collect, process, and expose real-time information about Linux system resources and running processes.

The project aims to provide a centralized monitoring architecture accessible through both a command-line interface (CLI) and a graphical user interface (GUI), while allowing multiple local users to consult system information and perform authorized process management operations.

---

## Table of Contents

- [Overview](#overview)
- [Objectives](#objectives)
- [Features](#features)
- [Architecture](#architecture)
- [Technology Stack](#technology-stack)
- [Project Structure](#project-structure)
- [Building the Project](#building-the-project)
- [Testing](#testing)
- [Security](#security)
- [Development Roadmap](#development-roadmap)
- [Future Perspectives](#future-perspectives)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

monitoring-system is designed around a centralized daemon responsible for collecting and processing system information.

Rather than allowing each interface to independently access system resources, monitoring-system uses a client-server architecture:

- The daemon continuously collects system metrics.
- The metrics engine processes collected information.
- The IPC subsystem handles communication between the daemon and connected clients.
- The CLI and GUI retrieve information from the daemon.
- The process management subsystem handles authorized operations on running processes.

This architecture provides a common source of information for all connected clients and establishes a foundation for future extensibility.

The initial implementation targets a single Linux machine with multiple local users.

---

## Objectives

The main objectives of monitoring-system are:

1. **System observability:** provide accurate and continuously updated information about system resource utilization.
2. **Process monitoring:** expose detailed information about running processes.
3. **Process administration:** allow authorized users to manage processes through controlled operations.
4. **Multi-user access:** support multiple simultaneous clients.
5. **Modularity:** separate collection, processing, communication, security, and presentation responsibilities.
6. **Extensibility:** establish an architecture that can eventually support monitoring multiple Linux machines.

---

## Features

The following features define the project's functional scope. Their implementation will progress incrementally.

### System Monitoring

| Resource     | Monitoring information                           |
| ------------ | ------------------------------------------------ |
| CPU          | Global CPU utilization                           |
| CPU cores    | Individual logical-core utilization              |
| Memory       | Total, used, available, and free RAM             |
| Swap         | Total and used swap memory                       |
| Load average | System load over 1, 5, and 15 minutes            |
| Uptime       | System running time                              |
| Disk         | Storage capacity and utilization                 |
| Network      | Network interfaces and traffic statistics        |
| Temperature  | Hardware temperature information, when available |

### Process Monitoring

monitoring-system aims to provide detailed information about running processes:

- Process ID (PID)
- Parent Process ID (PPID)
- Process name
- Process owner
- CPU utilization
- Memory utilization
- Process state
- Execution time

CPU utilization will be calculated by comparing successive measurements rather than relying on a single instantaneous reading.

### Process Management

The process management subsystem will provide controlled operations such as:

- Sending `SIGTERM` to request process termination.
- Sending `SIGKILL` when forced termination is necessary.
- Checking permissions before executing administrative operations.
- Reporting operation results to the requesting client.

Process observation and process administration are deliberately separated into different modules.

### Multiple Interfaces

monitoring-system is intended to provide two complementary interfaces:

**Command-Line Interface (CLI)**

A lightweight interface for users who prefer terminal-based monitoring and administration.

**Graphical User Interface (GUI)**

A graphical dashboard designed to display system metrics, process information, and administrative controls.

Both interfaces will communicate with the same daemon and consume the same centralized metrics.

---

## Architecture

monitoring-system follows a modular, daemon-based client-server architecture.

### General Architecture

```text
                 monitoring-system
                       |
          +------------+------------+
          |                         |
      CLI Client                GUI Client
          |                         |
          +------------+------------+
                       |
                IPC Communication
                 (Unix Socket)
                       |
              +----------------+
              |     DAEMON     |
              +----------------+
                       |
        +--------------+--------------+
        |              |              |
   Collector       Metrics         Client
    Engine         Engine          Manager
        |              |              |
        +--------------+--------------+
                       |
               Shared Metrics
                       |
        +--------------+--------------+
        |              |              |
      CPU            RAM           Processes
        |              |              |
      /proc          /proc         /proc
                                  /sys
```

### Daemon

The daemon is the central component of monitoring-system.

Its responsibilities include:

- Initializing the monitoring system.
- Coordinating the collection and processing subsystems.
- Managing client connections.
- Maintaining shared system metrics.
- Coordinating shutdown procedures.

### Collector Engine

The collector engine coordinates the different system collectors.

It retrieves information from Linux kernel interfaces, primarily `/proc` and `/sys`.

The initial implementation will use periodic collection, with a configurable sampling interval.

### Metrics Engine

The metrics engine processes raw measurements and derives useful indicators.

For example, CPU utilization requires comparing two successive readings of CPU time counters.

The same principle applies to process CPU utilization.

### IPC Subsystem

Inter-process communication (IPC) enables the CLI and GUI to communicate with the daemon.

The initial implementation will use Unix Domain Sockets (`AF_UNIX`).

This approach allows local processes to exchange structured requests and responses without relying on a network connection.

### Process Manager

The process manager handles administrative operations on running processes.

It remains independent of the process collector, which is responsible only for observing process information.

### Security Subsystem

The security subsystem is responsible for authentication and authorization.

It will use operating-system mechanisms to identify clients and determine which operations they are allowed to perform.

The architecture will rely on mechanisms such as `SO_PEERCRED` to retrieve the credentials of processes connected through Unix Domain Sockets.

---

## Concurrency Model

monitoring-system is designed to use POSIX threads (`pthreads`) to perform its operations concurrently.

The initial threading model separates the following responsibilities:

| Thread or subsystem | Responsibility                                 |
| ------------------- | ---------------------------------------------- |
| Main thread         | Initialization, orchestration, and shutdown    |
| Collector thread    | Periodic system information collection         |
| Metrics thread      | Processing and calculation of metrics          |
| IPC subsystem       | Client connection and communication management |
| Worker threads      | Handling client requests                       |

Shared metrics will be protected using appropriate synchronization mechanisms, such as mutexes and read-write locks.

This approach is intended to allow multiple clients to read monitoring information concurrently while the daemon updates collected data.

---

## Technology Stack

| Technology          | Purpose                              |
| ------------------- | ------------------------------------ |
| C17                 | Main application language            |
| C++17               | Graphical interface integration      |
| CMake               | Build system                         |
| POSIX Threads       | Concurrent execution                 |
| Unix Domain Sockets | Local inter-process communication    |
| Linux `/proc`       | Process and system information       |
| Linux `/sys`        | Hardware and system information      |
| SDL3                | GUI window and rendering integration |
| Dear ImGui          | Immediate-mode graphical interface   |
| CTest               | Test orchestration                   |
| CMocka              | C unit testing                       |
| Git                 | Version control                      |

The application core is developed in C.

Dear ImGui is written in C++, so the graphical interface will use a thin C++ integration layer that communicates with the C core through a well-defined API.

This separation keeps the monitoring engine independent of the graphical implementation.

---

## Project Structure

The project is organized into modules according to their responsibilities.

```text
monitoring-system/
│
├── CMakeLists.txt
├── LICENSE
├── README.md
├── .gitignore
│
├── third_party/
│   ├── SDL/
│   └── imgui/
│
├── docs/
│   ├── architecture.md
│   ├── specifications.md
│   └── technical.md
│
├── include/
│   └── linux_monitor/
│       ├── collectors/
│       ├── core/
│       ├── daemon/
│       ├── engine/
│       ├── ipc/
│       ├── process_manager/
│       ├── security/
│       └── storage/
│
├── src/
│   ├── daemon/
│   ├── cli/
│   ├── gui/
│   ├── collectors/
│   ├── core/
│   ├── engine/
│   ├── ipc/
│   ├── process_manager/
│   ├── security/
│   └── storage/
│
└── tests/
    ├── unit/
    │   ├── collectors/
    │   ├── core/
    │   ├── engine/
    │   ├── security/
    │   └── process_manager/
    │
    ├── integration/
    └── system/
```

### Module Responsibilities

| Module             | Responsibility                                |
| ------------------ | --------------------------------------------- |
| `collectors/`      | Retrieve raw system information               |
| `core/`            | Monitoring logic, metrics, and scheduling     |
| `daemon/`          | Central application orchestration             |
| `engine/`          | Coordinate collection and metrics processing  |
| `ipc/`             | Client connections and communication protocol |
| `process_manager/` | Process administration                        |
| `security/`        | Authentication and authorization              |
| `storage/`         | Persistent data storage                       |
| `cli/`             | Command-line interface                        |
| `gui/`             | Graphical interface                           |

The `include/linux_monitor/` directory contains the public headers exposed by the application modules.

---

## Building the Project

### Requirements

The initial development environment requires:

- A Linux operating system.
- CMake 3.25 or later.
- A C compiler supporting C17.
- A C++ compiler supporting C++17.
- POSIX Threads support.
- Git.

SDL3 and Dear ImGui are required when building the graphical interface.

### Clone the Repository

Clone the project and its dependencies:

```bash
git clone --recurse-submodules REPOSITORY_URL
cd monitoring-system
```

If the repository has already been cloned without its submodules:

```bash
git submodule update --init --recursive
```

### Configure the Project

Create a separate build directory:

```bash
cmake -S . -B build
```

### Compile

```bash
cmake --build build -j$(nproc)
```

### Build with the Graphical Interface

Once the GUI implementation and its dependencies are available:

```bash
cmake -S . -B build -DLINUX_MONITOR_BUILD_GUI=ON
cmake --build build -j$(nproc)
```

### Build Configuration

The project provides configurable build options:

| Option                          | Default | Description                   |
| ------------------------------- | ------- | ----------------------------- |
| `LINUX_MONITOR_BUILD_GUI`       | `OFF`   | Build the graphical interface |
| `BUILD_TESTING`                 | `ON`    | Enable test configuration     |
| `LINUX_MONITOR_ENABLE_WARNINGS` | `ON`    | Enable compiler warnings      |

---

## Testing

Testing is an essential part of the development process.

monitoring-system will use a layered testing strategy.

### Unit Tests

Unit tests validate individual modules independently.

Examples:

- CPU information parsing.
- Memory information extraction.
- Process information parsing.
- Metrics calculations.
- Scheduler behavior.
- Authentication and authorization.
- Process control operations.

### Integration Tests

Integration tests validate interactions between multiple modules.

Examples:

- Collector-to-metrics pipeline.
- IPC communication.
- Client connection management.
- Authentication flow.
- Metrics distribution between clients.

### System Tests

System tests validate the behavior of the complete application.

Examples:

- Daemon startup and shutdown.
- Multiple simultaneous clients.
- Resource monitoring.
- Process administration.
- Multi-user access control.

CTest will coordinate test execution, while CMocka will be used for C unit testing.

Additional development tools may include AddressSanitizer, ThreadSanitizer, and Valgrind.

---

## Security

Security is a fundamental architectural requirement.

monitoring-system will follow the principle of least privilege.

The daemon must not blindly execute client requests or expose unrestricted administrative capabilities.

The security model will include:

- Identification of connected clients.
- Verification of user credentials.
- Authorization checks before sensitive operations.
- Controlled process signal delivery.
- Appropriate permissions on the Unix Domain Socket.
- Separation between monitoring privileges and administrative privileges.

Administrative operations must be explicitly authorized.

The objective is to provide useful process management capabilities without unnecessarily exposing the system to privilege escalation or unauthorized operations.

---

## Development Roadmap

Development will progress through clearly defined stages.

- [x] **Phase 1 — Project foundation**

  - [x] Establish the project structure.
  - [x] Configure CMake.
  - [x] Define public interfaces and module boundaries.
  - [x] Establish the testing infrastructure.

- [x] **Phase 2 — System collectors**

  - [x] Implement CPU collection.
  - [x] Implement memory and swap collection.
  - [x] Implement process information collection.
  - [x] Implement system uptime and load average collection.

- [ ] **Phase 3 — Metrics engine**

  - [x] Implement CPU utilization calculations.
  - [x] Implement per-core utilization.
  - [x] Implement process CPU utilization.
  - [ ] Introduce shared metrics and synchronization.

- [ ] **Phase 4 — Daemon**

  - [ ] Implement daemon initialization.
  - [ ] Implement periodic collection.
  - [ ] Integrate the metrics engine.
  - [ ] Implement controlled shutdown.

- [ ] **Phase 5 — IPC communication**

  - [ ] Implement Unix Domain Sockets.
  - [ ] Define the communication protocol.
  - [ ] Implement client connection management.
  - [ ] Support multiple simultaneous clients.

- [ ] **Phase 6 — Security and process management**

  - [ ] Implement client identification.
  - [ ] Implement authorization mechanisms.
  - [ ] Implement controlled process termination.
  - [ ] Validate permissions and administrative operations.

- [ ] **Phase 7 — CLI**

  - [ ] Implement daemon communication.
  - [ ] Display system metrics.
  - [ ] Display process information.
  - [ ] Provide authorized process management commands.

- [ ] **Phase 8 — GUI**

  - [ ] Integrate SDL3.
  - [ ] Integrate Dear ImGui.
  - [ ] Implement the monitoring dashboard.
  - [ ] Display system and process information.
  - [ ] Integrate process administration controls.

- [ ] **Phase 9 — Extended monitoring**

  - [ ] Add disk monitoring.
  - [ ] Add network monitoring.
  - [ ] Add temperature monitoring.
  - [ ] Improve performance and reliability.

---

## Future Perspectives

The initial architecture targets one Linux machine with multiple local users.

However, monitoring-system is designed with future extensibility in mind.

Potential future developments include:

- Monitoring multiple Linux machines.
- Remote client-server communication.
- Historical metrics and performance analysis.
- Persistent monitoring data through SQLite.
- Configurable monitoring intervals.
- Advanced process analysis.
- Resource usage alerts.
- Performance optimization for large numbers of processes and connected clients.

These extensions will be considered as the core architecture matures.

---

## Contributing

Contributions, suggestions, and technical discussions are welcome.

Changes should respect the project's modular architecture and coding conventions.

All contributions should be accompanied by appropriate tests whenever possible.

---

## License

monitoring-system is distributed under the license specified in the `LICENSE` file.

See that file for the applicable terms and conditions.
