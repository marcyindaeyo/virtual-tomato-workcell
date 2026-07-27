# Virtual Tomato Workcell (ROS2 + C++)

A simulation-first robotics project to practice:
- ROS2 (Humble) node architecture
- C++ engineering habits
- testing (unit + integration)
- CI and (later) Docker reproducibility
- future: MoveIt2 manipulation + resilient task execution

## Demo (current)
- `tomato_perception/perception_node` publishes:
  - `/tomato_markers` (visualization_msgs/Marker)
  - `/tomato_target` (geometry_msgs/PoseStamped)

You can visualize markers in RViz2.

## Build
```bash
cd ~/virtual_tomato_ws
colcon build --symlink-install
source install/setup.bash
```

## Run
```bash
ros2 run tomato_perception perception_node
```

## RViz2
- Fixed Frame: `world`
- Add -> Marker -> Topic: `/tomato_markers`

## Roadmap
See `repo/01-roadmap-2weeks.md`.


