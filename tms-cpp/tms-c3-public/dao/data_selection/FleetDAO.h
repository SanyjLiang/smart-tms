#pragma once

#include <cstdint>
#include <string>
#include "BaseDAO.h"
#include "domain/do/FleetDO.h"
#include "domain/query/data_selection/FleetNameQuery.h"

// Data access object for fleet name selection.
class FleetDAO : public BaseDAO
{
private:
	// Build the shared WHERE clause and append its parameters in placeholder order.
	static std::string buildCondition(const FleetNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params);
	// Escape LIKE wildcards so that the keyword is matched as plain text.
	static std::string escapeLikeKeyword(const std::string& keyword);
public:
	// Count fleets that match the condition.
	uint64_t count(const FleetNameQuery::Wrapper& query, int64_t enterpriseId);
	// Query one page of fleets that match the condition.
	std::list<PtrFleetDO> selectWithPage(const FleetNameQuery::Wrapper& query, int64_t enterpriseId,
		uint64_t offset, uint64_t limit);
};
