#include "server.h"
#include <iostream>
#include <algorithm>
Session::Session(
    tcp::socket socket,
    boost::asio::strand<
    boost::asio::io_context::executor_type
    > strand,
    std::vector<std::string>& log_storage
)
    :
    socket_(std::move(socket)),
    strand_(std::move(strand)),
    log_(log_storage)
{
}

void Session::start()
{
    do_read();
}

void Session::do_read()
{
    auto self(shared_from_this());

    socket_.async_read_some(
        boost::asio::buffer(data_, max_length),

        boost::asio::bind_executor(
            strand_,

            [this, self]
            (
                boost::system::error_code ec,
                std::size_t length
                )
            {
                if (!ec)
                {
                    std::string request(data_, length);

                    request.erase(
                        std::remove(
                            request.begin(),
                            request.end(),
                            '\n'
                        ),
                        request.end()
                    );

                    handle_request(request);
                }
                else
                {
                    std::cout
                        << "oshibka chteniya: "
                        << ec.message()
                        << "\n";
                }
            }
        )
    );
}

void Session::handle_request(const std::string& request)
{
    try
    {
        int chislo = std::stoi(request);

        uint64_t factorial = 1;

        for (int i = 2; i <= chislo; ++i)
        {
            factorial *= i;
        }

        std::string response =
            "Factorial: " +
            std::to_string(factorial) +
            "\n";

        boost::asio::post(
            strand_,

            [this, response]()
            {
                log_.push_back(response);

                std::cout
                    << "log: "
                    << response;
            }
        );

        do_write(response);
    }
    catch (std::exception& e)
    {
        std::string error =
            "Incorrect number\n";

        do_write(error);

        std::cout
            << "oshibka obrabotki: "
            << e.what()
            << "\n";
    }
}

void Session::do_write(const std::string& response)
{
    auto self(shared_from_this());

    boost::asio::async_write(
        socket_,
        boost::asio::buffer(response),

        boost::asio::bind_executor(
            strand_,

            [this, self]
            (
                boost::system::error_code ec,
                std::size_t
                )
            {
                if (!ec)
                {
                    do_read();
                }
                else
                {
                    std::cout
                        << "oshibka otpravki: "
                        << ec.message()
                        << "\n";
                }
            }
        )
    );
}

Server::Server(short port, int num_threads)
    :
    acceptor_(
        io_,
        tcp::endpoint(tcp::v4(), port)
    ),

    strand_(io_.get_executor()),

    num_threads_(num_threads)
{
    do_accept();
}

void Server::do_accept()
{
    acceptor_.async_accept(

        [this]
        (
            boost::system::error_code ec,
            tcp::socket socket
            )
        {
            if (!ec)
            {
                std::cout
                    << "klient podklyuchilsya\n";

                auto session =
                    std::make_shared<Session>(
                        std::move(socket),
                        strand_,
                        log_
                    );

                session->start();
            }
            else
            {
                std::cout
                    << "oshibka accept: "
                    << ec.message()
                    << "\n";
            }

            do_accept();
        }
    );
}

void Server::run()
{
    std::cout
        << "server zapushen\n";

    for (int i = 0; i < num_threads_; ++i)
    {
        threads_.emplace_back(

            [this]()
            {
                io_.run();
            }
        );
    }

    for (auto& potok : threads_)
    {
        potok.join();
    }
}