from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    namespace = LaunchConfiguration("namespace")

    return LaunchDescription(
        [
            DeclareLaunchArgument("namespace", default_value="sensor_a"),
            Node(
                package="training_params",
                executable="sensor_node",
                name="sensor",
                namespace=namespace,
                output="screen",
                # TODO(task-02): 从这里传入参数（sensor_id / publish_rate_hz / alarm_threshold）。
                parameters=[{
                	"sensor_id": "sensor_a",
                	"publish_rate_hz": 2.0,
                	"alarm_threshold": 30.0
                }]
            ),
            # TODO(task-02): 再加一份实例，namespace=sensor_b，参数与 sensor_a 不同。
            Node(
            	package="training_params",
            	executable="sensor_node",
            	name="sensor",
            	namespace="sensor_b",
            	output="screen",
            	parameters=[{
                	"sensor_id": "sensor_b",
                	"publish_rate_hz": 5.0,
                	"alarm_threshold": 28.0
                }]
            ),
        ]
    )
