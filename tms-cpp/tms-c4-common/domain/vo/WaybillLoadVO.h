/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/
#pragma once

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/WaybillLoadDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 修改装卸货响应：data 返回修改后的凭证信息
class WaybillLoadVO : public JsonVO<WaybillLoadDTO::Wrapper>
{
	DTO_INIT(WaybillLoadVO, JsonVO<WaybillLoadDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)