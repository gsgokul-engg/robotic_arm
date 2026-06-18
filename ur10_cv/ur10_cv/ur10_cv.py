#!/usr/bin/env python3

import cv2
import rclpy

from rclpy.node import Node
from sensor_msgs.msg import Image
from cv_bridge import CvBridge, CvBridgeError


class ImageSubscriber(Node):

    def __init__(self):
        super().__init__('image_subscriber')

        self.bridge = CvBridge()

        self.subscription = self.create_subscription(
            Image,
            '/monitor_camera/image_raw', 
            self.image_callback,
            10
        )

        self.get_logger().info('Image Subscriber Started')

    def image_callback(self, msg):
        try:
        
            cv_image = self.bridge.imgmsg_to_cv2(
                msg,
                desired_encoding='bgr8'
            )

         
            cv2.imshow('Camera Feed', cv_image)

            key = cv2.waitKey(1)

      
        except CvBridgeError as e:
            self.get_logger().error(
                f'CvBridge conversion failed: {e}'
            )
        except Exception as e:
            self.get_logger().error(
                f'Unexpected error: {e}'
            )


def main(args=None):
    rclpy.init(args=args)

    node = ImageSubscriber()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        node.get_logger().info('Keyboard Interrupt received')

    finally:
        cv2.destroyAllWindows()
        node.destroy_node()

        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()