#ifndef _VEHICLE_QUERY_
#define _VEHICLE_QUERY_

#include "../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <charconv>
#include <cstdint>
#include <limits>
#include <string_view>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 车辆分页查询对象
 */
class VehicleQuery : public PageQuery
{
	DTO_INIT(VehicleQuery, PageQuery);
    DTO_FIELD(String, vehicleNumber);

    bool validate() const
    {
        const auto index = pageIndex.getValue(0);
        const auto size = pageSize.getValue(0);
        return index > 0 && size > 0 && index - 1 <= (std::numeric_limits<std::uint64_t>::max)() / size;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_QUERY_
