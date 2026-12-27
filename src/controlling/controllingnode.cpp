#include<memory>
#include<functional>
#include<chrono>
#include "rclcpp/rclcpp.hpp"
#include "patrol_bot/srv/reset.srv"
#include "patrol_bot/action/distance.hpp"
#include "turtlesim_msgs/msg/pose.hpp"
#include<cmath>

class Bignode: rclcpp::Node {
  public:
      Bignode():Node("main_node"){
        service_server= this->create_service<patrol_bot::srv::Bignode>("/reset",std::bind(&Bignode::handle_request,this,std::placeholder_1,std::placeholder_2));
        RCLCPP_INFO(this->get_logger(),"teh resetting teh position has done");
        action_server=rclcpp_action::create_service<patrol_bot::action::Distance>(this,"setpoint",[this](const rclcpp_action::GoalUUID &,std::shared_ptr<const Distance::Goal>goal));
        pose_sub=this->create_subscription<turtlesim_msgs::msg::pose>("/turtle1/pose",10,[this](const turtlesim_msgs::msg::Pose & msg){
          this->pose_callback(msg);
        });
      }
  private:
   rclcpp::service<patrol_bot::srv::Bignode>service_server;
    void handle_request(const std::shared_ptr<patrol_bot::srv::Reset::Request> request,const std::shared_ptr<patrol_bot::srv::Reset::Response>response){
          //i have to send my data to teh action server 

    }
    void execute (const std::shared_ptr<GoalHandle>goal_handle,const turtlesim_msgs::msg::pose & msg){
      const auto goal= goal_handle->get_goal();
      auto feedback =std::make_shared<Distance::Feedback>();
      auto result =std::make_shared<Distance::Result>();
      double dx=goal.x-msg.x;
      double dy=goal.y-msg.y;
      double s=std::sqrt(dx*dx+dy*dy);
      double angle=std::atan(dy,dx);
    }

}; 
int main (int argc,  char **argv){}