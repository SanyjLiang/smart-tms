#pragma once

#include "domain/dto/data_selection/DriverNameDTO.h"
#include "domain/dto/data_selection/FleetNameDTO.h"
#include "domain/dto/data_selection/InTransitCostCategoryDTO.h"
#include "domain/dto/data_selection/ShipperNameDTO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class ShipperJsonVO : public JsonVO<ShipperPageVO::Wrapper>
{
    DTO_INIT(ShipperJsonVO, JsonVO<ShipperPageVO::Wrapper>);

public:
    ShipperJsonVO()
    {
        data = ShipperPageVO::createShared();
    }
};

class DriverJsonVO : public JsonVO<DriverPageVO::Wrapper>
{
    DTO_INIT(DriverJsonVO, JsonVO<DriverPageVO::Wrapper>);

public:
    DriverJsonVO()
    {
        data = DriverPageVO::createShared();
    }
};

class FleetNamePageJsonVO : public JsonVO<FleetNamePageDTO::Wrapper>
{
    DTO_INIT(FleetNamePageJsonVO, JsonVO<FleetNamePageDTO::Wrapper>);

public:
    FleetNamePageJsonVO()
    {
        data = FleetNamePageDTO::createShared();
    }
};

class CarCostCategoryListJsonVO : public JsonVO<oatpp::List<CarCostCategoryDTO::Wrapper>>
{
    DTO_INIT(CarCostCategoryListJsonVO, JsonVO<oatpp::List<CarCostCategoryDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

