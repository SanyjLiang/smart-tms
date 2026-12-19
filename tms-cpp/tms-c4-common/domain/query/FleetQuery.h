#ifndef _FLEET_QUERY_
#define _FLEET_QUERY_

#include "../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <charconv>
#include <cstdint>
#include <limits>
#include <string_view>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 车队分页查询对象
 */
class FleetQuery : public PageQuery
{
	DTO_INIT(FleetQuery, PageQuery);
    DTO_FIELD(String, fleetName);

    bool validate() const
    {
        const auto index = pageIndex.getValue(0);
        const auto size = pageSize.getValue(0);
        return index > 0 && size > 0 && index - 1 <= (std::numeric_limits<std::uint64_t>::max)() / size;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FLEET_QUERY_
