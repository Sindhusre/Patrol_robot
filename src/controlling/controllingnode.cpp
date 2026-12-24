#include<memory>
#include<functional>
#include "rclcpp/rclcpp.hpp"
#include "patrol_bot/srv/reset.srv"

class Bignode: rclcpp::Node {
  public:
      Bignode():Node("main_node"){
        service_server= this->create_service<patrol_bot::srv::Bignode>("/reset",std::bind(&Bignode::handle_request,this,std::placeholder_1,std::placeholder_2));
        RCLCPP_INFO(this->get_logger(),"teh resetting teh position has done");

      }
  private:
   rclcpp::service<patrol_bot::srv::Bignode>service_server;
    void handle_request(const std::shared_ptr<patrol_bot::srv::Reset::Request> request,const std::shared_ptr<patrol_bot::srv::Reset::Response>response){
          //i have to send my data to teh action server 

    }

}; 
int main (int argc,  char **argv){}