# Virtual Tomato Workcell

A small simulation-first ROS2 C++ workcell demonstrating event-driven target handling, non-blocking task execution, and automated testing.

The system simulates a perception node generating tomato targets and an executor that validates, queues, and processes those targets sequentially while remaining responsive to incoming ROS2 messages.

## Architecture

    tomato_perception
            |
            |  /tomato_target
            |  geometry_msgs/PoseStamped
            v
    tomato_executor
            |
            +-- validate target (tomato_core)
            +-- FIFO target queue
            +-- IDLE / EXECUTING state
            +-- non-blocking simulated execution
            |
            v
       next target

`tomato_perception` also publishes visualization markers on `/tomato_markers` for RViz2.

## Components

### tomato_perception

Generates simulated tomato target poses and publishes:

- `/tomato_target` as `geometry_msgs/PoseStamped`
- `/tomato_markers` as `visualization_msgs/Marker` for RViz2 visualization

### tomato_executor

Subscribes to target poses and manages their execution.

Incoming targets are validated and stored in a FIFO queue. The executor maintains explicit `IDLE` and `EXECUTING` runtime state and processes one target at a time.

### tomato_core

Contains reusable target-validation logic separated from ROS2 node behavior and covered by unit tests.

## Event-Driven Execution

The executor uses event-driven scheduling instead of periodically polling its queue.

A new target triggers the scheduling logic after it is validated and queued. Execution is simulated using a ROS2 timer rather than a blocking operation, allowing the node to continue receiving targets while another target is being processed.

When execution completes, the completion callback releases the current target and immediately triggers scheduling of the next queued target.

This preserves sequential FIFO execution while keeping ROS2 callbacks responsive.

## Testing and CI

The workspace includes:

- C++ unit tests for reusable core logic
- ROS2 launch and integration tests
- lint and code-quality checks
- whole-system launch validation

GitHub Actions provides continuous integration on Ubuntu 22.04 with ROS2 Humble. On pushes and pull requests, the workflow installs ROS dependencies with `rosdep`, builds the workspace with `colcon`, and runs the test suite automatically.

## Technology

- C++
- ROS2 Humble
- Linux / Ubuntu 22.04
- CMake / ament
- colcon
- Git / GitHub
- GitHub Actions
- RViz2