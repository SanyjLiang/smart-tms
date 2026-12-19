#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/09/18 15:01:29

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

#include "../../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 文件URL数据对象，上传文件入库后，凭着id取回可访问的URL用于下载或者阅览
 */
class FileUrlDTO : public oatpp::DTO
{
	DTO_INIT(FileUrlDTO, DTO);
	// 文件编号
	API_DTO_FIELD_DEFAULT(String, id, ZH_WORDS_GETTER("file.field.id"));
    // 文件名
	API_DTO_FIELD_DEFAULT(String, filename, ZH_WORDS_GETTER("file.field.filename"));
	
	// 文件访问URL
	API_DTO_FIELD_DEFAULT(String, fileUrl, ZH_WORDS_GETTER("file.field.file_url"));
	//文件状态
	API_DTO_FIELD_DEFAULT(String, status, ZH_WORDS_GETTER("file.field.status"));

public:
	FileUrlDTO()//示例值，初始化
	{
		id = "0d3bdd85e7d04f9296518e0a72e0cff5";
		filename = "sign-receipt.jpg";
		fileUrl = "http://localhost:8090/app/common/file/download?fileKey=file/sign-receipt.jpg";
		status = "1";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILEDTO_H_