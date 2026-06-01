#include "client.h"
#include <iostream>

Client::Client(
    const std::string& host,
    short port
)
    :
    socket_(io_),
    resolver_(io_),
    host_(host),
    port_(port)
{
}

void Client::run()
{
    try
    {
        auto endpoints =
            resolver_.resolve(
                host_,
                std::to_string(port_)
            );

        boost::asio::connect(
            socket_,
            endpoints
        );

        std::cout
            << "podklyucheno k serveru\n";

        while (true)
        {
            std::cout
                << "vvedite chislo: ";

            std::string request;

            std::getline(
                std::cin,
                request
            );

            request += "\n";

            boost::asio::write(
                socket_,
                boost::asio::buffer(request)
            );

            boost::asio::streambuf buffer;

            boost::asio::read_until(
                socket_,
                buffer,
                '\n'
            );

            std::istream input(&buffer);

            std::string response;

            std::getline(input, response);

            std::cout
                << "server: "
                << response
                << "\n";
        }
    }
    catch (std::exception& e)
    {
        std::cout
            << "oshibka klienta: "
            << e.what()
            << "\n";
    }
}