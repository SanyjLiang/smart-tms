#include "stdafx.h"
#include "FileService.h"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <mutex>
#include <stdexcept>
#include <utility>

#include "dao/DuckGraham/file/FileDAO.h"
#include "domain/do/freedom/FileDownloadDO.h"
#include "service/freedom/FileStorageConfig.h"
#include "FastDfsClient.h"
#include "NacosClient.h"
#include "ServerInfo.h"
#include "YamlHelper.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

namespace
{
	// Strip the client supplied path, reject names that cannot be stored safely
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

	// Derive the file type from the extension, empty when the name has no usable one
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

	// Creator comes from the token, never from the request body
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
			record.setCreatorId(std::to_string(id));
		}
		const auto creatorName = payload.getUsername();
		if (!creatorName.empty()) {
			record.setCreatorName(creatorName);
		}
	}

	std::uint64_t nextFileId()
	{
		const auto snowId = SnowFlake::getInstance()->nextId();
		if (snowId == 0) {
			throw std::runtime_error("Unable to generate a file ID");
		}
		// Keep the value positive so it fits the signed bigint column
		const auto id = static_cast<std::uint64_t>(snowId & 0x7FFFFFFFFFFFFFFFULL);
		if (id == 0) {
			throw std::runtime_error("Unable to generate a file ID");
		}
		return id;
	}

	// Upload the bytes to FastDFS and store the metadata, remove the bytes when the insert fails
	std::string saveFileAndMetadata(FileDO& record, const oatpp::String& file, const std::string& extension)
	{
		// FastDfsClient keeps process wide state, serialize its usage
		static std::mutex clientMutex;
		const std::lock_guard<std::mutex> lock(clientMutex);
#ifdef LINUX
		// The shared macro reads the client.conf dataId from nacos, which is not published
		// there. Read the tracker address from third-services.yaml instead.
		NacosClient dfsNs(ServerInfo::getInstance().getNacosAddr(), ServerInfo::getInstance().getNacosNs(),
			ServerInfo::getInstance().getNacosUser(), ServerInfo::getInstance().getNacosPwd());
		auto dfsCfg = dfsNs.getConfig("third-services.yaml");
		const std::string tracker = YamlHelper().getString(&dfsCfg, "fastdfs.tracker-servers");
		if (tracker.empty()) {
			throw std::runtime_error("fastdfs tracker is not configured");
		}
		FastDfsClient client("tracker_server=" + tracker +
			"\nconnect_timeout=5\nnetwork_timeout=60\ncharset=UTF-8\n", false);
#else
		// Windows reads ./conf/third-services.yaml through the shared macro
		ZO_CREATE_DFS_CLIENT(client)
#endif
		const std::string fileKey = client.uploadFile(file->data(), file->size(), extension);
		if (fileKey.empty()) {
			throw std::runtime_error("FastDFS upload failed");
		}

		try {
			if (fileKey.size() > 200) {
				throw std::runtime_error("FastDFS returned an oversized file key");
			}
			record.setFileKey(fileKey);
			FileDAO dao;
			if (dao.insert(record) != 1) {
				throw std::runtime_error("Failed to save file metadata");
			}
			return fileKey;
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
	const std::string name = uploadFilename(filename);
	const std::string extension = fileExtension(name);
	const std::string type = extension.empty() ? std::string("unknown") : extension;
	const std::uint64_t fileId = nextFileId();
	const auto fileSize = static_cast<std::int32_t>(file->size());

	FileDO record;
	record.setFileId(std::to_string(fileId));
	record.setFileName(name);
	record.setFileSize(fileSize);
	record.setFileType(type);
	record.setFolderType(folderType);
	const std::string now = SimpleDateTimeFormat::format();
	record.setCreateTime(now);
	record.setUpdateTime(now);
	setCreator(record, payload);

	result->fileId = fileId;
	result->fileName = name;
	result->fileSize = fileSize;
	result->fileType = type;
	result->folderType = folderType;
	result->fileKey = saveFileAndMetadata(record, file, extension);
	return result;
}

std::string FileService::buildDownloadUrl(const std::string& fileKey)
{
	return "http://" + resolveFastDfsNginxServer() + "/" + fileKey;
}
