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

### 특이사항

- 첫 프로그램을 S1과 S2를 모두 0x00으로 채워서 보냈는데, 정상적으로 Handshake가 완료됨.

```
Random echo (1528 bytes): This field MUST contain the random data field sent by the peer in S1 (for C2) or S2 (for C1). Either peer can use the time and time2 fields together with the current timestamp as a quick estimate of the bandwidth and/or latency of the connection, but this is unlikely to be useful.
(https://rtmp.veriskope.com/docs/spec/?utm_source=chatgpt.com)
```

```
+-------------+                        +-------------+
|    Client   |       TCP/IP Network   |    Server   |
+-------------+                        +-------------+
  |                    |                     |
 Uninitialized         |               Uninitialized
  |          C0        |                     |
  |------------------->|         C0          |
  |                    |-------------------->|
  |          C1        |                     |
  |------------------->|         S0          |
  |                    |<--------------------|
  |                    |         S1          |
 Version sent              |<--------------------|
  |          S0        |                     |
  |<-------------------|                     |
  |          S1        |                     |
  |<-------------------|                Version sent
  |                    |         C1          |
  |                    |-------------------->|
  |          C2        |                     |
  |------------------->|         S2          |
  |                    |<--------------------|
   Ack sent            |                  Ack Sent
  |          S2        |                     |
  |<-------------------|                     |
  |                    |         C2          |
  |                    |-------------------->|
 Handshake Done        |               Handshake Done
  |                    |                     |
```

Client -> Server
- C0 : 1 byte, version (0x03)
- C1 : 1536 bytes, time(4) + zero(4) + random(1528)
- C2 : 1536 bytes, time(4) + time2(4) + random echo(1528 : S1의 random)

Server -> Client
- S0 : 1 byte, version (0x03)
- S1 : 1536 bytes, time(4) + zero(4) + random(1528)
- S2 : 1536 bytes, time(4) + time2(4) + random echo(1528 : S1의 random)

위에 보듯이, 원래는 C2와 S2에 각각 S1과 C1의 random을 echo해줘야 하지만, 서버가 S1과 S2를 모두 0x00으로 채워서 보내도 클라이언트가 아무 문제 없이 Handshake를 완료했다. (클라이언트 : OBS Studio)

