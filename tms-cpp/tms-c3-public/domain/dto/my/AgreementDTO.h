#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/20 20:50:00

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
#ifndef _AGREEMENT_DTO_
#define _AGREEMENT_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Row data of t_system_config, used by agreement interfaces.
 * Field names keep exactly consistent with the table columns,
 * which makes automatic conversion between domain models easier.
 */
class AgreementDTO : public oatpp::DTO
{
	DTO_INIT(AgreementDTO, DTO);
	// config_name
	API_DTO_FIELD_REQUIRE(String, configName, ZH_WORDS_GETTER("my.field.configName"), true);
	// config_key
	API_DTO_FIELD_REQUIRE(String, configKey, ZH_WORDS_GETTER("my.field.configKey"), true);
	// config_value, agreement body in HTML
	API_DTO_FIELD_REQUIRE(String, configValue, ZH_WORDS_GETTER("my.field.configValue"), true);
	// update_time, formatted as yyyy-MM-dd
	API_DTO_FIELD_REQUIRE(String, updateTime, ZH_WORDS_GETTER("my.field.updateTime"), true);
	// remark
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("my.field.remark"));
public:
	// Sample values for Swagger mock, will be overwritten by service result
	AgreementDTO()
	{
		this->configName = u8"用户协议";
		this->configKey = "user_agreement";
		this->configValue = u8"<h3>一、服务说明</h3><p>本平台为物流企业提供订单管理、运单调度、"
			u8"司机车辆与车队管理、在途跟踪、费用结算及业绩统计等一体化运输管理服务（TMS）。</p>";
		this->updateTime = "2026-10-01";
		this->remark = "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_AGREEMENT_DTO_
