#include <iostream>
#include <iomanip>

// rtmp_handshake.cpp
#include "rtmp_handshake.hpp"
using boost::asio::buffer;
using boost::asio::read;
using boost::asio::write;

void print_hex(const char* name, const uint8_t* data, size_t len) {
    std::cout << name << ": ";
    for (size_t i = 0; i < len; ++i)
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)data[i] << " ";
    std::cout << std::dec << std::endl;
}

void RtmpHandshake::perform() {
    uint8_t C0;
    std::array<uint8_t,1536> C1{}, C2{};
    // 1) C0, C1 수신
    read(sock_, buffer(&C0, 1));
    print_hex("C0", &C0, 1);
    // if (C0 != 0x03) throw std::runtime_error("unsupported RTMP version");
    read(sock_, buffer(C1.data(), C1.size()));
    print_hex("C1", C1.data(), C1.size());

    // 2) S0, S1, S2 송신
    uint8_t S0 = 0x03;
    std::array<uint8_t,1536> S1{}, S2{};
    write(sock_, buffer(&S0, 1));
    print_hex("S0", &S0, 1);
    write(sock_, buffer(S1));
    print_hex("S1", S1.data(), S1.size());
    write(sock_, buffer(S2));
    print_hex("S2", S2.data(), S2.size());

    // 3) C2 수신
    read(sock_, buffer(C2));
    print_hex("C2", C2.data(), C2.size());
}

int main() {
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::acceptor acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), 19350));
    boost::asio::ip::tcp::socket socket(io_context);
    acceptor.accept(socket);
    RtmpHandshake handshake(socket);
    handshake.perform();

    return 0;
}