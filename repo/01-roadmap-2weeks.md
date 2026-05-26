# 2-Week Roadmap (Humble, local dev)

Legend: ⬜ todo / ✅ done / 🟨 in progress

## Week 1
### Milestone W1-M1: Project skeleton + markers + unit tests ✅
- ✅ workspace created
- ✅ tomato_perception publishes markers + PoseStamped
- ✅ tomato_core has at least 1 unit test (GTest)
- ✅ `colcon test` passes

### Milestone W1-M2: Launch + integration test + CI ⬜
- ⬜ add `ros2 launch tomato_perception perception.launch.py`
- ⬜ add `launch_testing` integration test (must receive marker within N seconds)
- ⬜ GitHub Actions CI runs build + test on push/PR

### Milestone W1-M3: Dataflow “perception -> executor” (fake executor) ⬜
- ⬜ executor subscribes to `/tomato_target`
- ⬜ maintains a simple queue
- ⬜ publishes `current_target` marker
- ⬜ basic metrics printed (targets received, queue length, target switch time)

## Week 2
### Milestone W2-M1: MoveIt2 “first motion” ⬜
- ⬜ MoveIt2 minimal C++ example runs in RViz2
- ⬜ executor can call MoveGroupInterface to move to a fixed pose (no target queue yet)

### Milestone W2-M2: Targets -> MoveIt2 execution ⬜
- ⬜ executor consumes target queue and plans/executed sequentially
- ⬜ capture metrics: plan time, execution time, success rate

### Milestone W2-M3: Resilience skeleton (minimal) ⬜
- ⬜ add a simple state machine: Idle -> Execute -> Recover
- ⬜ failure injection: invalid target, timeout
- ⬜ behavior: retry N times, then skip

Optional (if time):
- ⬜ Dockerfile builds workspace and can run perception/executor