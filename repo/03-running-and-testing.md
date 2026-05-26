# Running & Testing Cheatsheet

## Build

```bash
cd ~/virtual_tomato_ws
colcon build --symlink-install
source install/setup.bash
```

## Run perception node
```bash
ros2 run tomato_perception perception_node
```
## RViz2
- Fixed Frame: `world`
- Add -> Marker -> Topic: `/tomato_markers`


## Tests


```bash
cd ~/virtual_tomato_ws
colcon test
colcon test-result --verbose

```


## Useful ROS2 introspection


```bash
ros2 topic list
ros2 topic echo /tomato_target
ros2 topic hz /tomato_markers
ros2 node list

```


## Common pitfalls
- Forgot  `source install/setup.bash`
- Wrong RViz Fixed Frame
- Topic name mismatch











