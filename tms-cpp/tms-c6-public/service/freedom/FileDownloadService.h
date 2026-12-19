#pragma once

#ifndef _FILEDOWNLOAD_SERVICE_
#define _FILEDOWNLOAD_SERVICE_

#include <memory>
#include <stdexcept>
#include <string>

/**
 * File download result
 */
struct FileDownloadResult
{
	// File name recorded in t_file, used for the content disposition header
	std::string fileName;
	// File type recorded in t_file
	std::string fileType;
	// Raw file bytes
	std::string content;
};

/**
 * File download business layer
 */
class FileDownloadService
{
public:
	// Raised when the storage server is configured but cannot serve the file
	class StorageError : public std::runtime_error
	{
	public:
		using std::runtime_error::runtime_error;
	};

	/**
	 * Download a file by its key.
	 *
	 * @param fileKey storage key recorded in t_file
	 * @return the file content, nullptr when the key is not registered or the
	 *         storage server reports the file as missing
	 * @throws std::invalid_argument when the key itself is malformed
	 * @throws StorageError when the storage server fails
	 */
	std::shared_ptr<FileDownloadResult> download(
		const std::string& fileKey
	);
};

#endif // !_FILEDOWNLOAD_SERVICE_
