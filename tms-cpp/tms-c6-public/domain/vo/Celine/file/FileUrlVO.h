#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/09/18 14:46:10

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
#ifndef _FILE_URL_VO_H_
#define _FILE_URL_VO_H_

#include "../../../GlobalInclude.h"
#include "../../../dto/Celine/file/FileUrlDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 文件URL响应壳子
 */
class FileUrlJsonVO: public JsonVO<FileUrlDTO::Wrapper>
{
	DTO_INIT(FileUrlJsonVO, JsonVO<FileUrlDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILE_URL_VO_H_