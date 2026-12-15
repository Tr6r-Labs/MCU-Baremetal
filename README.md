# Overview

This project is built to research and learn how a small RTOS runs concurrent tasks on bare metal. It focuses on:

- **Preemptive priority scheduling** between tasks (PendSV/SysTick)
- **Event-driven, non-blocking logic** within each task
- A **reusable pattern, portable** to other single-core MCUs

# Firmware Architecture

The firmware architecture consists of three regions:
- **Bootloader:** Updates and recovers(OTA) the application
- **Shared Memory:** Stores data shared between the bootloader and application
- **Application:** Runs application tasks and services on Baros

### Flash Memory Partition Layout

![flash_partition](./image/flash_partition.png)

### Application Software Architecture
The application consists of four components:

- **Application Tasks:** Run system services and device logic
- **Task Framework:** Provides a reusable task template for event-driven, non-blocking logic
- **Baros Kernel:** Provides preemptive priority scheduling using SysTick and PendSV
- **Platform:** Provides HAL and drivers for hardware access

![application_software_architecture](./image/application_software_architecture.png)

# Baros Core

Baros is a lightweight RTOS kernel using preemptive priority scheduling, with round-robin scheduling among threads of equal priority


### Core Architecture

- **Baros API:** Provides interfaces for init, thread loading, timer, and critical sections
- **Thread Pool:** Stores thread control blocks (TCBs) and dedicated stacks
- **Scheduler:** Tracks ready threads and selects them by priority
- **Context Switch:** Saves and restores thread context through PendSV

![baros_api](./image/baros_api.png)

![baros_core](./image/baros_core.png)


### Preemptive Scheduling
Baros uses SysTick and PendSV to schedule threads without requiring them to yield explicitly

![baros_preemptive_scheduling_flow](./image/baros_preemptive_scheduling_flow.png)

# Application Task Framework
The task framework provides a reusable structure for event-driven, non-blocking application logic

### Task Class Structure

- **Task:** Defines the task loop, event registration, and event processing
- **TaskSys / TaskLed:** Example tasks extending Task with system and LED behavior
- **task_event_t:** Stores the event ID, timer, mode, and argument
- **Timer:** Tracks when an event is due
- **event_mode_e:** Determines whether an event runs once or repeats periodically

![application_task_class_diagram](./image/application_task_class_diagram.png)

### Task Execution and Event Handling
Each task processes events before polling its logic, then yields the CPU until its next cycle

![task_execution_and_event_handling_flow](./image/task_execution_and_event_handling_flow.png)

### Event Registration and Cross-task Posting
Events can be registered within a task or posted to another task by thread ID

![task_event_registration_and_cross_task_posting_flow](./image/task_event_registration_and_cross_task_posting_flow.png)

