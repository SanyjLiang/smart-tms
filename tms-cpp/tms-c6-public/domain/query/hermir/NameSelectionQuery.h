#pragma once

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <cstdint>
#include <limits>

namespace hermir
{
inline bool isValidNameQuery(const oatpp::UInt64& pageIndex, const oatpp::UInt64& pageSize,
	const oatpp::String& keyword)
{
	if (!pageIndex || !pageSize || pageIndex.getValue(0) == 0 ||
		pageSize.getValue(0) == 0 || pageSize.getValue(0) > 100) return false;
	const auto maxOffset = static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)());
	if (pageIndex.getValue(0) - 1 > maxOffset / pageSize.getValue(1)) return false;
	if (keyword)
	{
		if (keyword->size() > 600) return false;
		for (const unsigned char c : *keyword)
			if (c < 32 || c == 127) return false;
	}
	return true;
}
}

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverNameQuery : public PageQuery
{
	DTO_INIT(DriverNameQuery, PageQuery);

	DTO_FIELD(String, keyword) = "";
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("name-selection.driver.keyword");
		info->required = false;
	}

public:
	bool isValid() const { return hermir::isValidNameQuery(pageIndex, pageSize, keyword); }
};

class FleetNameQuery : public PageQuery
{
	DTO_INIT(FleetNameQuery, PageQuery);

	DTO_FIELD(String, keyword) = "";
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("data-selection.field.fleetKeyword");
		info->required = false;
	}

public:
	bool isValid() const { return hermir::isValidNameQuery(pageIndex, pageSize, keyword); }
};

#include OATPP_CODEGEN_END(DTO)
