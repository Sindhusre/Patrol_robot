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
      //call back fucntion for initial pose of teh turtel;
      void pose_callback(const turtelsim::msg::Pose:: Sharedptr msg){
        current_pose=*msg;
        if(!has_initial_pose){
          initial_pose=*msg;
          has_initial_pose=true;
          RCLCPP_INFO( this->get_logger(),"initial pose o f teh tuirtel are x: %.2f, y: %.2f, theta: %.2f",
          initial_pose.x,initial_pose.y,initial_pose.theta);
      }
      }}
  private:
   rclcpp::service<patrol_bot::srv::Bignode>service_server;
    void handle_request(const std::shared_ptr<patrol_bot::srv::Reset::Request> request,const std::shared_ptr<patrol_bot::srv::Reset::Response>response){
          //i have to send my data to teh action server 

    }
    void execute (const std::shared_ptr<GoalHandle>goal_handle,const turtlesim_msgs::msg::pose & msg){
      const auto goal= goal_handle->get_goal();
      auto feedback =std::make_shared<Distance::Feedback>();
      auto result =std::make_shared<Distance::Result>();

      double dx=goal.x-current_pose.x;
      double dy=goal.y-current_pose.y;
      double s=std::sqrt(dx*dx+dy*dy);
      double angle=std::atan(dy,dx);
      rclcpp::Rate loop_rate(10);   
       while(distance_cover>0.1 && rclpp::OK()){

      double  X=goal.x-msg.x;
      double Y=goal.y-msg.y;
      double t=std::sqrt( X*X+Y*Y);
    
    //feedbackj tsht sis distance covered by teh turtele till now
    feedback->distance_cover=(s-t);
    goal_handle->publish_feedback(feedback);
    RCLCPP_INFO(this->logger(),"teh goal position is %.2f,%.2f, and teh current ditsnce coverd is %.2f",goal->x,goal->y,feedback->distance_cover);
    // final result block
    if(rclcpp::OK()){
      reuslt->status =true;
      result->distance  =s;
      goal_handle->succeed(result);
      RCLCPP_INFO(this->get_logger(),"tehj final result is %.2f",s);
    }}
    loop_rate.sleep();


    }

    turtelsim::msg::Pose current_pose;
    turtelsim::msg::Pose initial_pose;
    bool has_initial_pose=false;

}; 
int main (int argc,  char **argv){}
