#pragma once
#include <boost/asio.h>
#include <string>
using boost::asio::ip::tcp;

class Client
{
public:
    Client(
        const std::string& host,
        short port
    );

    void run();

private:
    boost::asio::io_context io_;

    tcp::socket socket_;

    tcp::resolver resolver_;

    std::string host_;

    short port_;
};