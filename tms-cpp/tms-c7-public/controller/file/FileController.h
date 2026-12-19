#pragma once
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

#include "domain/dto/file/FileUploadDTO.h"
#include "domain/vo/file/FileUploadResultVO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class FileController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FileController);

public:
    // 上传文件：通过 multipart/form-data 提交文件与 folderType，存储到 FastDFS
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("file.upload.summary"), uploadFile,
        FileUploadResultJsonVO::Wrapper, ZH_WORDS_GETTER("file.tag"),
        info->description = ZH_WORDS_GETTER("file.upload.description");
        auto form = FileUploadDTO::createShared();
        form->folderType = 1;
        API_DEF_ADD_FILE_FORM(FileUploadDTO::Wrapper).addExample("example", form);
        info->responses.at(Status::CODE_200).addExample("success", makeUploadResult("sample.png", 2048));
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST, "/app/common/file/upload", uploadFile,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        handleUploadFile(request, authObject->getPayload())
    );

    // 根据 fileKey 获取文件访问 URL
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("file.query-url.summary"), queryFileUrl,
        StringJsonVO::Wrapper, ZH_WORDS_GETTER("file.tag"),
        info->description = ZH_WORDS_GETTER("file.query-url.description");
        auto& parameter = info->queryParams.add<String>("fileKey");
        parameter.description = ZH_WORDS_GETTER("file.field.file-key");
        parameter.required = true;
        parameter.addExample("example", String(SAMPLE_FILE_KEY));
        info->responses.at(Status::CODE_200).addExample("success", makeUrlResult());
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_GET, "/app/common/file/query-by-key", queryFileUrl,
        QUERY(String, fileKey),
        handleQueryFileUrl(fileKey)
    );

    // 下载文件：通过 fileKey 返回文件二进制内容与文件名响应头
    ENDPOINT_INFO(downloadFile)
    {
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.download.summary"));
        API_DEF_ADD_TAG(ZH_WORDS_GETTER("file.tag"));
        API_DEF_ADD_AUTH();
        info->description = ZH_WORDS_GETTER("file.download.description");
        auto& parameter = info->queryParams.add<String>("fileKey");
        parameter.description = ZH_WORDS_GETTER("file.field.file-key");
        parameter.required = true;
        parameter.addExample("example", String(SAMPLE_FILE_KEY));
        info->addResponse<oatpp::swagger::Binary>(
            Status::CODE_200, "application/octet-stream", ZH_WORDS_GETTER("file.download.response"))
            .addExample("sample", String(SAMPLE_CONTENT));
    }
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/file/download", downloadFile,
        QUERY(String, fileKey),
        return handleDownloadFile(fileKey);
    );

private:
    static constexpr v_uint64 SAMPLE_FILE_ID = 1001;
    static constexpr const char* SAMPLE_FILE_KEY = "group1/M00/00/00/test-dict.xlsx";
    static constexpr const char* SAMPLE_CONTENT = "TMS file download sample.\n";

    FileUploadResultJsonVO::Wrapper handleUploadFile(
        const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);
    StringJsonVO::Wrapper handleQueryFileUrl(const String& fileKey);
    std::shared_ptr<OutgoingResponse> handleDownloadFile(const String& fileKey);
    static FileUploadResultJsonVO::Wrapper makeUploadResult(const String& fileName, v_int32 fileSize);
    static StringJsonVO::Wrapper makeUrlResult();
};

#include OATPP_CODEGEN_END(ApiController)
