/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
 @Date: 2026/11/28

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
#include <cstdint>
#include <stdexcept>
#include <string>
#include "FileUploadController.h"
#include "Message.h"
#include "service/common/file/FileUploadService.h"
#include "service/systemlog/SystemLogService.h"

namespace
{
    constexpr v_int64 MAX_UPLOAD_FILE_SIZE = 50LL * 1024LL * 1024LL;

    void setError(FileUploadJsonVO::Wrapper& jvo, const ResultStatus& status, const char* message)
    {
        jvo->setStatus(status);
        jvo->message = message;
    }
}

FileUploadJsonVO::Wrapper FileUploadController::execUploadFile(
    std::shared_ptr<IncomingRequest> request, const PayloadDTO& payload)
{
    auto jvo = FileUploadJsonVO::createShared();
    if (!request)
    {
        setError(jvo, RS_PARAMS_INVALID, "request is required.");
        return jvo;
    }

    API_MULTIPART_INIT(container, reader);
    API_MULTIPART_CONFIG_MEMO_DEFAULT(reader, -1);
    request->transferBody(&reader);
    API_MULTIPART_PARSE_FORM_FIELD_STR(container, "folderType", folderText);
    API_MULTIPART_PARSE_FILE_FIELD(container, "file", file);

    if (!file || !partfile)
    {
        setError(jvo, RS_PARAMS_INVALID, "file is missing.");
        return jvo;
    }
    if (file->size() == 0)
    {
        setError(jvo, RS_PARAMS_INVALID, "file must not be empty.");
        return jvo;
    }
    if (!folderText || folderText->size() != 1 ||
        folderText->at(0) < '0' || folderText->at(0) > '9')
    {
        setError(jvo, RS_PARAMS_INVALID, "folderType must be a single digit.");
        return jvo;
    }

    const int32_t folderValue = folderText->at(0) - '0';
    const std::string fileName = partfile->getFilename().getValue("");
    if (fileName.empty() || fileName.size() > 100 ||
        fileName.find_first_of("\r\n") != std::string::npos)
    {
        setError(jvo, RS_PARAMS_INVALID,
            "fileName must not be empty, exceed 100 characters, or contain line breaks.");
        return jvo;
    }

    auto form = FileUploadDTO::createShared();
    form->folderType = folderValue;
    const std::string error = form->validate();
    if (!error.empty())
    {
        setError(jvo, RS_PARAMS_INVALID, error.c_str());
        return jvo;
    }
    if (file->size() > MAX_UPLOAD_FILE_SIZE)
    {
        setError(jvo, RS_PARAMS_INVALID, "file size must not exceed 50 MB.");
        return jvo;
    }

    const std::string content(reinterpret_cast<const char*>(file->data()), file->size());
    FileUploadResultDTO::Wrapper result;
    std::string failReason = "upload failed.";
    bool succeeded = false;
    try
    {
        result = FileUploadService().save(form, fileName, content, payload);
        succeeded = result != nullptr;
    }
    catch (const std::exception& exception)
    {
        failReason = exception.what();
    }

    // The log is a side effect and must never change the upload result.
    SystemLogService().addOperateLog(payload, u8"\u6587\u4EF6\u7BA1\u7406", u8"\u4E0A\u4F20\u6587\u4EF6",
        "/app/common/file/upload", "POST", std::string(), succeeded, failReason);

    if (!succeeded)
    {
        setError(jvo, RS_SERVER_ERROR, failReason.c_str());
        return jvo;
    }
    jvo->success(result);
    return jvo;
}
