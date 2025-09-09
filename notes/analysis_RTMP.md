# RTMP


## TCP Handshake (Packet No.53 ~ 57)
<p align="center">
  <img src="./images/analysis_RTMP_01_PacketCapture.png" alt="Overview of Packet Capture"/>
</p>

- 여기서 배운 점은 첫 RTMP 연결 시도는 IPv6 주소로 시도된다는 점이다.
```cpp
int main() {
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::acceptor acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), 19350));
    /* IPv4로 받고 있음. */
   
    return 0;
}
```
- 서버를 IPv4로 바인딩했기 때문에 클라이언트가 IPv6로 시도했을 때 연결이 안 됨.
<p align="center">
  <img src="./images/analysis_RTMP_02_PacketCapture.png" alt="Overview of Packet Capture"/>
</p>

- 그래서 클라이언트가 IPv4로 재시도한 후 연결이 성공함.

## RTMP Handshake (Packet No.58 ~ 66)