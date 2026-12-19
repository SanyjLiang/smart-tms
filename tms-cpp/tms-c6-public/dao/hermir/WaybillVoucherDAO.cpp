/*
 Copyright Zero One Star. All rights reserved.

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
#include "WaybillVoucherDAO.h"
#include "WaybillVoucherMapper.h"
#include "ReadQuery.h"

PtrWaybillVoucherDO WaybillVoucherDAO::selectById(std::int64_t id)
{
	const std::string sql = "SELECT waybill_voucher_id, waybill_id, type, attachment, scene_attachment, "
		"pound_list_attachment, location, longitude, latitude, create_time "
		"FROM t_waybill_voucher WHERE waybill_voucher_id = ? LIMIT 1";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", std::int64_t, id);
	hermir::ReadQuery result(sqlSession, sql, params);
	if (!result.get()->next()) return nullptr;
	return WaybillVoucherMapper().mapper(result.get());
}
