

# Project Scope

## Goal
Build a simulation-first ROS2+C++ robotics project that can be expanded gradually and showcased to non-experts.

## Non-goals (for now)
- No real hardware
- No real tomato detection at the beginning
- No Isaac / heavy simulation stack at the beginning

## Core skills to practice
- ROS2 nodes, topics, params, actions (later)
- Clean C++ structure: packages, libraries, separation of concerns
- Testing:
  - Unit tests (GTest)
  - Integration tests (launch_testing)
- CI (GitHub Actions)
- Docker (reproducible dev/runtime)
- Metrics: latency, frequency, success rate, recovery time (later)

## Architecture (target)
- tomato_perception (C++): publish target poses + markers (fake data first)
- tomato_executor (C++): consume targets and "execute" (fake executor first, MoveIt2 later)
- tomato_core (C++ lib): shared logic (queueing, validation, sorting, etc.)
- tomato_metrics (later): track performance

## “Production-like” expansion plan (later)
- task queue + state machine / behavior tree
- lifecycle nodes, health monitoring, fault injection
- persistence (YAML/JSON)