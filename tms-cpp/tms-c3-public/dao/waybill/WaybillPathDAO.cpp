/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#include "stdafx.h"
#include "WaybillPathDAO.h"
#include "WaybillDetailMapper.h"

std::list<WaybillPathDO> WaybillPathDAO::selectByWaybillId(int64_t waybillId)
{
	// t_waybill_path.waybill_id is varchar, so the value is matched as a string
	const std::string sql =
		"SELECT waybill_path_id,waybill_id,type,province_name,city_name,district_name,"
		"address,contact_name,contact_phone,longitude,latitude "
		"FROM t_waybill_path WHERE waybill_id=? ORDER BY type,waybill_path_id";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, std::to_string(waybillId));

	return sqlSession->executeQuery<WaybillPathDO>(sql, WaybillPathMapper(), params);
}