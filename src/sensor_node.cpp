#include <ros/ros.h>
#include <std_msgs/Float32.h>
#include <cstdlib>

int main(int argc, char** argv)
{
    ros::init(argc, argv, "sensor_node");
    ros::NodeHandle nh;

    ros::Publisher pub =
        nh.advertise<std_msgs::Float32>("sensor/distance", 10);

    ros::Rate rate(2);

    while (ros::ok())
    {
        std_msgs::Float32 msg;
        msg.data = 0.3f + static_cast<float>(rand()) / RAND_MAX * 2.0f;

        pub.publish(msg);
        ROS_INFO("Sensor distance: %.2f m", msg.data);

        rate.sleep();
    }
    return 0;
}
