/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile,mooon
 @Date: 2026/11/24 15:40:00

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
#include "FileService.h"
#include "DbInit.h"
#include "URIUtil.h"
#include "dao/file/FileDAO.h"
#include "YamlHelper.h"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"

#include <charconv>
#include <stdexcept>
#include <utility>

#if defined(USE_DFS) && (!defined(LINUX) || defined(USE_NACOS))
#include "FastDfsClient.h"
#include "NacosClient.h"
#include "id/SnowFlake.h"

#include <algorithm>
#include <cstdint>
#include <mutex>

namespace
{
	std::string uploadFilename(const std::string& filename)
	{
		const auto separator = filename.find_last_of("/\\");
		auto name = separator == std::string::npos ? filename : filename.substr(separator + 1);
		const auto charCount = std::count_if(name.begin(), name.end(),
			[](unsigned char c) { return (c & 0xc0) != 0x80; });
		if (name.empty() || name == "." || name == ".." || charCount > 100 ||
			std::any_of(name.begin(), name.end(), [](unsigned char c) { return c < 32 || c == 127; })) {
			throw std::invalid_argument("Invalid upload filename");
		}
		return name;
	}

	std::string fileExtension(const std::string& filename)
	{
		const auto dot = filename.find_last_of('.');
		if (dot == std::string::npos || dot == 0) {
			return {};
		}

		auto extension = filename.substr(dot + 1);
		if (extension.size() > 50 ||
			extension.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != std::string::npos) {
			return {};
		}
		std::transform(extension.begin(), extension.end(), extension.begin(),
			[](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; });
		return extension;
	}

	void setCreator(FileDO& record, const PayloadDTO& payload)
	{
		const auto creatorId = payload.getId();
		if (!creatorId.empty()) {
			std::uint64_t id = 0;
			const auto end = creatorId.data() + creatorId.size();
			const auto parsed = std::from_chars(creatorId.data(), end, id);
			if (parsed.ec != std::errc{} || parsed.ptr != end || id == 0) {
				throw std::invalid_argument("Invalid upload creator ID");
			}
			record.setCreatorId(id);
		}
		const auto creatorName = payload.getUsername();
		if (!creatorName.empty()) {
			record.setCreatorName(creatorName);
		}
	}

	uint64_t nextFileId()
	{
		const auto id = SnowFlake::getInstance()->nextId();
		if (id == 0) {
			throw std::runtime_error("Unable to generate a file ID");
		}
		return id;
	}

	oatpp::String saveFileAndMetadata(FileDO& record, const oatpp::String& file,
		const std::string& extension)
	{
		if (!DbInit::getConnPool()) {
			throw std::runtime_error("Database connection pool is unavailable");
		}
		FileDAO dao;
		if (!dao.getSqlSession()->getConnection()) {
			throw std::runtime_error("Database connection is unavailable");
		}

		// Serialize the lifetime of the FastDFS client, which uses process-wide state.
		static std::mutex clientMutex;
		const std::lock_guard<std::mutex> lock(clientMutex);
		ZO_CREATE_DFS_CLIENT(client)
		const auto fileKey = client.uploadFile(file->data(), file->size(),
			extension.size() <= FDFS_FILE_EXT_NAME_MAX_LEN ? extension : std::string());
		if (fileKey.empty()) {
			throw std::runtime_error("FastDFS upload failed");
		}

		try {
			if (fileKey.size() > 200) {
				throw std::runtime_error("FastDFS returned an oversized file key");
			}
			const oatpp::String resultKey(fileKey);
			record.setFileKey(fileKey);
			if (dao.insert(record) != 1) {
				throw std::runtime_error("Failed to save file metadata");
			}
			return resultKey;
		}
		catch (...) {
			bool deleted = false;
			try {
				deleted = client.deleteFile(fileKey);
			}
			catch (...) {
			}
			if (!deleted) {
				OATPP_LOGE("FileService", "Failed to remove uploaded file without metadata: %s", fileKey.c_str());
			}
			throw;
		}
	}
}

FileUploadResultDTO::Wrapper FileService::uploadFile(const oatpp::String& file, const std::string& filename,
	int folderType, const PayloadDTO& payload)
{
	if (!file || file->empty() || file->size() > MAX_UPLOAD_BYTES ||
		(folderType != 1 && folderType != 2)) {
		throw std::invalid_argument("Invalid file or folder type");
	}

	auto result = FileUploadResultDTO::createShared();
	const auto name = uploadFilename(filename);
	const auto extension = fileExtension(name);
	const auto type = extension.empty() ? std::string("unknown") : extension;
	const auto fileId = nextFileId();
	const auto fileSize = static_cast<std::int32_t>(file->size());

	FileDO record;
	record.setFileId(fileId);
	record.setFileName(name);
	record.setFileSize(std::to_string(fileSize));
	record.setFileType(type);
	record.setFolderType(folderType);
	setCreator(record, payload);

	result->fileId = fileId;
	result->fileName = name;
	result->fileSize = fileSize;
	result->fileType = type;
	result->folderType = folderType;
	result->fileKey = saveFileAndMetadata(record, file, extension);
	return result;
}
#else
FileUploadResultDTO::Wrapper FileService::uploadFile(const oatpp::String&, const std::string&,
	int, const PayloadDTO&)
{
	throw std::runtime_error("FastDFS is unavailable in this build");
}
#endif

