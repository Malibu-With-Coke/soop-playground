# 📝 g++ Boost 링킹 에러 정리

## 에러 메시지
```bash
g++ rtmp_handshake.cpp -std=c++14 -I"C:\vcpkg\installed\x64-windows\include" -L"C:\vcpkg\installed\x64-windows\lib" -lboost_system -o rtmp_handshake.exe

C:/mingw64/bin/../lib/gcc/x86_64-w64-mingw32/15.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: cannot find -lboost_system: No such file or directory
collect2.exe: error: ld returned 1 exit status
```
## 원인


- 링커가 -lboost_system을 찾지 못함

- libboost_system.a (MinGW용) 또는 boost_system.lib (MSVC용) 파일이 지정된 경로에 없음

## vcpkg triplet 이란?
- vcpkg에서 라이브러리를 어떤 빌드 환경(플랫폼, 아키텍처, 런타임)에 맞게 설치할지 정하는 설정 값

- 예: x64-windows (64비트 MSVC), x64-mingw-static (64비트 MinGW 정적 링크), x64-mingw-dynamic (64비트 MinGW 동적 링크)


```plaintext
C:\vcpkg\installed
├── x64-windows
├── x64-mingw-static
├── x64-mingw-dynamic
└── ...
```