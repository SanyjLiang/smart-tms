#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Your Name
 @Date: 2026/11/20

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
#ifndef _DRIVER_BANK_NAME_QUERY_
#define _DRIVER_BANK_NAME_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 司机银行卡名称列表查询条件对象（GET /app/common/data-selection/query-driver-bank）。
 */
class DriverBankNameQuery : public oatpp::DTO
{
	DTO_INIT(DriverBankNameQuery, DTO);

	// 司机 ID（必填）
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->description = ZH_WORDS_GETTER("namelist.field.driver_id");
		info->required = true;
	}

public:
	// 校验查询参数，返回空字符串表示通过。
	std::string validate()
	{
		if (!driverId || driverId.getValue(0) == 0)
			return "driverId is required and must be positive.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_BANK_NAME_QUERY_
