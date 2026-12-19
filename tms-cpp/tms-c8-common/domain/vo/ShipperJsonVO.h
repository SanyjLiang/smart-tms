#ifndef _SHIPPER_JSON_VO_H_
#define _SHIPPER_JSON_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/ShipperPageVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Shipper page response: JsonVO<ShipperPageVO>
 */
class ShipperJsonVO : public JsonVO<Object<ShipperPageVO>> {
    DTO_INIT(ShipperJsonVO, JsonVO<Object<ShipperPageVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
