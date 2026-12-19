/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/23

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
    constexpr oatpp::v_io_size MAX_FIELD_SIZE = 256;

    // 校验并 URL 解码查询参数中的 fileKey
    std::string decodeFileKey(const std::string& encoded)
    {
        if (encoded.empty())
        {
            throw std::invalid_argument("fileKey is required");
        }
        for (auto position = encoded.find('%'); position != std::string::npos;
            position = encoded.find('%', position + 3))
        {
            if (encoded.size() - position < 3 ||
                !std::isxdigit(static_cast<unsigned char>(encoded[position + 1])) ||
                !std::isxdigit(static_cast<unsigned char>(encoded[position + 2])))
            {
                throw std::invalid_argument("Invalid fileKey encoding");
            }
        }
        return URIUtil::urlDecode(encoded);
    }

    // 限制单次 multipart 请求总读取字节数，防止大报文耗尽内存
    class UploadReader : public multipart::Reader
    {
    public:
        explicit UploadReader(multipart::Multipart* parts) : Reader(parts) {}

        oatpp::v_io_size write(const void* data, v_buff_size size, oatpp::async::Action& action) override
        {
            if (size > remaining)
            {
                throw std::length_error("Upload exceeds the request size limit");
            }
            const auto written = Reader::write(data, size, action);
            if (written > 0)
            {
                remaining -= written;
            }
            return written;
        }

    private:
        v_buff_size remaining = MAX_FORM_BYTES;
    };
}

FileUploadResultJsonVO::Wrapper FileController::handleUploadFile(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload)
{
    auto result = FileUploadResultJsonVO::createShared();
    oatpp::String file;
    std::string filename;
    int folderType = 0;

    try
    {
        using namespace oatpp::web::protocol::http;
        const auto contentType = request->getHeader(Header::CONTENT_TYPE);
        HeaderValueData header;
        if (contentType)
        {
            Parser::parseHeaderValueData(header, contentType, ';');
        }
        if (header.tokens.count("multipart/form-data") == 0)
        {
            result->init(nullptr, RS_CONTENT_TYPE_ERR);
            return result;
        }

        multipart::PartList parts(request->getHeaders());
        UploadReader reader(&parts);
        reader.setPartReader("file", multipart::createInMemoryPartReader(FileService::MAX_UPLOAD_BYTES + 1));
        reader.setPartReader("folderType", multipart::createInMemoryPartReader(16));
        reader.setDefaultPartReader(multipart::createInMemoryPartReader(MAX_FIELD_SIZE));
        request->transferBody(&reader);

        const auto filePart = parts.getNamedPart("file");
        const auto folderPart = parts.getNamedPart("folderType");
        if (!filePart || !folderPart ||
            !filePart->getPayload() || !folderPart->getPayload())
        {
            throw std::invalid_argument("Expected file and folderType fields");
        }
        file = filePart->getPayload()->getInMemoryData();
        filename = filePart->getFilename().getValue("");
        const auto folder = folderPart->getPayload()->getInMemoryData().getValue("");
        if (folder.size() != 1 || folder[0] < '0' || folder[0] > '9')
        {
            throw std::invalid_argument("folderType must be a single digit");
        }
        folderType = folder[0] - '0';
    }
    catch (const std::exception&)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    std::string failReason;
    bool succeeded = false;
    try
    {
        result->success(FileService().uploadFile(file, filename, folderType, payload));
        succeeded = true;
    }
    catch (const std::invalid_argument& error)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error.what();
        failReason = error.what();
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("FileController", "File upload failed: %s", error.what());
        result->init(nullptr, RS_SERVER_ERROR);
        failReason = error.what();
    }
    // 向系统日志服务上报操作日志（不记录文件内容）
    const std::string param = "fileName=" + filename + ",folderType=" + std::to_string(folderType);
    SystemLogService().addOperateLog(payload, u8"文件", u8"上传文件",
        "/app/common/file/upload", "POST", param, succeeded, failReason);
    return result;
}

StringJsonVO::Wrapper FileController::handleQueryFileUrl(const String& fileKey)
{
    auto result = StringJsonVO::createShared();
    try
    {
        return FileService().queryFileUrl(decodeFileKey(fileKey.getValue("")));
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

std::shared_ptr<FileController::OutgoingResponse> FileController::handleDownloadFile(const String& fileKey)
{
    try
    {
        auto download = FileService().downloadFile(decodeFileKey(fileKey.getValue("")));
        if (!download.content)
        {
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
    catch (const std::invalid_argument&)
    {
        return createResponse(Status::CODE_400, "Invalid fileKey");
    }
    catch (const FileService::StorageError& error)
    {
        OATPP_LOGE("FileController", "File download failed: %s", error.what());
        return createResponse(Status::CODE_502, "File storage is unavailable");
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("FileController", "File download failed: %s", error.what());
        return createResponse(Status::CODE_500, "Server error");
    }
}

FileUploadResultJsonVO::Wrapper FileController::makeUploadResult(const String& fileName, v_int32 fileSize)
{
    auto data = FileUploadResultVO::createShared();
    data->fileId = SAMPLE_FILE_ID;
    data->fileKey = SAMPLE_FILE_KEY;
    data->fileName = fileName;
    data->fileSize = fileSize;
    data->fileType = "png";
    data->folderType = 1;

    auto response = FileUploadResultJsonVO::createShared();
    response->success(data);
    return response;
}

StringJsonVO::Wrapper FileController::makeUrlResult()
{
    auto response = StringJsonVO::createShared();
    response->success("http://127.0.0.1:8088/" + std::string(SAMPLE_FILE_KEY));
    return response;
}
