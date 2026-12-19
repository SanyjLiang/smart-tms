#ifndef _VEHICLE_PAGE_VO_H_
#define _VEHICLE_PAGE_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/VehicleVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Vehicle page wrapper: PageDTO<VehicleVO>
 */
class VehiclePageVO : public PageDTO<Object<VehicleVO>> {
    DTO_INIT(VehiclePageVO, PageDTO<Object<VehicleVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
