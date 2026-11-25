#include "C:\Users\user\Desktop\cpp-httplib-0.67.0\httplib.h"
using namespace httplib;

int main()
{
    httplib::Server svr;

    svr.Post("/signup", [](const httplib::Request& req, httplib::Response& res)
        {
            std::cout << "받은 body: " << req.body << std::endl;

            if (req.has_param("id") && req.has_param("pw"))
            {
                std::string id = req.get_param_value("id");
                std::string pw = req.get_param_value("pw");
                std::cout << "id = " << id << ", pw = " << pw << std::endl;
            }

            res.set_content("signup ok", "text/plain");
        });

    std::cout << "서버 시작: 8080 포트 대기 중..." << std::endl;
    svr.listen("0.0.0.0", 8080);
}