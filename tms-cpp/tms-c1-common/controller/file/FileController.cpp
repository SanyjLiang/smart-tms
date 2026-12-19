#include "stdafx.h"
#include "FileController.h"
#include "service/file/FileService.h"
#include "service/syslog/SysLogService.h"
#include <fstream>
#include <sstream>

// Upload a file
FileInfoJsonVO::Wrapper FileController::execUploadFile(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request, const PayloadDTO& payload)
{
	auto vo = FileInfoJsonVO::createShared();

	// 1. Parse the multipart body
	API_MULTIPART_INIT(mp, reader);
	API_MULTIPART_CONFIG_MEMO_DEFAULT(reader, -1);
	request->transferBody(&reader);

	// 2. Read the file binary and the folder type
	API_MULTIPART_PARSE_FILE_FIELD(mp, "file", file);
	API_MULTIPART_PARSE_FORM_FIELD_NUM(mp, "folderType", Int32, folderType, stoi);

	// 3. File name of the uploaded part
	std::string fileName;
	auto filePart = mp->getNamedPart("file");
	if (filePart)
	{
		fileName = filePart->getFilename().getValue("");
	}

	// 4. The file is required
	if (!file || file->empty())
	{
		vo->setStatus(RS_PARAMS_INVALID);
		SysLogService::write(payload, request, syslog::msg::kModuleFile, syslog::msg::kContentFileUpload,
			"/app/common/file/upload", "POST", "", 0, syslog::msg::kFailParamInvalid);
		return vo;
	}

	// 5. Build the request DTO, the file field of the DTO is binary
	auto upload = FileUploadDTO::createShared();
	upload->file = oatpp::swagger::Binary(file.getPtr());
	if (folderType)
	{
		upload->folderType = folderType;
	}

	// 6. Creator comes from the login identity
	long long creatorId = payload.getId().empty() ? 0 : std::stoll(payload.getId());
	std::string creatorName = payload.getUsername();

	// 7. Upload through the service
	vo->success(FileService().uploadFile(upload, fileName, creatorId, creatorName));
	SysLogService::write(payload, request, syslog::msg::kModuleFile, syslog::msg::kContentFileUpload,
		"/app/common/file/upload", "POST", "", 1);
	return vo;
}

// Query the file url by the file key
StringJsonVO::Wrapper FileController::execGetFileUrl(const String& fileKey,
	const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
	const PayloadDTO& payload)
{
	auto vo = StringJsonVO::createShared();
	const std::string key = fileKey ? std::string(fileKey->c_str()) : std::string();
	const std::string param = "fileKey=" + key;
	if (key.empty())
	{
		vo->init(nullptr, RS_PARAMS_INVALID);
		SysLogService::write(payload, request, syslog::msg::kModuleFile, syslog::msg::kContentFileUrl,
			"/app/common/file/query-by-key", "GET", param, 0, syslog::msg::kFailParamInvalid);
		return vo;
	}
	std::string url = FileService().getFileUrl(key);
	if (url.empty())
	{
		vo->fail("file not found");
		SysLogService::write(payload, request, syslog::msg::kModuleFile, syslog::msg::kContentFileUrl,
			"/app/common/file/query-by-key", "GET", param, 0, syslog::msg::kFailNotFound);
		return vo;
	}
	vo->success(url);
	SysLogService::write(payload, request, syslog::msg::kModuleFile, syslog::msg::kContentFileUrl,
		"/app/common/file/query-by-key", "GET", param, 1);
	return vo;
}

// Download a file by the file key
std::shared_ptr<oatpp::web::protocol::http::outgoing::Response> FileController::execDownloadFile(
	const String& fileKey, const PayloadDTO& payload)
{
	// The payload is only used by the authentication of the endpoint
	(void)payload;

	const std::string key = fileKey ? std::string(fileKey->c_str()) : std::string();
	if (key.empty())
	{
		return createResponse(Status::CODE_400, "invalid fileKey");
	}

	std::string fileName;
	std::string localPath = FileService().downloadFile(key, fileName);
	if (localPath.empty())
	{
		return createResponse(Status::CODE_404, "file not found");
	}

	std::ifstream fs(localPath, std::ios::binary);
	if (!fs.is_open())
	{
		return createResponse(Status::CODE_404, "file not found");
	}
	std::ostringstream ss;
	ss << fs.rdbuf();
	fs.close();

	auto resp = createResponse(Status::CODE_200, ss.str());
	resp->putHeader("Content-Disposition", "attachment; filename=\"" + fileName + "\"");
	resp->putHeader("Content-Type", "application/octet-stream");
	return resp;
}
