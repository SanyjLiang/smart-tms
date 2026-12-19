#ifndef _BRACKET_QUERY_
#define _BRACKET_QUERY_

#include "../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <charconv>
#include <cstdint>
#include <limits>
#include <string_view>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 托架分页查询对象
 */
class BracketQuery : public PageQuery
{
	DTO_INIT(BracketQuery, PageQuery);
    DTO_FIELD(String, bracketNo);
    DTO_FIELD(UInt64, vehicleId);

    bool validate() const
    {
        const auto index = pageIndex.getValue(0);
        const auto size = pageSize.getValue(0);
        return index > 0 && size > 0 && index - 1 <= (std::numeric_limits<std::uint64_t>::max)() / size;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_QUERY_
