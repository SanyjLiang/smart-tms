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
#include "WaybillGoodsDAO.h"
#include "WaybillDetailMapper.h"

std::list<WaybillGoodsDO> WaybillGoodsDAO::selectByWaybillId(int64_t waybillId)
{
	// Explicit column list is required, SELECT * would break the result mapper
	const std::string sql =
		"SELECT waybill_goods_id,waybill_id,goods_type,goods_name,goods_quantity,goods_unit "
		"FROM t_waybill_goods WHERE waybill_id=? ORDER BY waybill_goods_id";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);

	return sqlSession->executeQuery<WaybillGoodsDO>(sql, WaybillGoodsMapper(), params);
}