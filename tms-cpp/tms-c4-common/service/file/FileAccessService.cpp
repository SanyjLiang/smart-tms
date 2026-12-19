/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#include "stdafx.h"
#include "FileAccessService.h"
#include "domain/query/file/FileKeyQuery.h"
#include "URIUtil.h"
#include "dao/lookup/CommonLookupDAO.h"
#include "NacosClient.h"
#include <openssl/evp.h>
#include <ctime>
#include <charconv>
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"

namespace {
using Status = oatpp::web::protocol::http::Status;

}

std::string FileAccessService::getStorageUrl(const std::string& key) {
    const auto separator = key.find('/');
    OATPP_ASSERT_HTTP(FileKeyQuery::isValidStorageKey(key), Status::CODE_500, "Invalid stored file key");
#ifdef LINUX
    auto& server = ServerInfo::getInstance();
    NacosClient client(server.getNacosAddr(), server.getNacosNs(), server.getNacosUser(), server.getNacosPwd());
    auto config = client.getConfig("third-services.yaml");
#else
    auto config = YAML::LoadFile("./conf/third-services.yaml");
#endif
    auto dfs = config["fastdfs"];
    auto host = dfs["nginx-servers"].as<std::string>();
    OATPP_ASSERT_HTTP(!host.empty(), Status::CODE_503, "File storage unavailable");
    std::string url = "http://" + host + "/" + key;
    if (dfs["http-anti-steal-token"].as<bool>(false)) {
        auto secret = dfs["http-secret-key"].as<std::string>();
        OATPP_ASSERT_HTTP(!secret.empty(), Status::CODE_503, "File signing unavailable");
        auto ts = std::to_string(std::time(nullptr));
        auto input = key.substr(separator + 1) + secret + ts;
        unsigned char digest[EVP_MAX_MD_SIZE];
        unsigned int size = 0;
        OATPP_ASSERT_HTTP(EVP_Digest(input.data(), input.size(), digest, &size, EVP_md5(), nullptr) == 1,
                          Status::CODE_503, "File signing unavailable");
        const char hex[] = "0123456789abcdef";
        url += "?token=";
        for (unsigned int i = 0; i < size; ++i) {
            url += hex[digest[i] >> 4];
            url += hex[digest[i] & 15];
        }
        url += "&ts=" + ts;
    }
    return url;
}
namespace {
constexpr std::size_t MAX_DOWNLOAD_BYTES = 20 * 1024 * 1024;
class DownloadBuffer : public oatpp::data::stream::WriteCallback
	{
	public:
		std::string bytes;

		oatpp::v_io_size write(const void* data, v_buff_size size, oatpp::async::Action&) override
		{
			if (static_cast<std::size_t>(size) > MAX_DOWNLOAD_BYTES - bytes.size()) {
				throw std::runtime_error("Stored file exceeds the download size limit");
			}
			bytes.append(static_cast<const char*>(data), size);
			return size;
		}
	};

	oatpp::String readStoredFile(const std::string& key)
	{
		using namespace oatpp::web::protocol::http;
		const auto url = FileAccessService::getStorageUrl(key);
        const auto slash = url.find('/', 7);
        const auto address = url.substr(7, slash - 7);
		const auto separator = address.find(':');
		const auto host = address.substr(0, separator);
		unsigned int port = 80;
		if (separator != std::string::npos) {
			const auto* end = address.data() + address.size();
			const auto parsed = std::from_chars(address.data() + separator + 1, end, port);
			if (parsed.ec != std::errc{} || parsed.ptr != end || port == 0 || port > 65535) {
				throw std::runtime_error("Invalid FastDFS Nginx port");
			}
		}
		if (host.empty() ||
			host.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz.-_") != std::string::npos) {
			throw std::runtime_error("Invalid FastDFS Nginx host");
		}

		const auto path = url.substr(slash);
		const auto provider = oatpp::network::tcp::client::ConnectionProvider::createShared(
			{host, static_cast<v_uint16>(port)});
		const auto executor = oatpp::web::client::HttpRequestExecutor::createShared(provider);
		Headers headers;
		headers.put("Host", oatpp::String(address));
		headers.put("Connection", "close");
		const auto response = executor->executeOnce("GET", path, headers, nullptr, executor->getConnection());
		if (!response) {
			throw std::runtime_error("FastDFS Nginx returned no response");
		}
		if (response->getStatusCode() == Status::CODE_404.code) {
			return nullptr;
		}
		if (response->getStatusCode() != Status::CODE_200.code) {
			throw std::runtime_error("Unexpected response from FastDFS Nginx");
		}

		const auto length = response->getHeader(Header::CONTENT_LENGTH);
		std::size_t expectedSize = 0;
		if (length) {
			const auto* end = length->data() + length->size();
			const auto parsed = std::from_chars(length->data(), end, expectedSize);
			if (parsed.ec != std::errc{} || parsed.ptr != end || expectedSize > MAX_DOWNLOAD_BYTES) {
				throw std::runtime_error("Invalid stored file length");
			}
		}

		DownloadBuffer buffer;
		if (length) {
			buffer.bytes.reserve(expectedSize);
		}
		response->transferBody(&buffer);
		if (length && buffer.bytes.size() != expectedSize) {
			throw std::runtime_error("Incomplete stored file");
		}
		return oatpp::String(std::move(buffer.bytes));
	}
}

FileAccessService::Download FileAccessService::download(const std::string& fileKey) {
    const auto file = CommonLookupDAO().selectFileByKey(fileKey);
    if (!file) return {};
    auto name = file->getFileNamePtr() ? file->getFileName() : std::string{};
    name = name.substr(name.find_last_of("/\\") + 1);
    try {
        return {name.empty() ? "download" : name, readStoredFile(file->getFileKey())};
    } catch (const std::exception&) {
        throw oatpp::web::protocol::http::HttpError(Status::CODE_502, "File storage unavailable");
    }
}

FileUrlDTO::Wrapper FileAccessService::getFileUrl(const std::string& fileKey) {
    auto file = CommonLookupDAO().selectFileByKey(fileKey);
    if (!file) return nullptr;
    const auto key = file->getFileKey();
    auto url = getStorageUrl(key);
    auto data = FileUrlDTO::createShared();
    data->url = url;
    return data;
}
