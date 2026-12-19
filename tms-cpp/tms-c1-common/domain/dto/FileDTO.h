#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: azhe
 @Date: 2026/11/25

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
#ifndef _FILE_DTO_
#define _FILE_DTO_
#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Request body of the upload endpoint (multipart/form-data)
class FileUploadDTO : public oatpp::DTO
{
	DTO_INIT(FileUploadDTO, DTO);
	// File binary content
	DTO_FIELD(oatpp::swagger::Binary, file);
	DTO_FIELD_INFO(file)
	{
		info->description = ZH_WORDS_GETTER("file.field.file");
		info->required = true;
	}
	// Folder type, 1 general, 2 shipper related
	DTO_FIELD(Int32, folderType);
	DTO_FIELD_INFO(folderType)
	{
		info->description = ZH_WORDS_GETTER("file.field.folderType");
		info->required = true;
	}
};

// File information, fields match table t_file
class FileInfoDTO : public oatpp::DTO
{
	DTO_INIT(FileInfoDTO, DTO);
	// File id
	DTO_FIELD(Int64, fileId);
	DTO_FIELD_INFO(fileId)
	{
		info->description = ZH_WORDS_GETTER("file.field.fileId");
		info->required = true;
	}
	// File key, used to query the url and to download
	DTO_FIELD(String, fileKey);
	DTO_FIELD_INFO(fileKey)
	{
		info->description = ZH_WORDS_GETTER("file.field.fileKey");
		info->required = true;
	}
	// File name
	DTO_FIELD(String, fileName);
	DTO_FIELD_INFO(fileName)
	{
		info->description = ZH_WORDS_GETTER("file.field.fileName");
		info->required = true;
	}
	// File size in bytes
	DTO_FIELD(Int32, fileSize);
	DTO_FIELD_INFO(fileSize)
	{
		info->description = ZH_WORDS_GETTER("file.field.fileSize");
		info->required = true;
	}
	// File type
	DTO_FIELD(String, fileType);
	DTO_FIELD_INFO(fileType)
	{
		info->description = ZH_WORDS_GETTER("file.field.fileType");
		info->required = true;
	}
	// Folder type, 1 general, 2 shipper related
	DTO_FIELD(Int32, folderType);
	DTO_FIELD_INFO(folderType)
	{
		info->description = ZH_WORDS_GETTER("file.field.folderType");
		info->required = true;
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif
