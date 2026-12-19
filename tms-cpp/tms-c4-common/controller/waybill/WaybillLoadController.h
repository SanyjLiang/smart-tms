/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/
#pragma once

#include "domain/vo/WaybillLoadVO.h"
#include "domain/dto/WaybillLoadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill-load.tag")

// 修改装卸货接口：编辑运单的装货/卸货凭证并回写时间与磅重
class WaybillLoadController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillLoadController);

public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill-load.modify.summary"),
		modifyLoad, WaybillLoadVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("waybill-load.modify.description");
		info->responses.at(Status::CODE_200).addExample("success", exampleModifyLoad());
	);

	API_HANDLER_ENDPOINT_AUTH(
		API_M_PUT, "/waybill/modify-load", modifyLoad,
		BODY_DTO(WaybillLoadDTO::Wrapper, dto),
		execModifyLoad(dto)
	);

private:
	static WaybillLoadVO::Wrapper execModifyLoad(const WaybillLoadDTO::Wrapper& dto);
	static WaybillLoadVO::Wrapper exampleModifyLoad();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)