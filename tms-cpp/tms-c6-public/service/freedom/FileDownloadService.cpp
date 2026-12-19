#include "stdafx.h"
#include "FileDownloadService.h"
#include "../../dao/freedom/FileDownloadDAO.h"
#include "service/freedom/FileStorageConfig.h"

#include "URIUtil.h"

#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/web/protocol/http/Http.hpp"

#include <charconv>
#include <string>

namespace
{
	// Upload and download share the same 50MB limit
	constexpr std::size_t MAX_FILE_BYTES = 50 * 1024 * 1024;

	// Split "ip:port" into host and port, 80 when the port part is absent
	bool parseServerAddress(const std::string& address, std::string& host, v_uint16& port)
	{
		const auto separator = address.find(':');
		host = address.substr(0, separator);
		if (host.empty())
		{
			return false;
		}

		port = 80;
		if (separator != std::string::npos)
		{
			const std::string portText = address.substr(separator + 1);
			const auto* begin = portText.data();
			const auto* end = begin + portText.size();
			unsigned int value = 0;
			const auto parsed = std::from_chars(begin, end, value);
			if (parsed.ec != std::errc{} || parsed.ptr != end || value == 0 || value > 65535)
			{
				return false;
			}
			port = static_cast<v_uint16>(value);
		}
		return true;
	}

	// Percent encode every segment of the stored key and keep the '/' separators
	std::string storagePath(const std::string& fileKey)
	{
		std::string path;
		std::size_t start = 0;
		for (;;)
		{
			const auto separator = fileKey.find('/', start);
			const std::string segment = fileKey.substr(
				start, separator == std::string::npos ? std::string::npos : separator - start);
			if (segment.empty() || segment == "." || segment == ".." ||
				segment.find_first_of("\\\r\n") != std::string::npos)
			{
				throw FileDownloadService::StorageError("Invalid stored file key");
			}
			if (!path.empty())
			{
				path += '/';
			}
			path += URIUtil::urlEncode(segment);
			if (separator == std::string::npos)
			{
				return path;
			}
			start = separator + 1;
		}
	}

	// Collects the response body, refusing files above the download limit
	class DownloadBuffer : public oatpp::data::stream::WriteCallback
	{
	public:
		std::string bytes;

		oatpp::v_io_size write(const void* data, v_buff_size size, oatpp::async::Action&) override
		{
			if (static_cast<std::size_t>(size) > MAX_FILE_BYTES - bytes.size())
			{
				throw FileDownloadService::StorageError("Stored file exceeds the download size limit");
			}
			bytes.append(static_cast<const char*>(data), size);
			return size;
		}
	};

	// Read the stored file through the FastDFS nginx server.
	// Returns false when the server reports the file as missing (http 404).
	bool readStoredFile(const std::string& fileKey, std::string& content)
	{
		std::string host;
		v_uint16 port = 80;
		const std::string& address = resolveFastDfsNginxServer();
		if (!parseServerAddress(address, host, port))
		{
			throw FileDownloadService::StorageError("Invalid FastDFS Nginx address");
		}

		const std::string path = storagePath(fileKey);

		auto provider = oatpp::network::tcp::client::ConnectionProvider::createShared(
			oatpp::network::Address(host.c_str(), port));
		auto executor = oatpp::web::client::HttpRequestExecutor::createShared(provider);

		oatpp::web::protocol::http::Headers headers;
		headers.put("Host", oatpp::String(address));
		headers.put("Connection", "close");

		auto response = executor->executeOnce("GET", path, headers, nullptr, executor->getConnection());
		if (!response)
		{
			OATPP_LOGE("FileDownloadService", "storage request failed, address=%s, path=%s", address.c_str(), path.c_str());
			throw FileDownloadService::StorageError("FastDFS Nginx returned no response");
		}
		if (response->getStatusCode() == oatpp::web::protocol::http::Status::CODE_404.code)
		{
			return false;
		}
		if (response->getStatusCode() != oatpp::web::protocol::http::Status::CODE_200.code)
		{
			OATPP_LOGE("FileDownloadService", "storage request returned http=%d, address=%s, path=%s",
				response->getStatusCode(), address.c_str(), path.c_str());
			throw FileDownloadService::StorageError("Unexpected response from FastDFS Nginx");
		}

		std::size_t expectedSize = 0;
		const auto length = response->getHeader(oatpp::web::protocol::http::Header::CONTENT_LENGTH);
		if (length)
		{
			const auto* begin = length->c_str();
			const auto* end = begin + length->size();
			const auto parsed = std::from_chars(begin, end, expectedSize);
			if (parsed.ec != std::errc{} || parsed.ptr != end || expectedSize > MAX_FILE_BYTES)
			{
				throw FileDownloadService::StorageError("Invalid stored file length");
			}
		}

		DownloadBuffer buffer;
		if (expectedSize > 0)
		{
			buffer.bytes.reserve(expectedSize);
		}
		response->transferBody(&buffer);
		if (length && buffer.bytes.size() != expectedSize)
		{
			throw FileDownloadService::StorageError("Incomplete stored file");
		}
		content = std::move(buffer.bytes);
		return true;
	}

	// Keep only the last path segment so the disposition header cannot be escaped
	std::string downloadFileName(const std::string& storedName, const std::string& key)
	{
		std::string name = storedName.empty() ? key : storedName;
		const auto slash = name.find_last_of("/\\");
		if (slash != std::string::npos)
		{
			name.erase(0, slash + 1);
		}
		if (name.empty() || name == "." || name == "..")
		{
			name = "download";
		}
		return name;
	}
}

std::shared_ptr<FileDownloadResult>
FileDownloadService::download(const std::string& fileKey)
{
	if (fileKey.empty() || fileKey.size() > 200 || fileKey.find('\0') != std::string::npos)
	{
		throw std::invalid_argument("Invalid fileKey");
	}

	// 1. The key must be registered before anything is read from storage
	FileDownloadDAO dao;
	auto file = dao.selectByFileKey(fileKey);
	if (!file)
	{
		return nullptr;
	}

	// 2. Read the bytes with the key recorded in the database
	std::string content;
	const std::string storedKey = file->getFile_key();
	if (storedKey.empty() || !readStoredFile(storedKey, content))
	{
		return nullptr;
	}

	// 3. Assemble the result
	auto result = std::make_shared<FileDownloadResult>();
	result->fileName = downloadFileName(file->getFile_name(), storedKey);
	result->fileType = file->getFile_type();
	result->content = std::move(content);
	return result;
}
