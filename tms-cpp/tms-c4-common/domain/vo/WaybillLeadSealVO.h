/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#pragma once

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/WaybillLeadSealDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 修改铅封号响应：data 返回修改后的运单信息
class LeadSealResultDTO : public oatpp::DTO
{
    DTO_INIT(LeadSealResultDTO, DTO);
    DTO_FIELD(UInt64, waybillId);
    DTO_FIELD(String, leadSealNumber);
    DTO_FIELD(String, updateTime);
};

class WaybillLeadSealVO : public JsonVO<LeadSealResultDTO::Wrapper>
{
	DTO_INIT(WaybillLeadSealVO, JsonVO<LeadSealResultDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)