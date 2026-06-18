#!/usr/bin/env python3

import rclpy
from rclpy.node import Node

from gazebo_msgs.srv import SpawnEntity
from geometry_msgs.msg import Pose


class Spawner(Node):

    def __init__(self):
        super().__init__("item_spawner")

        self.spawn_cli = self.create_client(
            SpawnEntity,
            "/spawn_entity"
        )

        while not self.spawn_cli.wait_for_service(timeout_sec=1.0):
            self.get_logger().info("Waiting for spawn service...")

        self.spawn_item()

    def spawn_item(self):

        sdf_path = "/home/gokul/ur10/src/ur10_description/models/box.sdf"

        with open(sdf_path, "r") as f:
            sdf_content = f.read()

        request = SpawnEntity.Request()

        request.name = "box_1"
        request.xml = sdf_content
        request.robot_namespace = ""

        pose = Pose()
        pose.position.x = 0.0
        pose.position.y = 1.0
        pose.position.z = 1.2

        request.initial_pose = pose
        request.reference_frame = "world"

        future = self.spawn_cli.call_async(request)

        rclpy.spin_until_future_complete(self, future)

        if future.result() is not None:
            self.get_logger().info(
                f"Spawn result: {future.result().status_message}"
            )
        else:
            self.get_logger().error("Failed to spawn entity")


def main(args=None):
    rclpy.init(args=args)

    node = Spawner()

    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()