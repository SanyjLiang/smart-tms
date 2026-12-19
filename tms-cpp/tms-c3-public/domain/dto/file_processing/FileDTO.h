#pragma once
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
#ifndef _FILEDTO_H_
#define _FILEDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// File form data shared by the file upload endpoint.
class FileOnlyDTO : public oatpp::DTO
{
	DTO_INIT(FileOnlyDTO, DTO);
	// File content to upload
	API_DTO_FIELD_REQUIRE(oatpp::swagger::Binary, file, ZH_WORDS_GETTER("file.field.file"), true);
};

// File upload form data.
class FileUploadDTO : public FileOnlyDTO
{
	DTO_INIT(FileUploadDTO, FileOnlyDTO);
	// Folder type: 1 for general, 2 for shipper related
	API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);
};

// File upload result returned to the client.
class FileUploadResultDTO : public oatpp::DTO
{
	DTO_INIT(FileUploadResultDTO, DTO);
	// Unique file ID
	API_DTO_FIELD_REQUIRE(UInt64, fileId, ZH_WORDS_GETTER("file.field.fileId"), true);
	// File key used to locate the file
	API_DTO_FIELD_REQUIRE(String, fileKey, ZH_WORDS_GETTER("file.field.fileKey"), true);
	// File name
	API_DTO_FIELD_REQUIRE(String, fileName, ZH_WORDS_GETTER("file.field.fileName"), true);
	// File size in bytes
	API_DTO_FIELD_REQUIRE(Int32, fileSize, ZH_WORDS_GETTER("file.field.fileSize"), true);
	// File type
	API_DTO_FIELD_REQUIRE(String, fileType, ZH_WORDS_GETTER("file.field.fileType"), true);
	// Folder type
	API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILEDTO_H_
