# Devlog

## D1 (2026-05-25) — Workspace skeleton + markers + unit tests ✅

### Goal
- Set up ROS2 workspace with C++ packages
- Publish markers in RViz2
- Add unit tests (GTest) and ensure `colcon test` passes

### What I built
- Workspace: `~/virtual_tomato_ws`
- Packages:
  - `tomato_perception`: `perception_node` publishes:
    - `/tomato_markers` (Marker, frame=world)
    - `/tomato_target` (PoseStamped)
  - `tomato_core`: header-only utility `isFinitePose()` + GTest

### Result
- `colcon test-result --verbose`:
  - Summary: 12 tests, 0 errors, 0 failures, 1 skipped ✅
- RViz2 visualization works (red sphere marker visible) ✅
- ROS distro: humble ✅

### Takeaways (engineering)
- Start with a minimal vertical slice that produces visible output
- Separate “pure logic” into a core library to make unit tests easy
- Keep topics and frame_ids explicit early (`world`) to avoid RViz confusion

### Commands learned / used
- Workspace:
  - `mkdir -p ~/virtual_tomato_ws/src`
  - `colcon build --symlink-install`
  - `source install/setup.bash`
- ROS2 package creation:
  - `ros2 pkg create <name> --build-type ament_cmake --dependencies ...`
- Running:
  - `ros2 run tomato_perception perception_node`
  - `rviz2`
- Testing:
  - `colcon test`
  - `colcon test-result --verbose`

### Notes / gotchas
- If RViz shows nothing: check Fixed Frame (`world`) and Marker topic (`/tomato_markers`)
- Remember to source both:
  - `/opt/ros/humble/setup.bash`
  - `install/setup.bash`