#include "server.h"
#include "client.h"
#include <iostream>
#include <clocale>
int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "Russian");

    if (argc < 2)
    {
        std::cout << "ispolzovanie: server ili client\n";
        return 0;
    }

    std::string rezhim = argv[1];

    if (rezhim == "server")
    {
        Server server(1234, 4);
        server.run();
    }
    else if (rezhim == "client")
    {
        Client client("127.0.0.1", 1234);
        client.run();
    }
    else
    {
        std::cout << "neizvestniy rezhim\n";
    }

    return 0;
}