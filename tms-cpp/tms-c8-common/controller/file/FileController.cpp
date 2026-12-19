
#include "stdafx.h"
#include <iostream>
#include "FileController.h"
#include "URIUtil.h"
#include "oatpp/web/protocol/http/outgoing/BufferBody.hpp"
#include "service/file/FileService.h"
#include "service/systemlog/SystemLogService.h"

#include <cctype>
#include <stdexcept>
#include <string>

namespace
{
    namespace multipart = oatpp::web::mime::multipart;

    constexpr v_buff_size MAX_FORM_BYTES = FileService::MAX_UPLOAD_BYTES + 64 * 1024;

    std::string decodeFileKey(const std::string& encoded)
    {
        for (auto position = encoded.find('%'); position != std::string::npos;
            position = encoded.find('%', position + 3)) {
            if (encoded.size() - position < 3 ||
                !std::isxdigit(static_cast<unsigned char>(encoded[position + 1])) ||
                !std::isxdigit(static_cast<unsigned char>(encoded[position + 2]))) {
                throw std::invalid_argument("Invalid fileKey encoding");
            }
        }
        return URIUtil::urlDecode(encoded);
    }

    class UploadReader : public multipart::Reader
    {
    public:
        explicit UploadReader(multipart::Multipart* parts) : Reader(parts) {}

        oatpp::v_io_size write(const void* data, v_buff_size size, oatpp::async::Action& action) override
        {
            if (size > remaining) {
                throw std::length_error("Upload exceeds the request size limit");
            }
            const auto written = Reader::write(data, size, action);
            if (written > 0) {
                remaining -= written;
            }
            return written;
        }

    private:
        v_buff_size remaining = MAX_FORM_BYTES;
    };
}

FileUploadJsonVO::Wrapper FileController::execUploadFile(
    const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    auto result = FileUploadJsonVO::createShared();
    if (!authObject) {
        result->init(nullptr, RS_UNAUTHORIZED);
        return result;
    }

    oatpp::String file;
    std::string filename;
    int folderType;
    try {
        using namespace oatpp::web::protocol::http;
        const auto contentType = request->getHeader(Header::CONTENT_TYPE);
        HeaderValueData header;
        if (contentType) {
            Parser::parseHeaderValueData(header, contentType, ';');
        }
        if (header.tokens.count("multipart/form-data") == 0) {
            result->init(nullptr, RS_CONTENT_TYPE_ERR);
            return result;
        }

        multipart::PartList parts(request->getHeaders());
        UploadReader reader(&parts);
        reader.setPartReader("file", multipart::createInMemoryPartReader(FileService::MAX_UPLOAD_BYTES + 1));
        reader.setPartReader("folderType", multipart::createInMemoryPartReader(16));
        request->transferBody(&reader);

        const auto filePart = parts.getNamedPart("file");
        const auto folderPart = parts.getNamedPart("folderType");
        if (parts.count() != 2 || !filePart || !folderPart ||
            !filePart->getPayload() || !folderPart->getPayload()) {
            throw std::invalid_argument("Expected one file and one folderType field");
        }
        file = filePart->getPayload()->getInMemoryData();
        filename = filePart->getFilename().getValue("");
        const auto folder = folderPart->getPayload()->getInMemoryData().getValue("");
        if (folder.size() != 1 || folder[0] < '0' || folder[0] > '9') {
            throw std::invalid_argument("folderType must be a single digit");
        }
        folderType = folder[0] - '0';
    }
    catch (const std::exception&) {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    std::string failReason;
    bool succeeded = false;
    try {
        result->success(FileService().uploadFile(file, filename, folderType, authObject->getPayload()));
        succeeded = true;
    }
    catch (const std::invalid_argument& error) {
        result->init(nullptr, RS_PARAMS_INVALID);
        failReason = error.what();
    }
    catch (const std::exception& error) {
        OATPP_LOGE("FileController", "File upload failed: %s", error.what());
        result->init(nullptr, RS_SERVER_ERROR);
        failReason = error.what();
    }
    // Report the operation to the system log service
    SystemLogService().addOperateLog(authObject->getPayload(), u8"\u6587\u4EF6\u7BA1\u7406", u8"\u4E0A\u4F20\u6587\u4EF6",
        "/app/common/file/upload", "POST", std::string(), succeeded, failReason);
    return result;
}

std::shared_ptr<FileController::OutgoingResponse> FileController::execDownloadFile(const String& fileKey,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    if (!authObject) {
        return createResponse(Status::CODE_401, "Authentication required");
    }

    try {
        auto download = FileService().downloadFile(decodeFileKey(fileKey.getValue("")));
        if (!download.content) {
            return createResponse(Status::CODE_404, "File is unavailable");
        }

        using oatpp::web::protocol::http::outgoing::BufferBody;
        auto response = OutgoingResponse::createShared(Status::CODE_200,
            BufferBody::createShared(download.content, "application/octet-stream"));
        response->putHeader("Content-Disposition",
            "attachment; filename=\"download\"; filename*=UTF-8''" + URIUtil::urlEncode(download.filename));
        response->putHeader("Access-Control-Expose-Headers", "Content-Disposition");
        return response;
    }
    catch (const std::invalid_argument&) {
        return createResponse(Status::CODE_400, "Invalid fileKey");
    }
    catch (const FileService::StorageError& error) {
        OATPP_LOGE("FileController", "File download failed: %s", error.what());
        return createResponse(Status::CODE_502, "File storage is unavailable");
    }
    catch (const std::exception& error) {
        OATPP_LOGE("FileController", "File download failed: %s", error.what());
        return createResponse(Status::CODE_500, "Server error");
    }
}

StringJsonVO::Wrapper FileController::execQueryFileUrl(const String &fileKey)
{
    auto result = StringJsonVO::createShared();
    try
    {
        return FileService().queryFileUrl(fileKey.getValue(""));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
        return result;
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
        return result;
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
        return result;
    }
}
