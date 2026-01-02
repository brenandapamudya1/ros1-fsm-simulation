#include "fsm_robot/fsm_controller.hpp"

using namespace fsm_robot;

FSMController::FSMController(ros::NodeHandle& nh)
{
    nh.param("safe_distance", safe_distance_, 1.0f);

    current_state_ = State::IDLE;

    state_pub_ = nh.advertise<std_msgs::String>("fsm/state", 10);
    sensor_sub_ = nh.subscribe("sensor/distance", 10,
                               &FSMController::sensorCallback, this);

    ROS_INFO("FSM Controller initialized (safe_distance=%.2f)", safe_distance_);
}

void FSMController::sensorCallback(const std_msgs::Float32::ConstPtr& msg)
{
    if (msg->data < safe_distance_)
        current_state_ = State::AVOID;
    else
        current_state_ = State::MOVE;

    publishState();
}

void FSMController::publishState()
{
    std_msgs::String msg;

    switch (current_state_)
    {
        case State::MOVE:  msg.data = "MOVE"; break;
        case State::AVOID: msg.data = "AVOID"; break;
        case State::STOP:  msg.data = "STOP"; break;
        default:           msg.data = "IDLE"; break;
    }

    state_pub_.publish(msg);
    ROS_INFO("FSM State: %s", msg.data.c_str());
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "fsm_node");
    ros::NodeHandle nh("~"); // PRIVATE namespace

    FSMController fsm(nh);
    ros::spin();
    return 0;
}