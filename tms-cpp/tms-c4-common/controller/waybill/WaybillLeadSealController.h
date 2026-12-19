/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#pragma once

#include "domain/vo/WaybillLeadSealVO.h"
#include "domain/dto/WaybillLeadSealDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("lead-seal.tag")

// 修改铅封号接口：更新运单的铅封号与集装箱号
class WaybillLeadSealController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillLeadSealController);

public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("lead-seal.modify.summary"),
		modifyLeadSeal, WaybillLeadSealVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("lead-seal.modify.description");
		info->responses.at(Status::CODE_200).addExample("success", exampleModifyLeadSeal());
	);

	API_HANDLER_ENDPOINT_AUTH(
		API_M_POST, "/app/common/waybill/modify-lead-seal", modifyLeadSeal,
		BODY_DTO(WaybillLeadSealDTO::Wrapper, dto),
		execModifyLeadSeal(dto)
	);

private:
	static WaybillLeadSealVO::Wrapper execModifyLeadSeal(const WaybillLeadSealDTO::Wrapper& dto);
	static WaybillLeadSealVO::Wrapper exampleModifyLeadSeal();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)