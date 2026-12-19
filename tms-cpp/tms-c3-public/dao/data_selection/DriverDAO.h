#pragma once

#include <cstdint>
#include <string>
#include "BaseDAO.h"
#include "domain/do/DriverDO.h"
#include "domain/query/data_selection/DriverNameQuery.h"

class DriverDAO : public BaseDAO
{
private:
	// Escape LIKE wildcards so that the keyword is matched as plain text.
	static std::string escapeLikeKeyword(const std::string& keyword);
	// Build the SQL condition string based on the query parameters.
	static std::string buildCondition(const DriverNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params);
public:
	uint64_t count(const DriverNameQuery::Wrapper& query, int64_t enterpriseId);
	std::list<PtrDriverDO> selectWithPage(const DriverNameQuery::Wrapper& query,
		int64_t enterpriseId, uint64_t offset, uint64_t limit);
};
