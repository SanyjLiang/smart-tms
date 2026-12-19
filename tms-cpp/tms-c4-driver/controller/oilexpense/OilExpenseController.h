#pragma once

#ifndef _OILEXPENSE_CONTROLLER_
#define _OILEXPENSE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/oilexpense/OilExpenseDTO.h"
#include "domain/vo/oilexpense/OilExpenseVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("oil-pay.tag")


/**
 * 加油控制器，演示基础接口的使用
 */
class OilExpenseController : public oatpp::web::server::api::ApiController // 1 继承控制器
{
	//定义控制器访问入口
	API_ACCESS_DECLARE(OilExpenseController);
public:
	// 申请加油接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("oil-pay.add.summary"), addoilExpense, OilExpenseJsonVO::Wrapper, API_TAG);

	// 定义申请加油接口端点
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver-cost/add-oil-pay", addoilExpense, BODY_DTO(OilExpenseAddDTO::Wrapper, dto), execAddOilExpense(dto, authObject->getPayload()));

	//定义修改接口描述
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("oil-pay.modify.summary"), modifyOilExpense, OilExpenseJsonVO::Wrapper, API_TAG);
	//定义修改接口处理
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/driver-cost/modify-oil-pay", modifyOilExpense, BODY_DTO(OilExpenseDTO::Wrapper, dto), execModifyOilExpense(dto, authObject->getPayload()));

private:
	//新增加油数据
	OilExpenseJsonVO::Wrapper execAddOilExpense(const OilExpenseAddDTO::Wrapper& dto, const PayloadDTO& payload);
	//修改加油数据
	OilExpenseJsonVO::Wrapper execModifyOilExpense(const OilExpenseDTO::Wrapper& dto, const PayloadDTO& payload);

};

#undef API_TAG

// 0 取消API控制器使用宏
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _OILEXPENSE_CONTROLLER_