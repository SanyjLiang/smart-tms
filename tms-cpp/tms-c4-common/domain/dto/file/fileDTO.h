#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:59:38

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
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FileDTO :public oatpp::DTO
{
	DTO_INIT(FileDTO, DTO);
	//文件编号
	API_DTO_FIELD_DEFAULT(UInt64, fileId, ZH_WORDS_GETTER("file.field.fileId"));
	//文件夹类型
	API_DTO_FIELD_DEFAULT(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"));
	//文件名
	API_DTO_FIELD_DEFAULT(String, fileName, ZH_WORDS_GETTER("file.field.fileName"));
	//文件大小
	API_DTO_FIELD_DEFAULT(Int32, fileSize, ZH_WORDS_GETTER("file.field.fileSize"));
	//文件key，用于文件下载
	API_DTO_FIELD_DEFAULT(String, fileKey, ZH_WORDS_GETTER("file.field.fileKey"));
	//文件类型
	API_DTO_FIELD_DEFAULT(String, fileType, ZH_WORDS_GETTER("file.field.fileType"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SAMPLE_DTO_
