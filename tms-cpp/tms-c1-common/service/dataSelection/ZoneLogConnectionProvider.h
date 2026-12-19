#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/12/13

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _ZONE_LOG_CONNECTION_PROVIDER_H_
#define _ZONE_LOG_CONNECTION_PROVIDER_H_
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/network/tcp/Connection.hpp"
#include "domain/query/dataSelection/DataSelectionValidation.h"
#include <cstdlib>
#include <chrono>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

// Synchronous declarative calls use a numeric IPv4 address, a bounded connect
// and socket I/O timeouts. No DNS resolution or automatic POST retries occur.
class ZoneLogConnectionProvider : public oatpp::network::tcp::client::ConnectionProvider {
    class TimedConnection : public oatpp::network::tcp::Connection {
        const std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        void checkDeadline() const {
            if (std::chrono::steady_clock::now() >= deadline)
                throw std::runtime_error("Syslog response deadline exceeded");
        }
    public:
        explicit TimedConnection(v_io_handle handle) : Connection(handle) {}
        v_io_size read(void* buffer, v_buff_size count, oatpp::async::Action& action) override {
            checkDeadline();
            return Connection::read(buffer, count, action);
        }
        v_io_size write(const void* buffer, v_buff_size count, oatpp::async::Action& action) override {
            checkDeadline();
            return Connection::write(buffer, count, action);
        }
    };
    class Invalidator : public oatpp::provider::Invalidator<oatpp::data::stream::IOStream> {
        void invalidate(const std::shared_ptr<oatpp::data::stream::IOStream>& stream) override {
            std::static_pointer_cast<oatpp::network::tcp::Connection>(stream)->close();
        }
    };
public:
    ZoneLogConnectionProvider() : ConnectionProvider({"106.15.76.149", 9004}) {
        const char* host = std::getenv("TMS_ZONE_SYSLOG_HOST");
        const char* port = std::getenv("TMS_ZONE_SYSLOG_PORT");
        if (host) setProperty(PROPERTY_HOST, host);
        if (port) setProperty(PROPERTY_PORT, port);
    }
    oatpp::provider::ResourceHandle<oatpp::data::stream::IOStream> get() override {
        const char* host = std::getenv("TMS_ZONE_SYSLOG_HOST");
        if (!host || !*host) host = "106.15.76.149";
        const char* portText = std::getenv("TMS_ZONE_SYSLOG_PORT");
        const auto port = portText ? DataSelectionValidation::number(portText, 65535) : 9004;
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_port = htons(static_cast<uint16_t>(port));
        if (inet_pton(AF_INET, host, &address.sin_addr) != 1)
            throw std::runtime_error("Syslog host must be a numeric IPv4 address");
        auto socketHandle = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#ifdef _WIN32
        if (socketHandle == INVALID_SOCKET) throw std::runtime_error("Syslog socket failed");
#else
        if (socketHandle < 0) throw std::runtime_error("Syslog socket failed");
#endif
        auto connection = std::make_shared<TimedConnection>(socketHandle);
#ifdef _WIN32
        u_long nonblocking = 1;
        if (ioctlsocket(socketHandle, FIONBIO, &nonblocking)) throw std::runtime_error("Syslog socket setup failed");
#else
        if (fcntl(socketHandle, F_SETFL, O_NONBLOCK) < 0) throw std::runtime_error("Syslog socket setup failed");
#endif
        ::connect(socketHandle, reinterpret_cast<sockaddr*>(&address), sizeof(address));
        fd_set writable;
        FD_ZERO(&writable);
        FD_SET(socketHandle, &writable);
        timeval connectTimeout{1, 0};
        if (::select(static_cast<int>(socketHandle) + 1, nullptr, &writable, nullptr, &connectTimeout) <= 0)
            throw std::runtime_error("Syslog connect timeout");
        int error = 0;
#ifdef _WIN32
        int size = sizeof(error);
        if (getsockopt(socketHandle, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&error), &size) || error)
            throw std::runtime_error("Syslog connect failed");
        nonblocking = 0;
        if (ioctlsocket(socketHandle, FIONBIO, &nonblocking)) throw std::runtime_error("Syslog blocking setup failed");
        DWORD timeout = 1000;
        if (setsockopt(socketHandle, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<char*>(&timeout), sizeof(timeout)) ||
            setsockopt(socketHandle, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<char*>(&timeout), sizeof(timeout)))
            throw std::runtime_error("Syslog timeout setup failed");
#else
        socklen_t size = sizeof(error);
        if (getsockopt(socketHandle, SOL_SOCKET, SO_ERROR, &error, &size) || error)
            throw std::runtime_error("Syslog connect failed");
        if (fcntl(socketHandle, F_SETFL, 0) < 0) throw std::runtime_error("Syslog blocking setup failed");
        timeval timeout{1, 0};
        if (setsockopt(socketHandle, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) ||
            setsockopt(socketHandle, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)))
            throw std::runtime_error("Syslog timeout setup failed");
#endif
        return {connection, std::make_shared<Invalidator>()};
    }
};
#endif
