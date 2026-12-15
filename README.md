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

<div align="center" style="display: flex; flex-direction: column;">
        <img alt="flash_partition" src="./image/flash_partition.png" />
        <br />
        <b>Figure 1: Flash Memory Partition Layout</b>
</div>

### Application Software Architecture
The application consists of four components:

- **Application Tasks:** Run system services and device logic
- **Task Framework:** Provides a reusable task template for event-driven, non-blocking logic
- **Baros Kernel:** Provides preemptive priority scheduling using SysTick and PendSV
- **Platform:** Provides HAL and drivers for hardware access

<div align="center" style="display: flex; flex-direction: column;">
    <img width="50%"
         alt="application_software_architecture"
         src="./image/application_software_architecture.png" />        
    <br />
    <b>Figure 2: Application Architecture</b>
</div>


# Baros Core

Baros is a lightweight RTOS kernel using preemptive priority scheduling, with round-robin scheduling among threads of equal priority


### Core Architecture

- **Baros API:** Provides interfaces for init, thread loading, timer, and critical sections
- **Thread Pool:** Stores thread control blocks (TCBs) and dedicated stacks
- **Scheduler:** Tracks ready threads and selects them by priority
- **Context Switch:** Saves and restores thread context through PendSV

<div align="center" style="display: flex; flex-direction: column;">
    <img width="60%" alt="baros_api" src="./image/baros_api.png" />
    <br />
    <b>Figure 3: Baros API</b>
</div>
<br />
<br />

<div align="center" style="display: flex; flex-direction: column;">
  <img width="60%" alt="baros_core" src="./image/baros_core.png" />
  <br />
  <b>Figure 4: Baros Core</b>
</div>

### Preemptive Scheduling
Baros uses SysTick and PendSV to schedule threads without requiring them to yield explicitly

<div align="center" style="display: flex; flex-direction: column;">
<img width="85%" alt="baros_preemptive_scheduling_flow" src="./image/baros_preemptive_scheduling_flow.png" />
  <br />
  <b>Figure 5: Preemptive Scheduling Flow</b>
</div>

# Application Task Framework
The task framework provides a reusable structure for event-driven, non-blocking application logic

### Task Class Structure

- **Task:** Defines the task loop, event registration, and event processing
- **TaskSys / TaskLed:** Example tasks extending Task with system and LED behavior
- **task_event_t:** Stores the event ID, timer, mode, and argument
- **Timer:** Tracks when an event is due
- **event_mode_e:** Determines whether an event runs once or repeats periodically

<div align="center" style="display: flex; flex-direction: column;">
  <img width="80%" alt="application_task_class_diagram" src="./image/application_task_class_diagram.png" />
  <br />
  <b>Figure 6: Application Task Class Diagram</b>
</div>

### Task Execution and Event Handling
Each task processes events before polling its logic, then yields the CPU until its next cycle

<div align="center" style="display: flex; flex-direction: column;">
  <img width="75%" alt="task_execution_and_event_handling_flow" src="./image/task_execution_and_event_handling_flow.png" />
  <br />
  <b>Figure 7: Task Execution And Event Handling Flow</b>
</div>

### Event Registration and Cross-task Posting
Events can be registered within a task or posted to another task by thread ID

<div align="center" style="display: flex; flex-direction: column;">
  <img width="75%" alt="task_event_registration_and_cross_task_posting_flow" src="./image/task_event_registration_and_cross_task_posting_flow.png" />
  <br />
  <b>Figure 8: Task Event Registration And Cross Task Posting Flow</b>
</div>

