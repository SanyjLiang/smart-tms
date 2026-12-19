#pragma once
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
#ifndef _FILE_UPLOAD_DTO_
#define _FILE_UPLOAD_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Form data of the upload interface.
 *
 * The request is a multipart/form-data body with exactly two parts:
 * 1. "file", the binary part, its name and size are validated after parsing;
 * 2. "folderType", the business folder of t_file.folder_type, 1 or 2.
 *
 * The binary part is exposed here for the Swagger form; the controller
 * still parses the real multipart part manually.
 */
class FileUploadDTO : public oatpp::DTO
{
	DTO_INIT(FileUploadDTO, DTO);
	// Business folder: 1 general, 2 shipper related
	DTO_FIELD(Int32, folderType) = 1;
	DTO_FIELD_INFO(folderType) {
		info->description = ZH_WORDS_GETTER("file.field.folderType");
		info->required = true;
	}
	// Binary file part, used by the Swagger form; the controller parses the real multipart part.
	API_DTO_FIELD_REQUIRE(oatpp::swagger::Binary, file, ZH_WORDS_GETTER("file.field.file"), true);
public:
	// Validate the form fields, an empty string means valid.
	std::string validate() const
	{
		if (!folderType || (folderType.getValue(0) != 1 && folderType.getValue(0) != 2))
			return "folderType must be 1 or 2.";
		return "";
	}

};

/**
 * Result of the upload interface, the data of the full upload response.
 * fileUrl is kept as a compatibility extension; the c8 contract obtains
 * the URL from /app/common/file/query-by-key instead.
 */
class FileUploadResultDTO : public oatpp::DTO
{
	DTO_INIT(FileUploadResultDTO, DTO);
	API_DTO_FIELD_REQUIRE(UInt64, fileId, ZH_WORDS_GETTER("file.field.fileId"), true);
	API_DTO_FIELD_REQUIRE(String, fileKey, ZH_WORDS_GETTER("file.field.fileKey"), true);
	API_DTO_FIELD_REQUIRE(String, fileName, ZH_WORDS_GETTER("file.field.fileName"), true);
	API_DTO_FIELD_REQUIRE(Int32, fileSize, ZH_WORDS_GETTER("file.field.fileSize"), true);
	API_DTO_FIELD_REQUIRE(String, fileType, ZH_WORDS_GETTER("file.field.fileType"), true);
	API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);
	API_DTO_FIELD_DEFAULT(String, fileUrl, ZH_WORDS_GETTER("file.field.fileUrl"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FILE_UPLOAD_DTO_
