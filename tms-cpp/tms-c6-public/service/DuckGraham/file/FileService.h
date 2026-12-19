#pragma once
#ifndef _FILE_SERVICE_
#define _FILE_SERVICE_

#include <cstddef>
#include <string>

#include "domain/dto/DuckGraham/file/FileAddDTO.h"
#include "domain/dto/PayloadDTO.h"

/**
 * File business logic: upload one file to FastDFS and record its metadata.
 */
class FileService
{
public:
	// Upload size limit shared with the controller
	static constexpr std::size_t MAX_UPLOAD_BYTES = 50 * 1024 * 1024;

	/**
	 * Upload a file and insert its metadata into t_file.
	 *
	 * @param file       raw bytes of the uploaded file
	 * @param filename   original name reported by the multipart part
	 * @param folderType 1 general, 2 shipper related
	 * @param payload    authenticated user of the request
	 * @return the stored file metadata
	 * @throws std::invalid_argument for invalid parameters
	 * @throws std::runtime_error for storage or database failures
	 */
	FileUploadResultDTO::Wrapper uploadFile(const oatpp::String& file, const std::string& filename,
		int folderType, const PayloadDTO& payload);

	// Build the public download url from a file key
	static std::string buildDownloadUrl(const std::string& fileKey);
};

#endif // !_FILE_SERVICE_
