#include<memory>
#include<functional>
#include<chrono>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "patrol_bot/action/distance.hpp"

class distanceActionClient :public rclcpp::Node{
public:
    explicit distanceActionClient(const rclcpp::NodeOption &options= rclcpp::NodeOption()):Node("set_point",options){
    client_=this->rclcpp_action::create_client<patrol_bot::action::Distance>(this,"setpoint");
    this->timer=this->create_wall_timer(std::chrono::seconds(1),std::bind(&distanceActionClient::send_order,this));}
     

    void send_order(){

        timer-> cancel();

        if(!client_->wait_for_action_serve(std::chrono::seconds(5))){
            RCLCPP_ERROR(this->get_logger(), " bignode server not available.");
             rclcpp::shutdown();
              return;
        }
        auto goal_msg=Distance::Goal();
        std::cout::"enter the points"::std::endl;
        std::cin>>goal_msg.x;
        std::cin>>goal_msg.y;
        std::cin>>goal_msg.z;

        RCLCPP_INFO(this->get_logger(),
        "teh points is %f,%f,%f",goal_msg.x,goal_msg.y,goal_msg.z);
        auto send_goal_options =
      rclcpp_action::Client<Distance>::SendGoalOptions();

    send_goal_options.goal_response_callback =
      std::bind(&distanceActionClient::goal_response_callback, this, _1);

    send_goal_options.feedback_callback =
      std::bind(distanceActionClient::feedback_callback, this, _1, _2);

    send_goal_options.result_callback =
      std::bind(distanceActionClient::result_callback, this, _1);

    client_->async_send_goal(goal_msg, send_goal_options);
  }
          
   

    

     



private:
 rclcpp_action::Client<patrol_bot::action::Distance>::sharedptr client_;
 rclcpp::TimerBase::Sharedptr timer;

  void goal_response_callback(
    const distanceActionClient::SharedPtr & goal_handle)
  {
    if (!goal_handle) {
    RCLCPP_ERROR(this->get_logger(), "Goal was rejected by server");
    } else {
      RCLCPP_INFO(this->get_logger(), "Goal accepted by server, waiting for result");
    }
  }

  void feedback_callback(
    GoalHandleDistance::SharedPtr,
     const std::shared_ptr<const Distance::Feedback> feedback)
  {
    RCLCPP_INFO(
      this->get_logger(),
      "Distance covered: %.1f%%",
      feedback->distance_cover);
  }
  void result_callback(
    const GoalHandleDistance::WrappedResult & result)
  {
    switch (result.code) {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(
        this->get_logger(),
          "Done! " );
        std::cout<<"the results are "<<result.distance <<"and teh status is "<<result.status<<std::endl;
          
        break;
      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(this->get_logger(), "Goal was aborted");
        break;
      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_ERROR(this->get_logger(), "Goal was canceled");
        break;
      default:
        RCLCPP_ERROR(this->get_logger(), "Unknown result code");
        break;
    }
    rclcpp::shutdown();
  }





};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto sindhu=std::make_shared<distanceActionClient();
    rclcpp::spin(sindhu);
    rclcpp::shutdown();
    return 0;
}