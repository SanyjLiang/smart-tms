#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:51:41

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
#ifndef _OILCARDENTERPRISE_DO_
#define _OILCARDENTERPRISE_DO_
#include "DoInclude.h"

#include <cstdint>
/**
 * t_oil_card_enterprise数据库实体类
 */
class OilCardEnterpriseDO : public BaseDO {
	// ---------- 主键与关联 ----------
	MYSQL_SYNTHESIZE(uint64_t, id, Id);
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);

	// ---------- 时间字段 ----------
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	OilCardEnterpriseDO() : BaseDO("t_oil_card_enterprise") {
		MYSQL_ADD_FIELD_PK("id", "ull", id);

		// ---------- 关联字段 ----------
		MYSQL_ADD_FIELD("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);

		// ---------- 时间字段 ----------
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<OilCardEnterpriseDO> PtrOilCardEnterpriseDO;
#endif // !_OILCARDENTERPRISE_DO_