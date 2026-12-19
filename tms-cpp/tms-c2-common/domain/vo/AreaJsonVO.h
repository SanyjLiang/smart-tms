#ifndef _AREA_JSON_VO_H_
#define _AREA_JSON_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/AreaVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Area list response, not paged: JsonVO<List<AreaVO>>
 */
class AreaJsonVO : public JsonVO<oatpp::List<Object<AreaVO>>> {
    DTO_INIT(AreaJsonVO, JsonVO<oatpp::List<Object<AreaVO>>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
