#pragma once

#ifndef _DRIVER_VO_
#define _DRIVER_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/profile/DriverDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 获取驾驶员资料JsonVO，用于响应给客户端的Json对象
 */
class DriverJsonVO : public JsonVO<DriverDTO::Wrapper>
{
    DTO_INIT(DriverJsonVO, JsonVO<DriverDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif  // !_DRIVER_VO_