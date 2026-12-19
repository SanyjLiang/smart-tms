#include "stdafx.h"
#include "OilCardDAO.h"
#include "OilCardMapper.h"

std::list<PtrOilCardDO> OilCardDAO::selectByNameList(const OilCardNameQuery::Wrapper& query)
{
	// 只查询未删除且未禁用的有效油卡
	string sql = "SELECT oil_card_id, oil_card_no FROM t_oil_card "
		"WHERE use_driver_id = ? AND deleted_flag = 0 AND disabled_flag = 0";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, query->driverId.getValue(0));

	if (query->enterpriseId && query->enterpriseId.getValue(0) > 0)
	{
		sql += " AND enterprise_id = ?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->enterpriseId.getValue(0));
	}

	sql += " ORDER BY oil_card_id";
	return sqlSession->executeQuery<PtrOilCardDO>(sql, OilCardMapper(), params);
}
