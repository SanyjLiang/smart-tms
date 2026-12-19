#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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
#ifndef _AGREEMENT_VO_HPP_
#define _AGREEMENT_VO_HPP_

#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

//用户协议 / 隐私条款的响应数据，与 c8 组保持一致的字段结构
class AgreementVO : public oatpp::DTO
{
	DTO_INIT(AgreementVO, DTO);

	//协议类型：user_agreement / privacy_agreement
	DTO_FIELD(oatpp::String, type);
	DTO_FIELD_INFO(type)
	{
		info->description = "agreement type";
	}

	//协议正文
	DTO_FIELD(oatpp::String, content);
	DTO_FIELD_INFO(content)
	{
		info->description = "agreement content";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AGREEMENT_VO_HPP_
