#include "stdafx.h"
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mofei
 @Date: 2026/12/11 21:05:00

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
#include "FileService.h"
#include "DbInit.h"
#include "Macros.h"
#include "NacosClient.h"
#include "ServerInfo.h"
#include "SimpleDateTimeFormat.h"
#include "FastDfsCompat.h"
#include "YamlHelper.h"
#include "dao/file_processing/fileDAO.h"
#include "domain/do/FileDO.h"
#include "id/SnowFlake.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace
{
	const std::size_t MAX_FILE_KEY_LENGTH = 200;
	const std::size_t MAX_FILE_NAME_CHARS = 100;
	const std::size_t MAX_FILE_EXTENSION_LENGTH = 50;

	// Serialize access to the FastDFS client, which uses process-wide state.
	std::mutex& dfsClientMutex()
	{
		static std::mutex mutex;
		return mutex;
	}

	// Read fastdfs.nginx-servers from the third-services configuration.
	std::string readNginxServers()
	{
#ifdef LINUX
		NacosClient ns(ServerInfo::getInstance().getNacosAddr(),
			ServerInfo::getInstance().getNacosNs(),
			ServerInfo::getInstance().getNacosUser(),
			ServerInfo::getInstance().getNacosPwd());
		auto config = ns.getConfig("third-services.yaml");
#else
		NacosClient ns(ServerInfo::getInstance().getNacosAddr(),
			ServerInfo::getInstance().getNacosNs());
		auto config = ns.getConfig("./conf/third-services.yaml");
#endif
		return YamlHelper().getString(&config, "fastdfs.nginx-servers");
	}

	// Parse the first host:port token of fastdfs.nginx-servers.
	std::pair<std::string, int> readDfsAddress()
	{
		try
		{
			std::string servers = readNginxServers();
			const auto comma = servers.find(',');
			if (comma != std::string::npos)
			{
				servers = servers.substr(0, comma);
			}
			const auto pos = servers.rfind(':');
			if (pos == std::string::npos || pos == 0 || pos + 1 >= servers.size())
			{
				throw std::runtime_error("fastdfs nginx-servers is invalid");
			}
			const std::string ip = servers.substr(0, pos);
			const int port = std::stoi(servers.substr(pos + 1));
			if (port <= 0 || port > 65535)
			{
				throw std::runtime_error("fastdfs nginx-servers port is invalid");
			}
			return { ip, port };
		}
		catch (const std::invalid_argument&)
		{
			throw std::runtime_error("fastdfs config is invalid");
		}
		catch (const std::out_of_range&)
		{
			throw std::runtime_error("fastdfs config is invalid");
		}
	}

	// Strip the directory part and validate an uploaded file name.
	std::string uploadFilename(const std::string& filename)
	{
		const auto separator = filename.find_last_of("/\\");
		auto name = separator == std::string::npos ? filename : filename.substr(separator + 1);
		const auto charCount = std::count_if(name.begin(), name.end(),
			[](unsigned char ch) { return (ch & 0xc0) != 0x80; });
		if (name.empty() || name == "." || name == ".." || charCount > MAX_FILE_NAME_CHARS ||
			std::any_of(name.begin(), name.end(),
				[](unsigned char ch) { return ch < 32 || ch == 127; }))
		{
			throw std::invalid_argument("Invalid upload filename");
		}
		return name;
	}

	// Derive a normalized file extension from a file name.
	std::string fileExtension(const std::string& filename)
	{
		const auto dot = filename.find_last_of('.');
		if (dot == std::string::npos || dot == 0)
		{
			return "";
		}
		auto extension = filename.substr(dot + 1);
		if (extension.size() > MAX_FILE_EXTENSION_LENGTH ||
			extension.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != std::string::npos)
		{
			return "";
		}
		std::transform(extension.begin(), extension.end(), extension.begin(),
			[](char ch) { return ch >= 'A' && ch <= 'Z' ? static_cast<char>(ch - 'A' + 'a') : ch; });
		return extension;
	}

	// Fill the creator fields of the file record from the token payload.
	void setCreator(FileDO& record, const PayloadDTO& payload)
	{
		const auto creatorId = payload.getId();
		if (!creatorId.empty())
		{
			std::uint64_t id = 0;
			try
			{
				id = std::stoull(creatorId);
			}
			catch (const std::exception&)
			{
				throw std::invalid_argument("Invalid upload creator ID");
			}
			if (id == 0)
			{
				throw std::invalid_argument("Invalid upload creator ID");
			}
			record.setCreatorId(id);
		}
		const auto creatorName = payload.getUsername();
		if (!creatorName.empty())
		{
			record.setCreatorName(creatorName);
		}
	}

	// Generate a non-zero snowflake file ID.
	std::uint64_t nextFileId()
	{
		const auto id = SnowFlake::getInstance()->nextId();
		if (id == 0)
		{
			throw std::runtime_error("Unable to generate a file ID");
		}
		return id;
	}

	// Upload the file to FastDFS and insert its metadata into t_file.
	oatpp::String saveFileAndMetadata(FileDO& record, const oatpp::String& file,
		const std::string& extension)
	{
		if (!DbInit::getConnPool())
		{
			throw std::runtime_error("Database connection pool is unavailable");
		}
		FileDAO dao;
		if (!dao.getSqlSession() || !dao.getSqlSession()->getConnection())
		{
			throw std::runtime_error("Database connection is unavailable");
		}

		const std::lock_guard<std::mutex> lock(dfsClientMutex());
		ZO_CREATE_DFS_CLIENT(client)
		const auto fileKey = client.uploadFile(file->data(), file->size(),
			extension.size() <= FDFS_FILE_EXT_NAME_MAX_LEN ? extension : std::string());
		if (fileKey.empty())
		{
			throw std::runtime_error("FastDFS upload failed");
		}

		try
		{
			if (fileKey.size() > MAX_FILE_KEY_LENGTH)
			{
				throw std::runtime_error("FastDFS returned an oversized file key");
			}
			record.setFileKey(fileKey);
			if (dao.insert(record) != 1)
			{
				throw std::runtime_error("Failed to save file metadata");
			}
			return oatpp::String(fileKey);
		}
		catch (...)
		{
			bool deleted = false;
			try
			{
				deleted = client.deleteFile(fileKey);
			}
			catch (...)
			{
			}
			if (!deleted)
			{
				OATPP_LOGE("FileService", "Failed to remove uploaded file without metadata: %s", fileKey.c_str());
			}
			throw;
		}
	}

	// Download one file from FastDFS into memory.
	std::string readStoredFile(const std::string& fileKey)
	{
		std::error_code error;
		const std::filesystem::path tempRoot = std::filesystem::temp_directory_path(error);
		if (error)
		{
			throw FileService::StorageError("cannot locate temporary directory");
		}
		const std::filesystem::path tempDir = tempRoot /
			("tms-file-download-" + std::to_string(SnowFlake::getInstance()->nextId()));
		if (!std::filesystem::create_directory(tempDir, error) || error)
		{
			throw FileService::StorageError("cannot create temporary download directory");
		}

		struct TempDirectoryCleanup
		{
			std::filesystem::path path;
			~TempDirectoryCleanup()
			{
				std::error_code ignored;
				std::filesystem::remove_all(path, ignored);
			}
		} cleanup{ tempDir };

		std::string savePath = tempDir.string();
		std::string downloadedPath;
		try
		{
			const std::lock_guard<std::mutex> lock(dfsClientMutex());
			ZO_CREATE_DFS_CLIENT(client)
			downloadedPath = client.downloadFile(fileKey, &savePath);
		}
		catch (const std::exception& e)
		{
			throw FileService::StorageError(std::string("FastDFS download failed: ") + e.what());
		}

		if (downloadedPath.empty())
		{
			throw FileService::StorageError("download file from fastdfs failed");
		}

		const uintmax_t actualSize = std::filesystem::file_size(downloadedPath, error);
		if (error || actualSize > FileService::MAX_UPLOAD_BYTES)
		{
			throw FileService::StorageError("downloaded file is too large or unavailable");
		}

		std::ifstream input(downloadedPath, std::ios::binary);
		if (!input)
		{
			throw FileService::StorageError("cannot read downloaded file");
		}
		std::string content((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
		if (input.bad())
		{
			throw FileService::StorageError("cannot read downloaded file");
		}
		return content;
	}
}

void FileService::validateKey(const std::string& fileKey)
{
	if (fileKey.empty() || fileKey.size() > MAX_FILE_KEY_LENGTH)
	{
		throw std::invalid_argument("filekey is invalid");
	}
	if (fileKey.front() == '/' || fileKey.find("..") != std::string::npos)
	{
		throw std::invalid_argument("filekey is invalid");
	}
	for (const unsigned char ch : fileKey)
	{
		if (std::isalnum(ch) || ch == '.' || ch == '_' || ch == '-' || ch == '/')
		{
			continue;
		}
		throw std::invalid_argument("filekey is invalid");
	}
}

std::string FileService::baseName(const std::string& fileKey)
{
	const auto pos = fileKey.find_last_of('/');
	const std::string name = pos == std::string::npos ? fileKey : fileKey.substr(pos + 1);
	return name.empty() ? "file" : name;
}

FileUploadResultDTO::Wrapper FileService::uploadFile(const oatpp::String& file,
	const std::string& filename, int folderType, const PayloadDTO& payload)
{
	if (!file || file->empty() || file->size() > static_cast<v_buff_size>(MAX_UPLOAD_BYTES) ||
		(folderType != 1 && folderType != 2))
	{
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
	record.setFileSize(fileSize);
	record.setFileType(type);
	record.setFolderType(folderType);
	setCreator(record, payload);
	record.setCreateTime(SimpleDateTimeFormat::format());
	record.setUpdateTime(SimpleDateTimeFormat::format());

	result->fileId = fileId;
	result->fileName = name.c_str();
	result->fileSize = fileSize;
	result->fileType = type.c_str();
	result->folderType = folderType;
	result->fileKey = saveFileAndMetadata(record, file, extension);
	return result;
}

FileService::Download FileService::downloadFile(const std::string& fileKey)
{
	if (fileKey.empty() || fileKey.size() > MAX_FILE_KEY_LENGTH)
	{
		throw std::invalid_argument("Invalid fileKey");
	}
	validateKey(fileKey);
	if (!DbInit::getConnPool())
	{
		throw std::runtime_error("Database connection pool is unavailable");
	}

	PtrFileDO row;
	{
		FileDAO dao;
		if (!dao.getSqlSession() || !dao.getSqlSession()->getConnection())
		{
			throw std::runtime_error("Database connection is unavailable");
		}
		row = dao.selectByFileKey(fileKey);
	}
	if (!row)
	{
		return {};
	}

	const auto key = row->getFileKey().empty() ? fileKey : row->getFileKey();
	auto filename = row->getFileName();
	if (filename.empty())
	{
		filename = baseName(key);
	}
	const auto slash = filename.find_last_of("/\\");
	if (slash != std::string::npos)
	{
		filename.erase(0, slash + 1);
	}
	if (filename.empty() || filename == "." || filename == "..")
	{
		filename = "download";
	}

	if (row->getFileSize() < 0 || static_cast<std::uint64_t>(row->getFileSize()) > MAX_UPLOAD_BYTES)
	{
		throw StorageError("file is too large");
	}
#ifndef LINUX
	// The existing Win32 FastDFS wrapper uses a fixed 5 MiB transfer buffer.
	if (row->getFileSize() > 5 * 1024 * 1024)
	{
		throw StorageError("file is larger than the 5 MiB download buffer");
	}
#endif

	const auto content = readStoredFile(key);
	Download result;
	result.filename = filename;
	result.content = oatpp::String(content.data(), content.size());
	return result;
}

StringJsonVO::Wrapper FileService::queryFileUrl(const std::string& fileKey)
{
	if (fileKey.empty())
	{
		throw std::invalid_argument("fileKey is required");
	}
	validateKey(fileKey);
	if (!DbInit::getConnPool())
	{
		throw std::runtime_error("Database connection pool is unavailable");
	}

	{
		FileDAO dao;
		if (!dao.getSqlSession() || !dao.getSqlSession()->getConnection())
		{
			throw std::runtime_error("Database connection is unavailable");
		}
		if (!dao.selectByFileKey(fileKey))
		{
			throw std::runtime_error("file not found");
		}
	}

	const auto address = readDfsAddress();
	auto vo = StringJsonVO::createShared();
	const std::string url = "http://" + address.first + ":" +
		std::to_string(address.second) + "/" + fileKey;
	vo->data = url.c_str();
	return vo;
}
