#ifndef _VEHICLE_JSON_VO_H_
#define _VEHICLE_JSON_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/VehiclePageVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Vehicle page response: JsonVO<VehiclePageVO>
 */
class VehicleJsonVO : public JsonVO<Object<VehiclePageVO>> {
    DTO_INIT(VehicleJsonVO, JsonVO<Object<VehiclePageVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
