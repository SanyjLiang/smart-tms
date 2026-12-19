#ifndef _SHIPPER_PAGE_VO_H_
#define _SHIPPER_PAGE_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/ShipperVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Shipper page wrapper: PageDTO<ShipperVO>
 */
class ShipperPageVO : public PageDTO<Object<ShipperVO>> {
    DTO_INIT(ShipperPageVO, PageDTO<Object<ShipperVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
