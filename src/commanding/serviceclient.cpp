#include<memory>
#include "rclcpp/rclcpp.hpp"
#include "patrol_bot/srv/reset.hpp"
#include<functional>

class mynode:public rclcpp::Node 
{
  public:
  mynode():Node("my_reset_node"){

    service_client= this->create_client<patrol_bot::srv::Reset>("/reset");}
    void sendrequest(float64 a ,float64 b,float64 c){
        while (!service_client.waitForExistence(ros::Duration(1.0)))
        {
            if (!ros::ok())
            {
                ROS_ERROR("Interruped while waiting for the server.");
                return;
            }
            ROS_INFO(this->get_logger(),"waiting of the service ");
        }

        std::shared_ptr<patrol_bot::srv::mynode::Request> request= std::make_shared<patrol_bot::srv::mynode::Request>();
        request->a=a;
        request->b=b;
        request->c=c;

        service_client->async_send_request(request,
            std::bind(&mynode::CallBack,this, std::placeholder::_1));

    }


  

  private:
  std::shared_ptr<patrol_bot::srv::Reset> service_client=std::make_shared<patrol_bot::srv::Reset>();
  
   void CallBack( std::shared_future<std::shared_ptr<patrol_bot::srv::mynode_Response_<std::allocator<void>>>> future){
    std::shared_ptr<patrol_bot::srv::mynode::Response> response=future.get();
    RCLCPP_INFO(this->get_logger(),"teh reset position is :%ld ",response->status)
   }


};
 int main(int argc,char **argv){

    rclcpp::init(argc,argv);
    std::shared_ptr<mynode>node=make_shared<mynode>();
    float64 X,Y,Z;
    std::cout<<"enetr the reset position value"<<std::endl;
    std::cin>>X,Y,Z;
    node->sendrequest(X,Y,Z);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;

 }