namespace
{
	// Resolve the nginx server address of the FastDFS file server, cached after first read
	const std::string& resolveNginxServer()
	{
		static const std::string nginxServer = []()
		{
			try
			{
				YAML::Node config = YAML::LoadFile("./conf/third-services.yaml");
				const std::string server = YamlHelper().getString(&config, "fastdfs.nginx-servers");
				if (!server.empty())
				{
					return server;
				}
			}
			catch (const std::exception&)
			{
				// fall through to the local default
			}
			return std::string("127.0.0.1:8088");
		}();
		return nginxServer;
	}

	std::string storagePath(const std::string& key)
	{
		std::string path;
		std::size_t start = 0;
		for (;;) {
			const auto separator = key.find('/', start);
			const auto segment = key.substr(start, separator == std::string::npos ? separator : separator - start);
			if (segment.empty() || segment == "." || segment == ".." ||
				segment.find_first_of("\\\r\n") != std::string::npos) {
				throw FileService::StorageError("Invalid stored file key");
			}
			if (start != 0) {
				path += '/';
			}
			path += URIUtil::urlEncode(segment);
			if (separator == std::string::npos) {
				return path;
			}
			start = separator + 1;
		}
	}

	class DownloadBuffer : public oatpp::data::stream::WriteCallback
	{
	public:
		std::string bytes;

		oatpp::v_io_size write(const void* data, v_buff_size size, oatpp::async::Action&) override
		{
			if (static_cast<std::size_t>(size) > FileService::MAX_UPLOAD_BYTES - bytes.size()) {
				throw FileService::StorageError("Stored file exceeds the download size limit");
			}
			bytes.append(static_cast<const char*>(data), size);
			return size;
		}
	};

	oatpp::String readStoredFile(const std::string& key)
	{
		using namespace oatpp::web::protocol::http;
		const auto& address = resolveNginxServer();
		const auto separator = address.find(':');
		const auto host = address.substr(0, separator);
		unsigned int port = 80;
		if (separator != std::string::npos) {
			const auto* end = address.data() + address.size();
			const auto parsed = std::from_chars(address.data() + separator + 1, end, port);
			if (parsed.ec != std::errc{} || parsed.ptr != end || port == 0 || port > 65535) {
				throw FileService::StorageError("Invalid FastDFS Nginx port");
			}
		}
		if (host.empty() ||
			host.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz.-_") != std::string::npos) {
			throw FileService::StorageError("Invalid FastDFS Nginx host");
		}

		const auto path = storagePath(key);
		const auto provider = oatpp::network::tcp::client::ConnectionProvider::createShared(
			{host, static_cast<v_uint16>(port)});
		const auto executor = oatpp::web::client::HttpRequestExecutor::createShared(provider);
		Headers headers;
		headers.put("Host", oatpp::String(address));
		headers.put("Connection", "close");
		const auto response = executor->executeOnce("GET", path, headers, nullptr, executor->getConnection());
		if (!response) {
			throw FileService::StorageError("FastDFS Nginx returned no response");
		}
		if (response->getStatusCode() == Status::CODE_404.code) {
			return nullptr;
		}
		if (response->getStatusCode() != Status::CODE_200.code) {
			throw FileService::StorageError("Unexpected response from FastDFS Nginx");
		}

		const auto length = response->getHeader(Header::CONTENT_LENGTH);
		std::size_t expectedSize = 0;
		if (length) {
			const auto* end = length->data() + length->size();
			const auto parsed = std::from_chars(length->data(), end, expectedSize);
			if (parsed.ec != std::errc{} || parsed.ptr != end || expectedSize > FileService::MAX_UPLOAD_BYTES) {
				throw FileService::StorageError("Invalid stored file length");
			}
		}

		DownloadBuffer buffer;
		if (length) {
			buffer.bytes.reserve(expectedSize);
		}
		response->transferBody(&buffer);
		if (length && buffer.bytes.size() != expectedSize) {
			throw FileService::StorageError("Incomplete stored file");
		}
		return oatpp::String(std::move(buffer.bytes));
	}
}

FileService::Download FileService::downloadFile(const std::string& fileKey)
{
	if (fileKey.empty() || fileKey.size() > 200 || fileKey.find('\0') != std::string::npos) {
		throw std::invalid_argument("Invalid fileKey");
	}
	if (!DbInit::getConnPool()) {
		throw std::runtime_error("Database connection pool is unavailable");
	}

	PtrFileDO file;
	{
		FileDAO dao;
		file = dao.selectDownloadMetadata(fileKey);
	}
	if (!file) {
		return {};
	}

	const auto key = file->getFileKey();
	const auto storedName = file->getFileNamePtr();
	auto filename = storedName && !storedName->empty() ? *storedName : key;
	const auto slash = filename.find_last_of("/\\");
	if (slash != std::string::npos) {
		filename.erase(0, slash + 1);
	}
	if (filename.empty() || filename == "." || filename == "..") {
		filename = "download";
	}

	try {
		return {std::move(filename), readStoredFile(key)};
	}
	catch (const std::exception& error) {
		throw StorageError(error.what());
	}
}

StringJsonVO::Wrapper FileService::queryFileUrl(const std::string& fileKey)
{
	if (fileKey.empty())
	{
		throw std::invalid_argument("fileKey is required");
	}
	FileDAO dao;
	const PtrFileDO file = dao.selectByFileKey(fileKey);
	if (!file)
	{
		throw std::runtime_error("file not found");
	}
	auto vo = StringJsonVO::createShared();
	vo->data = "http://" + resolveNginxServer() + "/" + fileKey;
	return vo;
}
