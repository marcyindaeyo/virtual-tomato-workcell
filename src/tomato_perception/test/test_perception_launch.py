import threading
import unittest

import launch
import launch_ros
import launch_testing
import pytest

import rclpy
from rclpy.executors import SingleThreadedExecutor
from visualization_msgs.msg import Marker


@pytest.mark.launch_test
def generate_test_description():
    perception = launch_ros.actions.Node(
        package='tomato_perception',
        executable='perception_node',
        name='perception_node',
        output='screen',
    )

    return (
        launch.LaunchDescription([
            perception,
            launch_testing.actions.ReadyToTest(),
        ]),
        {
            'perception': perception,
        }
    )


class TestTomatoMarkers(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        rclpy.init()
        cls._node = rclpy.create_node('test_tomato_markers_node')
        cls._executor = SingleThreadedExecutor()
        cls._executor.add_node(cls._node)

        cls._event = threading.Event()
        cls._msg_count = 0

        def cb(msg: Marker):
            cls._msg_count += 1
            cls._event.set()

        cls._sub = cls._node.create_subscription(Marker, 'tomato_markers', cb, 10)

        cls._spin_thread = threading.Thread(target=cls._executor.spin, daemon=True)
        cls._spin_thread.start()

    @classmethod
    def tearDownClass(cls):
        cls._executor.shutdown()
        cls._node.destroy_node()
        rclpy.shutdown()

    def test_marker_received_within_3s(self):
        ok = self._event.wait(timeout=3.0)
        self.assertTrue(ok, 'Did not receive /tomato_markers within 3 seconds')
        self.assertGreaterEqual(self._msg_count, 1)
