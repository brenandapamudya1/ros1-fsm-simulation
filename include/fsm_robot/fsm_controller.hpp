#pragma once

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Float32.h>
#include "fsm_robot/states.hpp"

namespace fsm_robot
{
    class FSMController
    {
    public:
        FSMController(ros::NodeHandle& nh);

    private:
        void sensorCallback(const std_msgs::Float32::ConstPtr& msg);
        void publishState();

        State current_state_;
        float safe_distance_;

        ros::Publisher state_pub_;
        ros::Subscriber sensor_sub_;
    };
}
