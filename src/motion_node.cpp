#include <ros/ros.h>
#include <std_msgs/String.h>
#include <geometry_msgs/Twist.h>

ros::Publisher cmd_pub;

void stateCallback(const std_msgs::String::ConstPtr& msg)
{
    geometry_msgs::Twist cmd;

    if (msg->data == "MOVE")
    {
        cmd.linear.x = 0.5;
    }
    else if (msg->data == "AVOID")
    {
        cmd.angular.z = 1.0;
    }
    else
    {
        cmd.linear.x = 0.0;
        cmd.angular.z = 0.0;
    }

    cmd_pub.publish(cmd);
    ROS_INFO("Motion command from state: %s", msg->data.c_str());
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "motion_node");
    ros::NodeHandle nh;

    cmd_pub = nh.advertise<geometry_msgs::Twist>("cmd_vel", 10);
    ros::Subscriber sub =
        nh.subscribe("fsm/state", 10, stateCallback);

    ros::spin();
    return 0;
}
