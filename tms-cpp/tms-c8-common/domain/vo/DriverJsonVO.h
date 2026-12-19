#ifndef _DRIVER_JSON_VO_H_
#define _DRIVER_JSON_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/DriverPageVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Driver page response: JsonVO<DriverPageVO>
 */
class DriverJsonVO : public JsonVO<Object<DriverPageVO>> {
    DTO_INIT(DriverJsonVO, JsonVO<Object<DriverPageVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
