#pragma once
#include <boost/asio.h>
#include <vector>
#include <thread>
#include <memory>
#include <string>

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session>
{
public:
    Session(
        tcp::socket socket,
        boost::asio::strand<
        boost::asio::io_context::executor_type
        > strand,
        std::vector<std::string>& log_storage
    );

    void start();

private:
    void do_read();
    void handle_request(const std::string& request);
    void do_write(const std::string& response);

    tcp::socket socket_;

    boost::asio::strand<
        boost::asio::io_context::executor_type
    > strand_;

    enum { max_length = 1024 };

    char data_[max_length];

    std::vector<std::string>& log_;
};

class Server
{
public:
    Server(short port, int num_threads);

    void run();

private:
    void do_accept();

    boost::asio::io_context io_;

    tcp::acceptor acceptor_;

    boost::asio::strand<
        boost::asio::io_context::executor_type
    > strand_;

    std::vector<std::thread> threads_;

    std::vector<std::string> log_;

    int num_threads_;
};