#pragma once
#include <mutex>
#include <boost/asio.hpp>
#include <array>


class RtmpHandshake {
public:
    explicit RtmpHandshake(boost::asio::ip::tcp::socket& s) : sock_(s) {}
    // blocking-style로 먼저 구현(후에 async로 바꿔도 됨)
    void perform();

private:
    boost::asio::ip::tcp::socket& sock_;
};