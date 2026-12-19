#pragma once

#ifndef _TRAILERMAPPER_H_
#define _TRAILERMAPPER_H_

#include "Mapper.h"
// t_bracket 的 DO 由 wan 书写（domain/do/wan/BracketDO.h），全组共用，直接引用
#include "domain/do/wan/BracketDO.h"

/**
 * 结果集 → 挂车（托架）DO 的映射器
 */
class TrailerMapper : public Mapper<PtrBracketDO>
{
public:
	PtrBracketDO mapper(ResultSet* resultSet) const override
	{
		auto trailer = std::make_shared<BracketDO>();
		trailer->setBracketId(resultSet->getInt64("bracket_id"));
		trailer->setBracketNo(resultSet->getString("bracket_no"));
		trailer->setAuditStatus(resultSet->getInt("audit_status"));
		return trailer;
	}
};

#endif // !_TRAILERMAPPER_H_
