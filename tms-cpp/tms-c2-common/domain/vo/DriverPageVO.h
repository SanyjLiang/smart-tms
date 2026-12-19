#ifndef _DRIVER_PAGE_VO_H_
#define _DRIVER_PAGE_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/vo/DriverVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * Driver page wrapper: PageDTO<DriverVO>
 */
class DriverPageVO : public PageDTO<Object<DriverVO>> {
    DTO_INIT(DriverPageVO, PageDTO<Object<DriverVO>>)
};

#include OATPP_CODEGEN_END(DTO)
#endif
