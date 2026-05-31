#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/msg/string.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <moveit/planning_interface/planning_interface.h>
#include <ur10_interfaces/msg/pose_command.hpp>

using MoveGroupInterface = moveit::planning_interface::MoveGroupInterface;
using String = example_interfaces::msg::String;
using PoseCmd = ur10_interfaces::msg::PoseCommand;
using namespace std::placeholders;

class ARMCommander
{
    public:
        ARMCommander(std::shared_ptr<rclcpp::Node> node)
        {
            node_ = node;
            arm_ = std::make_shared<MoveGroupInterface>(node_,"arm_group");
            gripper_ = std::make_shared<MoveGroupInterface>(node_,"gripper_group");

            arm_->setEndEffectorLink("tool0");
            arm_->setPoseReferenceFrame("base_link");

            arm_->setMaxVelocityScalingFactor(1.0);
            arm_->setMaxAccelerationScalingFactor(1.0);

            gripper_->setMaxAccelerationScalingFactor(1.0);
            gripper_->setMaxVelocityScalingFactor(1.0);


            commander_sub_ = node_->create_subscription<String>("commander_sub",10,std::bind(&ARMCommander::command_callback,this,_1));
            
            pose_sub_ = node->create_subscription<PoseCmd>("pose_cmd",10,std::bind(&ARMCommander::PoseCmdCallback,this,_1));
        }

        void gripperOpen()
        {
            gripper_->setStartStateToCurrentState();
            gripper_->setNamedTarget("gripper_open");
            planAndExecute(gripper_);
        }

        void gripperClose()
        {
            gripper_->setStartStateToCurrentState();
            gripper_->setNamedTarget("gripper_closed");
            planAndExecute(gripper_);
        }

        void goToPoseTarget(double x, double y, double z, double roll, double pitch, double yaw, bool cartesian_path)
        {
            tf2::Quaternion q;
            q.setRPY(roll,pitch,yaw);
            q = q.normalize();
            
            geometry_msgs::msg::PoseStamped target_pose;

            target_pose.header.frame_id = "base_link";
            target_pose.pose.position.x = x;
            target_pose.pose.position.y = y;
            target_pose.pose.position.z = z;
            target_pose.pose.orientation.x = q.getX();
            target_pose.pose.orientation.y = q.getY();
            target_pose.pose.orientation.z = q.getZ();
            target_pose.pose.orientation.w = q.getW();

            arm_->setStartStateToCurrentState();

            if(!cartesian_path){
                bool ok = arm_->setPoseTarget(target_pose);

                if (!ok)
                {
                    RCLCPP_ERROR(node_->get_logger(), "Pose target rejected!");
                    return;
                }
                planAndExecute(arm_);
            }
            else{
                std::vector<geometry_msgs::msg::Pose> waypoints;
                waypoints.push_back(target_pose.pose);

                moveit_msgs::msg::RobotTrajectory trajectory;

                double fraction = arm_->computeCartesianPath(waypoints,0.01,10,trajectory);

                if(fraction == 1)
                {
                    arm_->execute(trajectory);
                }
            }
            
        }


    private:

    
        void planAndExecute(const std::shared_ptr<MoveGroupInterface> &interface)
        {
            MoveGroupInterface::Plan plan;

            bool success = (interface->plan(plan)) == moveit::core::MoveItErrorCode::SUCCESS;

            if(success)
            {
                RCLCPP_INFO(node_->get_logger(), "Executing plan...");
                interface->execute(plan);
            }
            else{
                RCLCPP_WARN(node_->get_logger(), "Planning failed!");
            }
        }

        void command_callback(const String &msg)
        {
            if(msg.data == "open")
            {
                gripperOpen();
            }
            else if(msg.data == "close")
            {
                gripperClose();
            }
        }

        void PoseCmdCallback(const PoseCmd &msg)
        {
            goToPoseTarget(msg.x,msg.y,msg.z,msg.roll,msg.pitch,msg.yaw,msg.cartesian_path);
        }

    std::shared_ptr<rclcpp::Node> node_;
    std::shared_ptr<MoveGroupInterface> arm_;
    std::shared_ptr<MoveGroupInterface> gripper_;
    rclcpp::Subscription<String>::SharedPtr commander_sub_;
    rclcpp::Subscription<PoseCmd>::SharedPtr pose_sub_;
};



int main(int argc, char **argv)
{
    rclcpp::init(argc,argv);
    auto node = std::make_shared<rclcpp::Node>("ur10_commander");
    auto commander = std::make_shared<ARMCommander>(node);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

